---
author: sdgmiller
title: "XBTCArchiveReader::GetResourceStreamCount"
description: "Gets the number of streams for a texture."
kindex: XBTCArchiveReader::GetResourceStreamCount
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCArchiveReader::GetResourceStreamCount  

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
  
`XBTCArchiveReader_GetResourceStreamCount` returns the number of streams associated with the specified texture in the XBTC archive. 
The number of streams is computed as the difference between the previous resource's 'NextIndex' value and this resource's 'NextIndex'. 
When this is the 0th resource, the previous resource's 'NextIndex' is assumed to be '0'.
For more information about the contents and structure of an XBTC archive, see [Xbox Texture Compressor (XBTC) archive file specification](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbtc-archive-format).  
  
<a id="requirementsSection"></a>
  
## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[GetTextureOffset](../gc\reference\graphics\xbtc\interfaces\XBTCArchiveReader/xbtcarchivereader.md)  
[XBTCArchiveReader](./xbtcarchivereader_xbtcarchivereader.md)  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


