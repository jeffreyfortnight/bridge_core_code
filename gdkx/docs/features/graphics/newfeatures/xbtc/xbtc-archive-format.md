---
author: sdgmiller
title: "XBTC archive file specification"
description: "Describes the archive file specification that's used by the Xbox Texture Compressor (XBTC) tool."
kindex:
- xbtc, archive file specification
- xbc
- xbox texture compression
- hardware decompression unit
ms.author: jstanard
ms.topic: article
ms.date: 02/04/2020
edited: 06/01/2020
permissioned-type: private
---

# Xbox Texture Compressor (XBTC) archive file specification  

The archive file format is defined in `XBTC.h` but is explained in detail in this topic. 

> [!NOTE]
> The archive format is subject to change and includes a rolling version number. When invoked without options, [XBTC.exe](../gc\reference\graphics\xbtc\interfaces\XBTCArchiveReader\methods/xbtcarchivereader_xbtcarchivereader.md) displays its current archive version number. Attempting to load an archive with a different version by using `XBTC.lib` fails.

Each archive begins with a header, starting with the FOURCC code "XBTC" followed by a 1-byte version number. (Version "2" is documented here.) The header looks like the following.

```c++
    struct XBTC_ARCHIVE_HEADER
    {
        uint32_t    Identifier;             // File identifier; "XBTC" as char[].
        uint32_t    Version         : 8;    // Archive format version.
        uint32_t    TextureCount    : 24;   // Number of individual textures in archive.
        uint64_t    DataOffset      : 24;   // Header + Index size in bytes.
        uint64_t    DataSize        : 40;   // Size of all data streams in bytes.
    };
```

The archive format supports multiple textures, but `XBTC.exe` doesn't currently provide the ability to combine archives or append textures to an archive. The data offset field represents the size of the TOC. It also represents the seek distance from the start of the archive to the compressed stream data. In the (future) case where the TOC is stored in a separate file, the data offset can be 0, indicating that the compressed streams begin at the start of their own file. When contained in one file, `DataOffset` + `DataSize` should equal the size in bytes of the archive.   

After the archive header, there will be a number of texture descriptions. This number is equal to `TextureCount`. Following the texture descriptions will be the same number of stream seek offsets, representing where each texture's data begins.

```c++
    enum XBTC_TEX_DIMENSION
    {
        XBTC_TEX_DIMENSION_1D,              // 1D Texture or Buffer.
        XBTC_TEX_DIMENSION_2D,              // 2D Texture or Texture Array.
        XBTC_TEX_DIMENSION_3D,              // 3D (Volume) Texture.
        XBTC_TEX_DIMENSION_CUBE             // Cubemap or Cubemap Array.
    };

    enum XBTC_TILING_MODE
    {
        XBTC_TILING_SCARLETT_LINEAR,        // Texel elements are arranged in row major order, mips are 256-byte-aligned.
        XBTC_TILING_SCARLETT_256B,          // Tiles are 256 bytes (NO mip tail).
        XBTC_TILING_SCARLETT_4KB,           // Tiles are 4 KB (4 KB mip tail).
        XBTC_TILING_SCARLETT_64KB,          // Tiles are 64 KB (64 KB mip tail).
        XBTC_TILING_SCARLETT_64KB_PRT,      // Tiles are 64 KB, compressed individually for partial residency.
        XBTC_TILING_STANDARD_SWIZZLE        // D3D Standard Swizzle (64 KB tiles).
    };

    struct XBTC_TEXTURE_INFO
    {
        uint64_t    Format          : 8;    // DXGI_FORMAT
        uint64_t    Dimension       : 2;    // XBTC_TEX_DIMENSION
        uint64_t    Width           : 14;   // Width in pixels of mip 0 (minus 1).
        uint64_t    Height          : 14;   // Height in pixels of mip 0 (minus 1).
        uint64_t    Depth           : 11;   // Depth or array count (minus 1).
        uint64_t    TileMode        : 3;    // XBTC_TILING_MODE
        uint64_t    MipCount        : 4;    // Total number of LODs.
        uint64_t    MipStreams      : 4;    // Number of streamable LODs (excluding base).
        uint64_t    Reserved        : 4;
    };

    struct XBTC_OFFSET_AND_INDEX
    {
        uint64_t    BaseOffset      : 40;   // Base offset into data chunk.
        uint64_t    NextIndex       : 24;   // Base stream index of *next* resource.
    };
```

`XBTC_TEXTURE_INFO` is a compact representation of a `D3D12_RESOURCE_DESC` such that the texture can be described at load time. These details can be used to compute memory sizes, offsets, and alignments. The offset and index are used for determining which compressed streams map to a texture and the 40-bit seek offset to the start of the stream data. This allows for 1 TB archives and as many as 16M individual streams. The total number of streams is indicated by the last texture's `NextIndex`. Following the per-texture information is detailed per-stream information. 

```c++
    struct XBTC_STREAM_INFO
    {
        uint32_t RelativeOffset             // Stream start offset (relative to base).
        uint32_t CompressedSize;            // Length of compressed stream.
        uint32_t InflatedSize;              // Size of stream before Deflate.
        uint32_t UncompressedSize;          // Uncompressed stream size.
    };
```

The compression codecs that were used on the stream can be inferred from the various sizes contained in the stream information. If `CompressedSize` is less than `InflatedSize`, `Deflate` was used. If `InflatedSize` is less than `UncompressedSize`, `BCPack` was used. Both or neither can be used. 

After the `StreamInfo` array, padding can be inserted to align the compressed stream data to 16 bytes. Compressed stream data makes up the remainder of the file.

## See also  

[Xbox Texture Compressor overview](xbox-texture-compressor.md)  

[XBTC.exe](../gc\reference\graphics\xbtc\interfaces\XBTCArchiveReader\methods/xbtcarchivereader_xbtcarchivereader.md)  

[Xbox Series X&#124;S graphics feature overviews](../features\graphics/graphics-newfeatures-toc.md)  


