---
author: sdgmiller
title: "XBTCArchiveReader::GetTextureInfo"
description: "Gets information about a texture in an archive."
kindex: XBTCArchiveReader::GetTextureInfo
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCArchiveReader::GetTextureInfo  

Gets information about a texture in an archive.  
  
## Syntax  
  
```cpp
XBTC_TEXTURE_INFO* GetTextureInfo(  
         uint32_t ResourceIdx  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters  
  
*ResourceIdx* &nbsp;&nbsp;  
Type: uint32_t  
  
The zero-based index of the texture.  
  
<a id="retvalSection"></a>
  
### Return value
  
Type: [XBTC_TEXTURE_INFO](../../../structs/xbtc_texture_info.md)\*  
  
The `XBTC_TEXTURE_INFO` structure for the specified texture, if successful; otherwise, `nullptr`.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This method returns information about a texture, such as the format, dimension, and number of Level of Detail (LOD) mipmaps. If the value of `ResourceIdx` is set to the index of an existing texture, then this method returns an [XBTC_TEXTURE_INFO](../../../structs/xbtc_texture_info.md) structure that contains information about the texture. 
If the value of `ResourceIdx` is set a value equal to or greater than the number of textures in the archive, this method returns `nullptr`. For more information about the contents and structure of an XBTC archive, see [Xbox Texture Compressor (XBTC) archive file specification](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbtc-archive-format).  
  
<a id="requirementsSection"></a>
  
## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[GetStreamInfo](../gc\reference\graphics\xbtc\interfaces\XBTCArchiveReader/xbtcarchivereader.md)  
[GetTextureOffset](../gc\reference\graphics\xbtc\interfaces\XBTCArchiveReader/xbtcarchivereader.md)  
[XBTCArchive](./xbtcarchivereader_xbtcarchivereader.md)  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


