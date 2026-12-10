---
author: sdgmiller
title: "CopyResource (Xbox One family)"
description: "Copies a resource."
kindex:
- ID3D12XboxDmaCommandList::CopyResource
- CopyResource
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12XboxDmaCommandList::CopyResource (Xbox One family)  

Copies a resource.  

## Syntax  
  
```cpp
void CopyResource(  
         ID3D12Resource* pDstResource,  
         ID3D12Resource* pSrcResource  
)  
```  
  
### Parameters  
  
*pDstResource* &nbsp;&nbsp;\_In\_  
Type: [ID3D12Resource](../../id3d12resource/id3d12resource.md)*
  
A pointer to the destination resource to copy to.  

*pSrcResource* &nbsp;&nbsp;\_In\_  
Type: [ID3D12Resource](../../id3d12resource/id3d12resource.md)*

A pointer to the source resource to copy from.  
  
### Return value

Type: void

## Remarks

**CopyResource** operations are performed on the GPU and do not incur a significant CPU workload linearly dependent on the size of the data to copy.

**CopyResource** can be used to initialize resources which alias the same heap memory. For additional information, see [CreatePlacedResource](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12device-createplacedresource).

For more information on **CopyResource**, see [CopyResource](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12graphicscommandlist-copyresource).
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12XboxDmaCommandList](./id3d12xboxdmacommandlist_jpegdecodememoryx.md)  
[CopyResourceX](../../id3d12graphicscommandlist/methods/id3d12graphicscommandlist_copyresourcex.md)

