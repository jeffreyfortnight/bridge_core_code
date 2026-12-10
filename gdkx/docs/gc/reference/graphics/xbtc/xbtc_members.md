---
author: sdgmiller
title: "XBTC (API contents)"
description: "Xbox Texture Compressor (XBTC) API reference material for the Microsoft Game Development Kit (GDK)."
kindex: XBTC
ms.author: jstanard
ms.topic: conceptual
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTC  
  
Xbox Texture Compressor (XBTC) API reference material for the Microsoft Game Development Kit (GDK).  
  
  
## Interfaces  
  
| Interface | Description |  
| --- | --- |  
| [XBTCArchive](./interfaces/XBTCArchive/xbtcarchive.md) | Represents an Xbox Texture Compressor (XBTC) archive. |  
| [XBTCArchiveReader](./interfaces/XBTCArchiveReader/xbtcarchivereader.md) | Reads an Xbox Texture Compressor (XBTC) archive. |  
| [XBTCArchiveWriter](./interfaces/XBTCArchiveWriter/xbtcarchivewriter.md) | Contains methods for writing an archive to a file. |  
| [XBTCRefCountedResource](./interfaces/XBTCRefCountedResource/xbtcrefcountedresource.md) | Reserved for internal use. |  
| [XBTCStreamingTextureReader](./interfaces/xbtcstreamingtexturereader/xbtcstreamingtexturereader.md) | Helper class for looking up stream indices associated with PRT texture regions |  
| [XBTCTextureContainer](./interfaces/XBTCTextureContainer/xbtctexturecontainer.md) | A container to hold texture data throughout the compression pipeline. |  
  
## Functions  
  
| Function | Description |  
| --- | --- |  
| [XBTCBlockCompressTexture](./functions/xbtcblockcompresstexture.md) | Creates, allocates a texture container for, and block-compresses a linear texture. |  
| [XBTCCompressBuffer](./functions/xbtccompressbuffer.md) | Compresses a buffer with arbitrary data and appends it to the archive. |  
| [XBTCCompressStream](./functions/xbtccompressstream.md) | Compresses a single texture stream. |  
| [XBTCCompressStreamAlloc](./functions/xbtccompressstreamalloc.md) | Creates and allocates a texture container for a compressed stream from an uncompressed stream. |  
| [XBTCCompressTexture](./functions/xbtccompresstexture.md) | Compresses a tiled texture and appends it to the archive. |  
| [XBTCCreateArchive](./functions/xbtccreatearchive.md) | Creates an XBTC archive. |  
| [XBTCCreateBuffer](./functions/xbtccreatebuffer.md) | Creates a generic data container. |  
| [XBTCCreateLinearTexture](./functions/xbtccreatelineartexture.md) | Creates and allocates a texture container for a linear texture. |  
| [XBTCDecompressAndDetileTextureAlloc](./functions/xbtcdecompressanddetiletexturealloc.md) | Creates and allocates a texture container for a linear texture by decompressing and detiling a texture from an archive. |  
| [XBTCDecompressStream](./functions/xbtcdecompressstream.md) | Creates a decompressed stream from a compressed stream and writes to pre-allocated memory. |  
| [XBTCDecompressTexture](./functions/xbtcdecompresstexture.md) | Decompresses an archived texture into tiled memory. |  
| [XBTCDecompressTextureAlloc](./functions/xbtcdecompresstexturealloc.md) | Creates and allocates a texture container for a tiled texture by decompressing a texture from an archive. |  
| [XBTCDetileTexture](./functions/xbtcdetiletexture.md) | Creates a linear texture container and detiles the source texture into the new container. |  
| [XBTCFreeCompressedStream](./functions/xbtcfreecompressedstream.md) | Frees the memory allocated to hold a compressed stream. |  
| [XBTCFreeResource](./functions/xbtcfreeresource.md) | Free the memory associated with an XBTC resource. |  
| [XBTCGetRelativeStreamIndex(unit32_t,uint32_t)](./functions/xbtcgetrelativestreamindex_2.md) | Get the index of a stream for a mip-streamed texture from the mip level. |  
| [XBTCGetRelativeStreamIndex](./functions/xbtcgetrelativestreamindex-overloads.md) | Gets the relative index of a stream. |  
| [XBTCGetRelativeStreamIndex(ptrdiff_t,uint32_t,uint32_t)](./functions/xbtcgetrelativestreamindex.md) | Gets the index of a stream for a paged texture relative to the base address of that texture. |  
| [XBTCTileAndCompressTexture](./functions/xbtctileandcompresstexture.md) | Tiles, compresses, and writes a linear texture to an archive. |  
| [XBTCTileTexture](./functions/xbtctiletexture.md) | Creates and allocates a texture container for a tiled texture by swizzling the memory of a linear texture container. |  
  
## Structures  
  
| Structure | Description |  
| --- | --- |  
| [XBTC_ARCHIVE_HEADER](./structs/xbtc_archive_header.md) | The 16-byte header of an XBTC archive. |  
| [XBTC_BUFFER_INFO](./structs/xbtc_buffer_info.md) | Description of a buffer in the archive. |  
| [XBTC_COMPRESSION_STATS](./structs/xbtc_compression_stats.md) | Statistics that measure the compression process. |  
| [XBTC_ENCODING_OPTIONS](./structs/xbtc_encoding_options.md) | Encoding options for [XBTCBlockCompressTexture](./functions/xbtcblockcompresstexture.md). |  
| [XBTC_ENCODING_STATS](./structs/xbtc_encoding_stats.md) | Statistics that measure the BCn encoding process. |  
| [XBTC_OFFSET_AND_INDEX](./structs/xbtc_offset_and_index.md) | Information about the stream data for a texture in an archive. |  
| [XBTC_STREAM_INFO](./structs/xbtc_stream_info.md) | Information about a compressed stream in a resource. |  
| [XBTC_TEXTURE_INFO](./structs/xbtc_texture_info.md) | Information about a texture in an archive. |  
  
## Enumerations  
  
| Enumeration | Description |  
| --- | --- |  
| [XBTC_COMPRESSION_FLAGS](./enums/xbtc_compression_flags.md) | Represents the available texture compression options. |  
| [XBTC_STREAM_GRANULARITY](./enums/xbtc_stream_granularity.md) | Texture streaming options. |  
| [XBTC_TEX_DIMENSION](./enums/xbtc_tex_dimension.md) | Represents the dimensionality of a texture. |  
| [XBTC_TILING_MODE](./enums/xbtc_tiling_mode.md) | Represents the tiling mode of a tiled texture. |  
  

## See also  
  
[Xbox Texture Compressor (XBTC)](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbox-texture-compressor).  
  
