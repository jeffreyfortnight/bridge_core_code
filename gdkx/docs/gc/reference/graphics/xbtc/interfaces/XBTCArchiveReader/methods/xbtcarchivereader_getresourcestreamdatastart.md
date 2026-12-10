---
author: sdgmiller
title: "XBTCArchiveReader::GetResourceStreamDataStart"
description: "Gets the starting byte address of the stream data for a texture."
kindex: XBTCArchiveReader::GetResourceStreamDataStart
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCArchiveReader::GetResourceStreamDataStart  

Gets the starting byte address of the stream data for a texture.  

<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
uint8_t* GetResourceStreamDataStart(  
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

Type: uint8_t\*
  
The starting byte address for the stream data of the specified texture in the archive, if successful; otherwise, returns `nullptr`.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This method returns the byte address for the start of the compressed stream data associated with the specified texture in an XBTC archive. If `ResourceIdx` is set to a value equal to or greater than the number of textures in the archive, this method returns `nullptr`. 
We can only return the stream address if it's in memory. Therefore, this method should be used with [OpenFromMemory()](./xbtcarchivereader_openfrommemory.md) and not `OpenFromFile()`. 
With an open file, one needs the seek offset instead. 
  
For more information about the contents and structure of an XBTC archive, see [Xbox Texture Compressor (XBTC) archive file specification](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbtc-archive-format).  
  
<a id="requirementsSection"></a>
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[GetResourceCompressedSize](../gc\reference\graphics\xbtc\interfaces\XBTCArchiveReader/xbtcarchivereader.md)  
[XBTCArchiveReader](./xbtcarchivereader_xbtcarchivereader.md)  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


