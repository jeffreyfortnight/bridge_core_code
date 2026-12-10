---
author: sdgmiller
title: "CopyResourceX (Xbox One family)"
description: "Copies the entire contents of the source resource to the destination resource."
kindex:
- ID3D12GraphicsCommandList::CopyResourceX
- CopyResourceX
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::CopyResourceX (Xbox One family)  

Copies the entire contents of the source resource to the destination resource.  

## Syntax  
  
```cpp
void CopyResourceX(  
         ID3D12Resource* pDstResource,  
         ID3D12Resource* pSrcResource,  
         D3D12XBOX_COPY_FLAGS Flags  
)  
```  
  
### Parameters  
  
*pDstResource* &nbsp;&nbsp;\_In\_  
Type: [ID3D12Resource](../../id3d12resource/id3d12resource.md)*  
  
A pointer to the ID3D12Resource interface that represents the destination resource.  

*pSrcResource* &nbsp;&nbsp;\_In\_  
Type: [ID3D12Resource](../../id3d12resource/id3d12resource.md)*  
  
A pointer to the ID3D12Resource interface that represents the source resource.  

*Flags* &nbsp;&nbsp;  
Type: [D3D12XBOX_COPY_FLAGS](../../../enums/d3d12xbox_copy_flags.md)  
  
A bitwise-OR'd combination of **D3D12XBOX_COPY_FLAGS** enumeration constants that specifies how the resource is copied.
  
### Return value

Type: void
  
## Remarks  
  
The addition of the *Flags* parameter differentiates this method from the D3D12 method **CopyResource**.
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)
  

