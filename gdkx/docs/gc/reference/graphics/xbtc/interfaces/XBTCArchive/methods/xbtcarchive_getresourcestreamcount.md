---
author: sdgmiller
title: "XBTCArchive::GetResourceStreamCount"
description: "Gets the number of streams for a texture."
kindex: XBTCArchive::GetResourceStreamCount
ms.author: jstanard
ms.topic: reference
edited: 05/01/2020
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCArchive::GetResourceStreamCount
  
Gets the number of streams for a texture.  

<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
int32_t GetResourceStreamCount(  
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

Type: int32_t  
  
The number of streams associated with the texture, if successful; otherwise, -1.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This method returns the number of streams associated with the specified texture in the XBTC archive. If `ResourceIdx` is set to 0, representing the first texture in the archive, then this method returns the `NextIndex` value of the [XBTC_OFFSET_AND_INDEX](../../../structs/xbtc_offset_and_index.md) structure for the first texture; otherwise, it returns the difference between the `NextIndex` values of the `XBTC_OFFSET_AND_INDEX` structures for the specified texture and the next texture in the archive. If `ResourceIdx` is set to a value equal to or greater than the number of textures in the archive, this method returns -1. For more information about the contents and structure of an XBTC archive, see [Xbox Texture Compressor (XBTC) archive file specification](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbtc-archive-format).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[GetTextureOffset](./xbtcarchive_gettextureoffset.md)  
[XBTCArchive](./xbtcarchivereader_xbtcarchivereader.md)  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


