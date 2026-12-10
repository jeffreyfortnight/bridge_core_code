---
author: M-Stahl
title: "Optimizing compressed content by using DirectStorage and XBTC"
description: "Provides guidance on content packaging to achieve maximum performance from the Memory Decompression Unit in Xbox Series consoles."
kindex: DirectStorage - Optimizing Compressed Content using DirectStorage and XBTC
ms.author: richiem
ms.topic: article
edited: 05/13/2024
ms.date: '08/01/2022'
permissioned-type: private
---

# Optimizing compressed content by using DirectStorage and XBTC

Use this topic to understand select decompression scenarios of the new DirectStorage API in the Microsoft Game Development Kit, as well as the [Xbox Texture Compression Tool (XBTC)](../../../graphics/newfeatures/xbtc/xbtc.md) that's used to ingest content for these scenarios.

The goal is to provide guidance to help you get optimal results that are based on the requirements of each title.

## Contents

* [Disclaimer](#Disclaimer)
* [Introduction](#Introduction)
* [Architecture](#Architecture)
* [Memory Decompression Unit](#MDU)
  * [stage: zlib](#MDU_zlib)
  * [stage: BCPack](#MDU_bcpack)
  * [stage: Swizzle Block](#MDU_swizzle)
* [Packaging data for the MDU](#PackagingData)
* [Texture tiling and Sampler Feedback Streaming (SFS)](#Tiling)
* [Memory pool limits of DirectStorage operations](#MemoryLimits)
* [Xbox Texture Compression Tool (XBTC.exe)](#XBTC)
  * [Importing content](#XBTC_importing)
  * [Compression](#XBTC_compression)
  * [SFS region selection](#XBTC_SFS)
  * [Non-SFS region selection](#XBTC_mips)
  * [Application](#XBTC_application)
  * [Rate Distortion Optimization (RDO)](#RDO)
  * [BC7 encoder mode restrictions](#BC7_modes)
* [Considerations for optimal performance](#Considerations)

<a id="Disclaimer"></a>

## Disclaimer

The performance measurements in this topic were taken with the June 2020 GDK and recovery, by using Development Kits that shipped as part of the hardware refresh starting in July 2020.

All measurements were from packaged XVCs that were installed on the console in retail drive mode. Measurements done with Loose file deployments are expected to be slightly lower, because the development drive might have data fragmentation, and it's unable to use some of the performance optimizations that exist for read-only XVCs.

Measurements from consoles that aren't set to retail drive mode have different performance characteristics.

All the numbers given in this topic use the industry standard notation to differentiate between Base-10 and Base-2 numbers. Base-2 numbers use the kibibyte (KiB) or mebibyte (MiB) notation. Base-10 numbers use the SI prefix, kilobyte (KB) or megabyte (MB) as shown in the following examples.

* 1 MB == 1,000,000 bytes
* 1 MiB == 1,048,576 bytes

<a id="Introduction"></a>

## Introduction

This topic covers how to use the [Xbox Texture Compression Tool (XBTC)](../../../graphics/newfeatures/xbtc/xbtc.md) and the [Memory Decompression Unit (MDU)](#MDU) via the DirectStorage API, including best practices to achieve maximum performance.

As a precursor to this topic, you should first read the [DirectStorage Usage and Internal Details](../gdk-dev\console-dev\overviews\file-system/storage.md) topic, which covers the underlying IO throughput characteristics of the NVMe SSD.

The MDU in Xbox Series consoles is multistage and supports multiple operations on the same data. It can be used in isolation to do in-memory decompression, or more commonly, within the DirectStorage IO pipeline to transparently decompress content as it's loaded from storage.

The MDU is designed so that its throughput rate exceeds at the full NVMe IO rate of 2 GB/s compressed bytes from storage.

<a id="Architecture"></a>

## Architecture

DirectStorage was architected to achieve the highest bandwidth with the lowest amount of CPU overhead. It operates on batches of requests in a pipeline model as shown in figure 1 of the [Memory Decompression Unit](#MDU) section of this topic.

For more information about the underlying architecture of the entire system, see [DirectStorage Usage and Internal Details](../gdk-dev\console-dev\overviews\file-system/storage.md).

DirectStorage is directly tied into the [Memory Decompression Unit (MDU)](#MDU), such that you can also offload all decompression tasks from the CPU with minimal effort.

The MDU operates by using an intermediate pool of memory that's shared for all DirectStorage scenarios, writing the results directly into the supplied destination buffer of the title. Each DirectStorage request is enqueued with metadata about how the data stream should be handled as it passes though the MDU.

To make use of this functionality, resources must be packaged so that individual data streams, and the metadata that describes them, can be loaded in discrete DirectStorage requests. After the stream metadata for an asset is loaded, the individual data streams are transparently decompressed as part of IO requests to the NVMe SSD, based on the options that are associated with each request.

For situations where a data stream was loaded by an alternate method, like a network request, decompression can occur between buffers that are specified by a title by using an alternate type of DirectStorage queue and request type.

For the primary scenario of textures, which make up the bulk of most assets for a title, the XBTC tool facilitates the compression and boxing of assets for runtime decompression.

<a id="MDU"></a>

## Memory Decompression Unit

The Memory Decompression Unit (MDU) is made up of two individual hardware modules, each with three stages of operation as shown in figure 1. Each hardware module has a maximum read speed of 1.6 GB/s and outgoing rate of 4 GB/s, so the combined throughput (3.2 GB/s in, and 8 GB/s out) exceeds the 2 GB/s rate that the NVMe can sustain.

This means that under typical scenarios, the MDU can also service requests to do in-memory decompression, even if it's already saturating the IO of the NVMe SSD. Actual throughput that's achievable by a title is dependent on the compression ratio of the content, how it's packed, the access pattern, and the specific usage of the DirectStorage API.

The previous throughput numbers (3.2 GB/s in, and 8 GB/s out) represent the practical limits for real content, in the presence of other IO. When using the MDU to decompress perfectly compressible pages as a form of memset, the absolute limit is 12 GB/s out to memory. The [SimpleMDU](../gdk-dev\development-downloads/gdk-samples-list.md) sample demonstrates throughput behaviors.

**Figure 1. Shows the three stages of MDU operation, including zlib decompression, BCPack, and Swizzle block; these are shared between all DirectStorage queues**

![Screenshot of the breakdown of the three MDU stages](DSMDU_MDU_breakdown.png)

All three operations can be done in sequence without a reduction in speed, and the results are directly stored in title memory that's specified within the enqueued request object.

Any stage can be skipped, depending on the `DSTORAGE_REQUEST_OPTIONS`. Non-texture resources normally only consume the first zlib stage, and they're written directly to title memory. Texture resources might use any combination of the three stages, with the results written to title memory.

Uncompressed reads skip all stages, but they're still moved to title memory by the MDU.

<a id="MDU_zlib"></a>

### MDU zlib stage

You can decompress data streams that conform to [IETF RFC 1950](https://ietf.org/rfc/rfc1950.txt) by using the first stage of the MDU, also known as zlib or Deflate compression. Xbox Series consoles support the full 32-KiB window size that's in the specification, and don't have the 4-KiB limitation that existed on the Xbox One family of consoles.

Two variances to the specification do exist. First, there's a requirement that the compressed size must be smaller than decompressed size. If you have a data stream that expands to an equal or larger size, because of applied compression, it should instead be packaged as uncompressed data. The tooling and load paths for the title must be able to identify compressed versus uncompressed data segments. Second, there's an upper limit on decompressed data stream size that's based on memory reservation sizes that are made on behalf of the title (32 MiB).

To enable this stage of the MDU for a given data stream, the following flag must be set on the `DSTORAGE_REQUEST::Options`.

`UINT64 DSTORAGE_REQUEST_OPTIONS::ZlibDecompress:1`

Additionally, if zlib is applied on top of BCPack for a data stream, `DSTORAGE_REQUEST::IntermediateSize` must be set to the expected size of the data stream, after zlib decompression and before BCPack decompression. Otherwise, `IntermediateSize` should be left as zero.

When parsing and loading XBTC archives, the presence of zlib compression for a stream is indicated when its `XBTC_STREAM_INFO` has an `InflatedSize`, which is different from its `CompressedSize`. This following code from the *TiledTexture.cpp* file within the `SimpleSFS` sample demonstrates this.

```C++
for (UINT x = 0; x < TilingInfo[mip].WidthInTiles; x++)
{
    auto tileInfo = xbtcFile.GetStreamInfo(tileIndex);
    Tiles[tileIndex].LoadSize = tileInfo->CompressedSize;
    Tiles[tileIndex].OffsetInFile = baseOffset + tileInfo->RelativeOffset;
    Tiles[tileIndex].Coord = { x, y, 0, mip };
    Tiles[tileIndex].ZlibCompressed = (tileInfo->CompressedSize != tileInfo->InflatedSize);   //  <<---
    Tiles[tileIndex].BCPacked = (tileInfo->UncompressedSize != tileInfo->InflatedSize);

    auto parentTileX = x >> 1;
    auto parentTileY = y >> 1;
    Tiles[tileIndex].pParentTile = GetTile(parentTileX, parentTileY, mip + 1);

    tileIndex++;

    // Tiles are required to be 64 KB.
    assert(tileInfo->UncompressedSize == D3D12_TILED_RESOURCE_TILE_SIZE_IN_BYTES);
}
```

<a id="MDU_bcpack"></a>

### MDU BCPack stage

BCPack is a new texture compression algorithm from Microsoft that specifically targets the block-compressed GPU texture formats (BC1-7), and it understands the native texture swizzle patterns of Xbox Series consoles.

There's a set of encode and decode paths that are specific to each block-compressed format. For each compressed stream, the type or absence of an encoder must be known and specified at decompress request time.

BCPack is enabled, and the specific decoder is selected for a given `DSTORAGE_REQUEST` via setting the following option.

> [!NOTE]
> When you combine with zlib compression, the `IntermediateSize` must be set. Otherwise, it's left as zero.

```C++
DSTORAGE_BCPACK_MODE DSTORAGE_REQUEST_OPTIONS::BcpackMode: 4  
enum DSTORAGE_BCPACK_MODE : UINT64 {  
    DSTORAGE_BCPACK_MODE_NONE = 0,
    DSTORAGE_BCPACK_MODE_BC1  = 1,  
    DSTORAGE_BCPACK_MODE_BC2  = 2,  
    DSTORAGE_BCPACK_MODE_BC3  = 3,  
    DSTORAGE_BCPACK_MODE_BC4  = 4,  
    DSTORAGE_BCPACK_MODE_BC5  = 5,  
    DSTORAGE_BCPACK_MODE_BC6H = 6,  
    DSTORAGE_BCPACK_MODE_BC7  = 7,  
};
```

When parsing and loading XBTC archives, the presence of zlib compression for a stream is indicated when its `XBTC_STREAM_INFO` has an `InflatedSize` that's different from its `UncompressedSize`. This is also demonstrated in the previous `SimpleSFS` code example.

<a id="MDU_swizzle"></a>

### MDU Swizzle Block stage

The Swizzle Block stage can provide additional transforms to the uncompressed data as it's written out to title memory. Starting with the March 2024 GDK there are several  modes available that are designed to enable additional compressed size reductions for BC1, BC3, BC4 and BC5 when used in conjunction with Deflate or BCPack. See [DirectStorage Shuffle Formats](../gdk-dev\console-dev\overviews\file-system/storage.md) for information about these formats.

Swizzle is controlled by the following code. It should be set to `DSTORAGE_SWIZZLE_MODE_NONE` (0) if the specialized shuffle formats are not used.

`DSTORAGE_SWIZZLE_MODE DSTORAGE_REQUEST_OPTIONS::SwizzleMode: 16`

If you have a scenario that you believe benefits from additional post-decompression swizzle transforms of texels that is not covered by our current options, contact your Microsoft account manager.

<a id="PackagingData"></a>

## Packaging data for the MDU

When building data streams for decompression by the MDU hardware, there are two primary paths: Deflate-only compression that's primarily for non-texture resources, and Deflate plus BCPack compression that's for texture resources.

For the first scenario, you're free to choose data stream sizes that best suit your needs, while the second scenario predefines the compressed stream sizes. For either scenario, the same base requirements exist. As for other requests from the NVMe SSD, data streams must be 16-byte&ndash;aligned.

The MDU also supports a limited set of swizzle or shuffling options that work in conjunction with Deflate and BCPack. See [DirectStorage Shuffle Formats](../gdk-dev\console-dev\overviews\file-system/storage.md) for information about these formats.

<a id="Tiling"></a>

## Texture tiling and Sampler Feedback Streaming (SFS)

Texture tiling is a method of breaking up large textures into small subsections that can be loaded individually. Sometimes this is also referred to as Partially Resident Textures (PRT), Virtual Textures, or Tiled Resources.

Only portions of textures that are needed are loaded with texture tiling, and so titles can make more efficient use of available memory by having a higher number of texture resources in use at any time.

Xbox Series consoles have hardware extensions in the GPU to make implementing this system easier and more efficient at runtime. That combined system is known as [Sampler Feedback Streaming (SFS)](../features\graphics\newfeatures\sfs/sf-overview.md).

Xbox Series consoles use 64-KiB page sizes for graphics resources, which is the size of the most common native texture swizzle patterns when optimizing content to the GPU-native layout.

The primary goal of SFS is to ensure that your title receives the highest amount of actively used graphics resources, by not keeping the unused portions of those resources in resident memory. Therefore, 64 KiB was selected as the base size for SFS, because each 64-KiB page within a texture is independent and can be loaded and discarded in isolation.

This is the most granular and efficient use of memory.

For more information about texture layouts, see [Sampler Feedback Streaming](../features\graphics\newfeatures\sfs/sf-overview.md) and [Xbox Series X&#124;S texture layouts (new)](../../../graphics/scarlett-tex-layouts.md).

To illustrate the relationship between texture tiles and SFS, consider a 2048 &#215; 2048 square BC7 texture. It is made up of the following 86 tiles (64 KiB each). BC7 requires 16 bytes per 4 &#215; 4 texel block, and thus mip0 requires (2048 &#215; 2048) = 4,194,304 bytes = 4,096 KiB = 64 pages of 64 KiB each. Each mip beyond mip0 is a quarter the size, or part of the mip tail as shown in figure 2.

**Figure 2. Shows a 2048 &#215; 2048 BC7 texture, made up of 86 pages of 64 KiB each; when packaged for SFS, each page is a separate streamable tile**

![Screenshot of the 2K BC7 texture layout](DSMDU_TextureLayout.png)

Any implementation of partially resident textures can work with any integer multiple of the base 64-KiB tile size as the smallest load and discard action. For SFS, the base 64 KiB size is used, and so the previously mentioned texture is processed into 86 compressed streams that are used for individual retrieval at runtime.

When deciding how to package game assets, compressibility varies depending on the encoding of those resources, the stream size, and the content of each resource.

There are two example pools of content as shown in figure 3 and figure 4. These graphs represent the 4096 &#215; 4096 texture pool that originally shipped as part of the Xbox One&nbsp;X HDR and 4K demo "Insects".

Each graph shows that content pool with a specific encoding (BC1 or BC7), and then packaged via the following scenarios.

* Deflate-only compression that splits data to predefined sizes, and compresses each individually (zlib or zopfli)
* Deflate plus BCPack compression by using XBTC
  * SFS 64-KB tiling that's compressed with zlib, or zopfli plus BCPack
* Whole mip compression for non-SFS based Level of Detail (LOD) streaming, zlib, or zopfli plus BCPack

**Figure 3. Shows the compressed size by using the packaging option of the Insects HDR 4K BC7 content pool**

![Screenshot of the compressed size by using the packaging option of the Insects HDR 4K BC7 content pool ](DSMDU_BC7_Compresibility.png)

**Figure 4. Shows the compressed size by using the packaging option of the Insects HDR 4K BC1 content pool**

![Screenshot of the compressed size by using the packaging option of the Insects HDR 4K BC1 content pool ](DSMDU_BC1_Compresibility.png)

Both Deflate implementations (zlib and zopfli) achieve better compression ratios as the size of individually compressed tiles and chunks increases, but with diminishing returns (larger tiles are preferable).

Both Deflate options max out their compression ratios for streams of approximately 1,024 KiB, with larger sizes offering no advantage in this regard. Zopfli yields better compression ratios (1 to 2 percent) than zlib, but at a much higher compression time computation cost (approximately 10 times).

BCPack plus Deflate options that are available through XBTC yield significantly higher compression ratios than any Deflate-only option. We strongly recommend BCPack plus Deflate options for texture resources.

> [!NOTE]
> `xbtc-mip` packaging is a single data stream per mip, and thus has a variable data stream size. It's placed at 4 MiB tile size for comparison to help illustrate that, while it gives up the advantage of smaller tile size and more granular memory usage, it doesn't yield compression improvements over the primary SFS scenario.

<a id="MemoryLimits"></a>

## Memory pool requirements for DirectStorage operations

When the title first initializes DirectStorage by calling [DStorageGetFactory](../reference\system\dstorage\functions/dstoragegetfactory.md), 32-MiB of memory is reserved for the Staging Buffer which contains operations currently in flight.
This default size can be altered after DirectStorage initialization by using the [SetStagingBuffer](../reference\system\dstorage\interfaces\IDStorageFactoryX\methods/idstoragefactoryx_setstagingbuffersize.md) method, therby saving memory for your title.

This memory is shared with other stages of the DirectStorage stack. The last stage in use for a request writes the final output directly to title memory.

The following are limitations of the system.

* For decompression requests, compressed sizes must be smaller than the decompressed sizes.
* The upper size limit for <em>any</em> single DirectStorage request is 1 GiB. For decompression requests, this is the sum of the source and destination sizes.

The limits are enforced at the time that the requests are enqueued, and additional debug behaviors are available for those error conditions by using the [SetDebugFlags](../reference\system\dstorage\interfaces\IDStorageFactoryX\methods/idstoragefactoryx_setdebugflags.md) method.

<a id="XBTC"></a>

## Xbox Texture Compression Tool (XBTC.exe)

For Xbox Series consoles, you can import, export, and encode textures by using the [XBTC](../../../graphics/newfeatures/xbtc/xbtc.md) tool in the GDK.

This is done via a command line interface in *XBTC.exe*, as a library *XBTC.dll*, or in source code form after additional NDA requirements are met. The toolset can be found in a default GDK install at *C:\Program Files (x86)\Microsoft GDK\[version]\GXDK\bin\Scarlett\*.

If you require source access to the toolset, contact your Microsoft account manager.

<a id="XBTC_importing"></a>

### Importing content {#XBTC_importing}

XBTC supports directly importing from a wide variety of formats, which include .png, .tiff, and .jpg, and it can also export to these file types. XBTC contains an encoder for the [BC1-BC7 GPU formats](/windows/win32/direct3d11/texture-block-compression-in-direct3d-11), and can swizzle content to or from the native GPU texture layouts for Xbox Series X&#124;S.

Whenever XBTC does a lossy operation, such as converting a raw asset to a blocked compressed format, it produces image quality metrics for that conversion.

When exporting to a .dds file, only the importer and BC encoder portions of XBTC are used. Compression isn't applied.

<a id="XBTC_compression"></a>

### Compression

XBTC works with a selected texture region and compresses that region into a substream within a larger archive file. By default, it will compress each region in three different ways (Deflate-only, BCPack-only, BCPack then Deflate). The best result of the three is saved, along with the metadata for that region, and the other two are discarded.

How a texture is divided up into regions depends on how that texture is intended to be used, and the `--tilemode` and `--mipstreams` options that are passed to XBTC.

<a id="XBTC_SFS"></a>

#### SFS region selection

In the example of a 2K square BC7 texture, the underlying texture layout had 86 pages of 64 KiB each.

There are two methods for region selection as shown in figure 5. On the left is the SFS tiling mode, where each page is processed separately, and the default assumption that all mips should be streamable separately. The result is 86 separate regions.

On the right is the same texture but specifying to XBTC that only a single mip should be streamable. In that case, 65 streams exist-64 for mip0 and one additional stream. The additional stream combines all the other mips together with the understanding that the non-streamable mips are always resident in memory.

**Figure 5. Shows (left) 2K BC7 textures with 64-KiB SFS tiling and all streamable mips (86 tile streams), and shows (right) the same SFS texture with one streamable mip (65 data streams)**

![Screenshot of an SFS texture with all streamable mips, and only one streamable mip](DSMDU_TextureLayout_SFS.png)

<a id="XBTC_mips"></a>

#### Non-SFS region selection

For any content that's not intended to be used in an SFS virtual texture setting, or is only loading LODs on a whole-mip basis, the same principles exist, though there are fewer regions.

For that same 2K BC7 texture, using the default 64 KB, non-SFS tile mode results in the five regions as shown in figure 6 being compressed individually.

If you wanted to specify that only two mips were streamable, the three regions are processed individually, with mip2-11 combined in the always-resident stream.

**Figure 6. Shows (left) 2K BC7 texture with 64 KiB non-SFS tiling and all streamable mips (five data streams), and shows (right) the same texture with two streamable mips and one always-resident data stream that contains mips2-11**

![Screenshot of a non-SFS texture with all streamable mips, and only one streamable mip](DSMDU_TextureLayout_miptiles.png)

> [!NOTE]
> For extremely large textures that are greater than or equal to 8K, it's possible to have mips that exceed the maximum size (32 MiB) that's allowed by the MDU hardware. To address this issue, a forthcoming release has options to break non-SFS texture mips into tiles that are optimally sized for sequential load.

<a id="XBTC_application"></a>

#### Application

After it's determined which regions of the texture are individually compressed, and one of the Deflate implementations is selected (by using the presence or absence of the `--usezopfli` switch), each region is compressed three times. They're compressed once with the Deflate implementation, once with BCPack, and once applying both.

The MDU can process any of these combinations (or uncompressed content), at the full IO speed, so you can select the best encoding for a given region of data. The resulting data structure is packed into an XBTC archive file, which is the set of compressed streams, along with a header that describes them.

You can use the archive file as-is, and use the code from the GDK samples as the basis for loading them, or they can extract the compressed streams and metadata for repackaging into whatever container works best.

At runtime, the header data directly feeds into the DirectStorage requests for that asset.

<a id="RDO"></a>

### Rate Distortion Optimization (RDO)

You can trade compression quality for additional compression ratio by using RDO. As it relates to block compressed formats (BC1-7), this can be as simple as re-encoding the blocks in a different way.

By re-encoding, you can reduce the number of discrete color points that exist, or coerce color points to match those next to them so that additional compression that's applied to the texture achieves higher rates.

The 2006 QFE1 GDK release added RDO options to XBTC for BC1-5, with other modes coming in future releases. The implementation of RDO within XBTC exists within the BC encoder stage only, and it can be used while exporting back to a .dds file. However, it's designed with the BCPack compressor in mind.

Application of RDO is more involved than just selecting a compression or quality setting. Different types and encodings of assets can have different ideal quality settings. The correct settings often require iterating on a rule system, with spot-checks and adjustments, where necessary.

To facilitate this, XBTC has additional `compare`, `view`, and `export` subcommands.

You can run an image quality analysis by using the `compare` subcommand. This subcommand compares the RDO asset to the original or the pre-RDO BC asset. You can use these subcommands to create various rules.

For example, a rule for a given title could be that for BC1 normal maps, 2 decibel (dB) Peak Signal-to-noise Ratio (PSNR) loss was permissible. When an asset was added or changed, a one-time pass would need to be completed to determine what quality level would match to that allowable loss in quality.

You can load the asset for inspection by using the `view` subcommand. This makes it easy to spot-check processed assets and determine if rule changes or exceptions are needed. You can also retain that information for future builds.

You can also `export` the image back to another format for processing with other tools.

> [!NOTE]
> RDO changes the compression ratio, and it might have other implications for optimal loading.

BC1 content is typically more highly compressible than BC7 (2:1, versus 1.6:1), and thus the compressed size of BC1 64 KiB tiles is approximately 32 KiB on average. Shrinking the compressed size by another 25 percent using RDO doesn't directly equate to an additional 25 percent throughput to memory, because of the overhead in large numbers of small IO requests.

If you're tiling to larger sizes, throughput of the MDU directly scales with the compression rate. However, the effect tapers off for highly compressible content that begins to approach the 8 GiB/s output limits of the MDU.

Figure 7 is an example of this combination of effects, by using the 4K resolution textures from the Insects HDR and 4K demo. In this case, an RDO (quality and compression) setting was selected so that the resulting XBTC archives were about 14 percent smaller than the default non-RDO versions. Or another 7 percent, if compared against the original uncompressed size.

It should be noted that the RDO encoder within XBTC preferentially organizes data for best compression with BCPack as part of XBTC compression chain. So, the SFS scenario sees a higher relative gain than when using Deflate as a non-SFS scenario as shown in figure 7.

**Figure 7.   Shows the Insects HDR 4K content pool, BC1 size, compared with an RDO option**

![Screenshot of the Insects HDR 4K content pool, BC1 size, compared with an RDO option](DSMDU_BC1_Compresibility_RDO.png)

At runtime, the combination of these effects results in the following throughput characteristics. When using XBTC for the RDO encoder, and then packaging in a non-SFS form by using variable stream sizes, roughly 13 percent more throughput is observed for larger sizes (greater than or equal to 128 KiB).

This difference nearly mirrors the compression advantage. Smaller data stream sizes (less than or equal to 64 KiB) result in diminishing improvements as shown in figure 8.

**Figure 8.   Shows the Insects HDR 4K content pool, BC1, by using MDU throughput compared with an
RDO option**

![Screenshot of the Insects HDR 4K content pool, BC1, by using MDU throughput compared with an RDO option](DSMDU_BC1_Throughput_RDO.png)

<a id="BC7_modes"></a>

### BC7 encoder mode restrictions

BC7 allows for each 4 &#215; 4 texel group to be [encoded by any one of 8 modes](/windows/win32/direct3d11/bc7-format-mode-reference), depending on which mode preserves the highest fidelity for that group.

Through this, encoders produce native GPU textures with very high quality, but this also means there's a higher degree of entropy in the encoded bits of the resulting texture, because the encoding pattern often changes between modes. BC7 textures are inherently less compressible than many other block-compressed formats.

The BC7 encoder in XBTC contains options for limiting the available modes that are used, which directly trades some of the format's higher fidelity to unify the encoded pattern, and thus make it more highly compressible.

Using these options can drastically change compressibility of the resulting texture, though you're encouraged to spot-check and iterate on these settings to verify the resulting texture has little or no perceptible quality loss.

The data set pool of 4K textures from the Xbox One demo Insects HDR is shown in figure 9. The normal BC7 encoding, with all modes enabled, results in a texture pool that Zopfli can compress to 64 percent of its original size, or 61.5 percent, if combined with the BCPack by using XBTC.

However, if only Mode 7 is allowed (`--bc7modes 0x80`), the resulting textures are much more compressible, exceeding a 2:1 ratio, while the textures that are retained are at a 3-5dB PSNR advantage over the same textures that are encoded with BC1 at a lower fidelity.

**Figure 9.   Shows the compressibility of the Insects HDR 4K content pool, BC7 in all modes versus only Mode 7**

![Screenshot of the compressibility of the Insects HDR 4K content pool, BC7 in all modes versus only Mode 7](DSMDU_BC7_Compresibility_mode7.png)

This additional compression ratio directly translates into higher throughput to memory at load time. The throughput characteristics of this BC7 content is encoded with the default (modes 0-7), and with only Mode 7 enabled, as shown in figure 10.

> [!NOTE]
> The read speed from NVMe is nearly identical, with the Mode-7&ndash;only content, with a roughly 20 to 40 percent throughput advantage, as measured at the MDU output.

**Figure 10.   Shows the MDU throughput of the Insects HDR 4K content pool, BC7, MDU throughput, by using all modes versus only Mode 7**

![Screenshot of the MDU throughput of the Insects HDR 4K content pool, BC7, MDU throughput, by using all modes versus only Mode 7](DSMDU_BC7_Throughput_mode7.png)

<a id="Considerations"></a>

## Considerations for optimal performance

The guidelines in the topic [DirectStorage Usage and Internal Details](../gdk-dev\console-dev\overviews\file-system/storage.md) applies when using the MDU for decompression.

> [!NOTE]
> Keep enough requests in-flight to keep the pipeline full. For example, if you're adding to the queues every 16.7 ms, 33.4 MB of compressed data can load during that interval.

To keep the pipeline full while adding intervals, keeping 33.4 MB plus 32 MiB of requests in flight. This is an approximate total of 64 MiB. However, because the actual throughput from the NVMe SSD can vary over time, and the 2000-MB/s guarantee is during any 250 ms period, titles should keep more than this 64-MiB minimum in flight to help maximize throughput.

The following are other factors that are specific to the nature of the MDU hardware implementation.

* For each job that's submitted to the MDU hardware, there's a small initialization and setup cost. Avoid large numbers of small jobs. In practice, if you're trying to approach the throughput of the NVMe SSD, the lower size limit for requests is 32 KiB compressed (64 KiB decompressed).

  * However, maximum throughput is only achieved with stream sizes that are two to four times this size. Read throughput of the 4K content from the Insects HDR demo, by using the packaging option has a sharp decline for an uncompressed size that's under 64-KiB as shown in figure 11 and figure 12.

   **Figure 11.   Shows the load throughput of Insects HDR 4K content pool, BC1, by using the packaging option**

   ![Screenshot of the load throughput of Insects HDR 4K content pool, BC1, by using the packaging option](DSMDU_BC1_Throughput.png)

   **Figure 12.   Shows the load throughput of Insects HDR 4K content, BC7, by using the packaging option**

   ![Screenshot of the load throughput of Insects HDR 4K content, BC7, by using the packaging option](DSMDU_BC7_Throughput.png)

* Large requests that are greater than 512 KiB of compressed data are separated into multiple IO requests, and then they're submitted to the MDU as multiple requests after data is retrieved from the NVMe SSD. This has a small, but measurable effect on the throughput of large requests, most affecting data stream sizes that compress to just over this threshold size.

* Compression ratio directly scales the final throughput of decompressed bytes to title memory. RDO, or BC7 mode restrictions, produce a two-fold effect, smaller compressed size, and faster load times. For more information and examples, see the [BC7 Encoder Mode Restrictions](#BC7_modes) section and the [RDO](#RDO) section of this topic.

* For texture data that uses XBTC SFS 64-KiB tiling, in conjunction with BCPack and Deflate on a per-tile basis, produces the best hardware-supported compression, combined with the highest (or comparable) throughput to other options.

## See also

[DirectStorage](../gdk-dev\console-dev\overviews\file-system/storage.md)

[DirectStorage Usage and Internal Details](../gdk-dev\console-dev\overviews\file-system/storage.md)

[Analyzing DirectStorage performance](../tools\tools-console\pix/pix-directstorage.md)

[GDK samples list](../gdk-dev\development-downloads/gdk-samples-list.md)


