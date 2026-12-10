---
author: sdgmiller
title: "Xbox Texture Compressor overview (contents)"
description: "The Xbox Series X&#124;S console family features a hardware decompression unit that's capable of decompressing data directly from NVMe storage into memory with negligible CPU assistance."
kindex:
- xbtc, overview
- xbc
- xbox texture compressor overview
- hardware decompression unit
ms.author: jstanard
ms.topic: article
ms.date: 02/04/2020
edited: 03/25/2020
permissioned-type: private
---

# Xbox Texture Compressor overview

The Xbox Series X&#124;S console family features a hardware decompression unit that's capable of decompressing data directly from NVMe storage into memory with negligible CPU assistance. Two compression algorithms are supported. The first is a new rANS-based compression algorithm designed expressly for BC*n* texture data that we refer to as *BCPack*. The second is the familiar Deflate algorithm (i.e. Zlib), now with a full 32 KB window.

The decompression pipeline allows for both algorithms to be used in series with no loss in throughput. There are two decompression units that act in parallel for a combined write speed that can exceed 6 GB per second. To use the decompression units, developers should leverage the [DirectStorage](../reference\system\dstorage/dstorage_members.md) API. This low-level, asynchronous API was designed to minimize CPU overhead when issuing NVMe read requests and exposes fixed functionality such as decompression and texture swizzling operations.  

For more information, see the sample: Graphics\TextureCompression

## Xbox Texture Compressor Tool (XBTC)

To take advantage of the in-built hardware decompression in Xbox Series X&#124;S, we offer a software compressor tool called [*XBTC.exe*](../gc\reference\graphics\xbtc\interfaces\XBTCArchiveReader\methods/xbtcarchivereader_xbtcarchivereader.md). Currently, the tool only supports compressing BC*n* textures, but non-BC*n* textures may be BC-encoded on demand (when you provide a target BC*n* format.)

XBTC comes in the form of a [command-line tool](../gc\reference\graphics\xbtc\interfaces\XBTCArchiveReader\methods/xbtcarchivereader_xbtcarchivereader.md) for offline texture processing. The tool outputs an [XBTC archive file](./xbtc-archive-format.md) specifically designed for efficient interaction with DirectStorage. A header file (`XBTC.h`) to be included by your Xbox Series X&#124;S title is also provided. This allows for easy consumption of the archive file format. *The tool can also emit a block compressed DDS file if you utilize the BC encoder and the output path has a .dds extension.*

[XBTC.exe](../gc\reference\graphics\xbtc\interfaces\XBTCArchiveReader\methods/xbtcarchivereader_xbtcarchivereader.md) consumes a texture file and compresses it to a single-texture archive. Depending on streaming preferences (memory pages or mip levels), the number of compressed streams can vary. The archive table of contents (TOC) allows for seeking individual compressed streams. An archive may contain multiple textures (and buffers) such that the TOC can be contained in memory, allowing for efficient retrieval of specific sub-streams with DirectStorage.

[XBTC.exe](../gc\reference\graphics\xbtc\interfaces\XBTCArchiveReader\methods/xbtcarchivereader_xbtcarchivereader.md) can also process a batch of textures and compress them to a multi-texture archive. To use this capability, you define the archive contents and compression options in a JSON file which you provide as input instead of an image file.

## XBTC custom tool DLL

Another way to utilize XBTC compression is by writing your own C++ tools and leveraging XBTC from a DLL. XBTC.dll is available as a Windows binary. The exports are defined in XBTC.h and contain functionality for block compressing (BCn encoding), tiling/detiling, and compressing/decompressing. Add XBTC.lib to your tool's linker inputs to import the DLL.

## In this section  
  
[Xbox Texture Compressor tool (XBTC.exe)](../gc\reference\graphics\xbtc\interfaces\XBTCArchiveReader\methods/xbtcarchivereader_xbtcarchivereader.md)  
Describes XBTC.exe as a tool for compressing BC-encoded DDS textures for use on Xbox Xbox Series X&#124;S.

[XBTC archive file specification](./xbtc-archive-format.md)  
Describes the archive file specification that's used by the Xbox Texture Compressor (XBTC) tool.

[JSON batch configuration](./xbtc-json-batch-configuration.md)  
Describes JSON batch configuration. A series of textures can be compressed to a single archive by using a JSON configuration file. The JSON file contains a section for global options as well as a list of textures with their associated options.


## Reference API documentation

- [Dstorage (API contents)](../reference\system\dstorage/dstorage_members.md)
## See also
[Xbox Series X&#124;S graphics feature overviews](../features\graphics/graphics-newfeatures-toc.md)  
[Graphics overview](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist\methods/id3d12graphicscommandlist_dispatchx.md)  
[Graphics](../features\graphics\overviews/graphics.md)  
[Optimizing Compressed Content using DirectStorage and XBTC](../../../console/storage/directstorage/directstorage-compression.md)  


