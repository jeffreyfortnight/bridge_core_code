---
author: sdgmiller
title: "XBTCGetRelativeStreamIndex(ptrdiff_t,uint32_t,uint32_t)"
description: "Gets the index of a stream for a paged texture relative to the base address of that texture."
kindex: XBTCGetRelativeStreamIndex
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCGetRelativeStreamIndex(ptrdiff_t,uint32_t,uint32_t)  
  
Gets the index of a stream for a paged texture relative to the base address of that texture.
  

## Syntax  
  
```cpp
int32_t XBTCGetRelativeStreamIndex(  
         ptrdiff_t OffsetFromBaseAddr,  
         size_t BaseTextureSize,  
         size_t PageSize= 0x10000  
)  
```  
  
### Parameters  
  
*OffsetFromBaseAddr* &nbsp;&nbsp;  
Type: ptrdiff_t  
  
The offset amount, in bytes, from the base address for the resource.
  
*BaseTextureSize* &nbsp;&nbsp;  
Type: size_t  
  
The size, in bytes, of the base texture.
  
*PageSize* &nbsp;&nbsp;  
Type: size_t  
  
Size, in bytes, of a page of memory. If this value is not specified, the default value is 64 KB (0x10000).
  
### Return value
  
Type: int32_t
  
Returns the relative stream index associated with the resource, or -1 if *OffsetFromBaseAddr* is not aligned to a page boundry.
  
## Remarks  
  
This method returns the relative stream index associated with the resource.  
Stream indices can be identified either from relative virtual memory addressing in the case of paged textures, such as Sampler Feedback Streaming (SFS), or by the mip level in all other cases. Use this function for page textures.
The stream index offset should be added to the resource's base stream index to determine the absolute stream index.  
Negative values should be interpreted as errors.  
For SFS, each 64 KB page after the base texture is compressed in order. The base texture is always stream 0.  

For more information about mip-streaming textures, see [XBTCGetRelativeStreamIndex](./xbtcgetrelativestreamindex_2.md). 
  
## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
## See also  
  
[Get relative Mip stream index](./xbtcgetrelativestreamindex_2.md)
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


