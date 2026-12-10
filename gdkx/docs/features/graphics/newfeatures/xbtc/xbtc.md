---
author: sdgmiller
title: "Xbox Texture Compressor tool (XBTC.exe)"
description: "Describes XBTC.exe as a tool for compressing BC-encoded DDS textures for use on Xbox Xbox Series X&#124;S."
kindex:
- xbtc.exe
- xbc
- xbtc, command line tool
- xbox texture compression
- hardware decompression unit
ms.author: jstanard
ms.topic: article
ms.date: 02/04/2020
edited: 05/01/2020
permissioned-type: private
---

# Xbox Texture Compressor tool (XBTC.exe)

`XBTC.exe` is a tool for compressing textures for use on Xbox Series X&#124;S consoles. Textures are tiled according to Xbox Series X&#124;S native swizzle patterns (or D3D Standard Swizzle). Mip tails are packed for 4 KB and 64 KB modes. To facilitate texture streaming, top mip levels can be compressed individually. The default is to use 4 KB tiling, which balances compactness with texturing performance. Options and their descriptions are shown in the following table.  

```xbtc.exe <input file> [options]+ ```  

| Option | Description |
| ------ | ----------- |
| `-h`, `--help` | Display a usage information. |
| `-o`, `--output [filename]` | Output a file name. If a name isn't provided, a name is formed with the extension .xbtc. If the output extension is .dds, this option exports an uncompressed .dds file instead of an archive. |
| `-t`, `--tilemode <mode>` | Set tiling mode: <br/> 256B: Tiles are 256 bytes (\*_256B_D).<br/> 4KB: Tiles are 4 KB (\*_4KB_D).<br/> 64KB: Tiles are 64 KB (\*_64KB_D).<br/> D3D: D3D Standard Swizzle (\*_64KB_S). |
| `-s`, `--streamsize <size>` | Set stream size granularity for PRT:<br/> 64KB: Each stream represents one VM page.<br/> 128KB: Streams are two contiguous VM pages.<br/> 256KB: Streams are 2x2 (potentially discontiguous) VM pages.<br/><br/>Note: This forces tiling mode to 64KB. |
| `-m`, `--mipstreams [count]` | Specify how many mip levels should be compressed separately for streaming. If the count is omitted, everything up to the mip tail is compressed separately. |
| `-v`, `--verbose` | Display more information and statistics. |
| `--quiet`, `--silent` | Suppress unnecessary messages. |
| `--report` | Maximum verbosity with statistics. |
| `--validate` | Validate that the compressed archive decompresses correctly. |
| `--nodeflate` | Disable Deflate compression (Zlib). |
| `--nobcpack` | Disable BCPack compression. |
| `--nocompression` | Disable all compression. |
| `--usezopfli` | Enable Zopfli, a slower Zlib replacement that yields better compression. |
| `--genmips` | Generate a mip chain as an image file is loaded (before BC encoding). |
| `-e`, `--encode <format>` | Encode to a BC*n* format. Abbreviations can be used. For example, "BC7", "BC6_SF", and "BC1_SRGB". |
| `--bc7modes <bitmask>` | Restrict `BC7` mode selection during encoding. This can be used to increase compressibility. For example, `--bc7modes 0x14 ->` allows modes 2 and 4. |
| `--quality <level>` | RDO: BC Encoding quality/compression slider [0-15] |
| `--compression <level>` | RDO: Inverse of quality slider:  15 = max compression + least quality |
| `--gpu <ID>` | Select a GPU for computation from list of available GPUs. For a list of GPUs run XBTC.exe without options. |
| `--warp` | Emulate GPU computation using the D3D Warp driver. (experimental) |


## XBTC.exe Subcommands

Additionally, XBTC.exe contains three subcommands to `view`, `extract`, or `compare` resources.  

`XBTC.exe view <img_file> [Options]+`  
View image file or compressed texture resource.  

| View Option | Description |
| ------ | ----------- |
| `--resource <archiveIdx>` | For archives, choose which archived resource |
| `--slice <arrayIdx>` | For array textures, choose which array slice |
| `--mip <mipLevel>` | For mipmaps, choose which mip level |
| `--tonemap [exposure]` | For HDR images, tone map with auto or explicit exposure |


`XBTC.exe extract <archive_file> <output_file> [Options]+`  
Extract a texture from an archive.  

| Extract Option | Description |
| ------ | ----------- |
| `--resource    <archiveIdx>` |  For archives, choose which archived resource |
| `--slice       <arrayIdx>`   |  For array textures, choose which array slice |
| `--mip         <mipLevel>`   |  For mipmaps, choose which mip level |
| `--tonemap     [exposure]`   |  For HDR images, tone map with auto or explicit exposure |


`XBTC.exe compare <img_file1> <img_file2> [Options]+`  
Compare two image files for differences.  

| Compare Option | Description |
| ------ | ----------- |
| `--resource    <archiveIdx>`  |   # For archives, choose which archived resource |
| `--slice       <arrayIdx>`    |   # For array textures, choose which array slice |
| `--mip         <mipLevel>`    |   # For mipmaps, choose which mip level |
| `--channels    <numChannels>` |   # Specify channel count |


## Remarks  

Invoking `XBTC.exe` without parameters displays an "About" message with instructions for getting help. Typical invocations begin with a source texture path and specifying output with `-o <output path>`. If the input is a [JSON file](./xbtc-json-batch-configuration.md), batch processing is initiated.

## See also  
[Xbox Texture Compressor overview](xbox-texture-compressor.md)  
[XBTC archive file specification](./xbtc-archive-format.md)  
[JSON batch configuration](./xbtc-json-batch-configuration.md)  
[Xbox Series X&#124;S graphics feature overviews](../features\graphics/graphics-newfeatures-toc.md)  
[Optimizing Compressed Content using DirectStorage and XBTC](../../../console/storage/directstorage/directstorage-compression.md)


