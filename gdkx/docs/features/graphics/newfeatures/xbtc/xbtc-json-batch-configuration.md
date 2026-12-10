---
author: sdgmiller
title: "JSON batch configuration"
description: "Describes JSON batch configuration. A series of textures can be compressed to a single archive by using a JSON configuration file. The JSON file contains a section for global options as well as a list of textures with their associated options."
kindex:
- xbtc, JSON Batch Configuration
- xbc
- xbox texture compression
- hardware decompression unit
- JSON Batch Configuration, xbtc
ms.author: jstanard
ms.topic: article
ms.date: 02/04/2020
edited: 06/01/2020
permissioned-type: private
---

# JSON batch configuration  

A series of textures can be compressed to a single archive by using a JSON configuration file. The JSON file contains a section for global options as well as a list of textures with their associated options. For information about the JSON language definition, see [https://www.json.org](https://www.json.org).  

An XBTC batch file is a JSON object, defined by enclosing curly braces ('{ ... }'). There are two subobjects: "Options" and "Textures". "Options" is an object containing global settings. "Textures" is an array of objects, each specifying a texture to be processed in order. This order defines each texture's archive index. 

## Options example

```
{   // Opening brace for JSON object. 
 
    "Options": { 
        "ArchiveName": "MyArchive.xbtc", 
        "TilingMode": "64KB" 
    }, 
```

**ArchiveName&lt;string>:**  Specify the destination file path and file name. After the batch processing has been completed, this will be resultant file. If omitted, an archive will be created by using the source JSON path as a model, replacing the file extension with ".xbtc".  

**TilingMode&lt;string>:**  Specify a default tiling mode for the archive. Individual textures can override this tiling mode. If omitted, the default tiling mode is 4 KB.  

**UseZopfli&lt;bool>:**  Replace `Zlib` with `Zopfli` as the `Deflate` implementation. This is slower but yields better compression. Can be overridden by the command-line flag.  

**BC7Modes&lt;string>:** Specify a default BC7 mode restriction mask. This will apply to all BC7 encoding unless a texture overrides the default.


## Textures example  

```
    "Textures": [ 
        { 
            "Source": "Kodak/kodim01.png", 
            "GenerateMips": true, 
            "EncodeFormat": "DXGI_FORMAT_BC1_UNORM_SRGB" 
        }, 
        { 
            "Source": "art/masks.png", 
            "GenerateMips": true, 
            "EncodeFormat": "DXGI_FORMAT_BC7_UNORM", 
            "ImageType": "XYZW", 
            "TilingMode":  "SFS" 
        }, 
        { 
            "Source": "assets/normals.dds", 
            "TilingMode":  "64K", 
            "MipStreams":  2 
 
 
        } // No trailing comma for last array item. 
    ] 
 
} // Closing brace for JSON object. 
```
  
**Source&lt;string>:** The source file path.  

**GenerateMips&lt;bool>:** Generate a full mip chain for the texture during load. We don't recommend this option for BC-encoded textures.  

**MipStreams&lt;int>**: Designate how many top mip levels will be streamed. The remaining mip levels will be compressed as a single stream for the initial load.   

**EncodeFormat&lt;string>**: If specified, the texture is re-encoded by using the provided BC format. The name follows the same shorthand as the command-line option. For example, "BC7" refers to `DXGI_FORMAT_BC7_UNORM`. A non-BC format will be ignored.

**BC7Modes&lt;string>:** When encoding BC7 formats, restrict which modes can be tried with a bit mask. For example, "0x14" implies only modes 2 and 4.

**ImageType&lt;string>:** Same as the command-line option. Specifies channel correlation for error metrics. Possible values include "X", "XY", "XYZ", "XYZW", "RGB", "RGBA", and "HDR".  

**TilingMode&lt;string>:** Same as the command-line option. Values include "256B", "4KB", "64KB", "SFS", and "D3D" (for D3D Standard Swizzle).  

**ExportDDS&lt;string>:** When encoding a BCn texture prior to compression, you can save an uncompressed copy for visual inspection. Provide the path to the destination file.  