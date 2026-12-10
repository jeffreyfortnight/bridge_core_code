---
author: sdgmiller
title: "XBTCTextureContainer (Interface contents)"
description: "A container to hold texture data throughout the compression pipeline."
kindex: XBTCTextureContainer
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCTextureContainer  
  
A container to hold texture data throughout the compression pipeline.

## Syntax  
  
```cpp  
class XBTCTextureContainer : public XBTCRefCountedResource  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [GetSubresourceMemory](./methods/xbtctexturecontainer_getsubresourcememory.md) | Gets a pointer to the start of a subresource's memory. |  
| [GetSubresourcePitch](./methods/xbtctexturecontainer_getsubresourcepitch.md) | Gets the row pitch of the subresource. |  
| [GetSubresourceSize](./methods/xbtctexturecontainer_getsubresourcesize.md) | Gets the memory size of the subresource. |  
| [GetTextureMemory](./methods/xbtctexturecontainer_gettexturememory.md) | Gets the base pointer of texture data. |  
| [GetTextureSize](./methods/xbtctexturecontainer_gettexturesize.md) | Gets the  total size of texture data. |  
  
  
## Remarks  
  
`XBTCTextureContainer` holds texture data throughout the compression pipeline. 
  
Methods that allocate texture containers include [XBTCDecompressTextureAlloc](../../functions/xbtcdecompresstexturealloc.md) and [XBTCDecompressAndDetileTextureAlloc](../../functions/xbtcdecompressanddetiletexturealloc.md).
  
[XBTCDecompressTexture](../../functions/xbtcdecompresstexture.md) requires a pre-allocated texture container.
  
## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
## See also  
  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


