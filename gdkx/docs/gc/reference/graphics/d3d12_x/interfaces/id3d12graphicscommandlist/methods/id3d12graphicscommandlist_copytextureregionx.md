---
author: sdgmiller
title: "CopyTextureRegionX (Xbox One family)"
description: "Uses the GPU to copy texture data between two locations. Both the source and destination may reference the texture data located within a buffer resource or texture resource."
kindex:
- ID3D12GraphicsCommandList::CopyTextureRegionX
- CopyTextureRegionX
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::CopyTextureRegionX (Xbox One family)  

Uses the GPU to copy texture data between two locations. Both the source and destination can reference the texture data located within a buffer resource or texture resource.

## Syntax  
  
```cpp
void CopyTextureRegionX(  
         const D3D12_TEXTURE_COPY_LOCATION *pDst,  
         UINT DstX,  
         UINT DstY,  
         UINT DstZ,  
         const D3D12_TEXTURE_COPY_LOCATION *pSrc,  
         const D3D12_BOX* pSrcBox,  
         D3D12XBOX_COPY_FLAGS Flags  
)  
```  
  
### Parameters  
  
**pDst* &nbsp;&nbsp;\_In\_  
Type: [D3D12_TEXTURE_COPY_LOCATION](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_texture_copy_location)  
  
Specifies the destination. The subresource referred to must be in the D3D12_RESOURCE_STATE_COPY_DEST state.  

*DstX* &nbsp;&nbsp;  
Type: UINT  
  
The x-coordinate of the upper-left corner of the destination region.  

*DstY* &nbsp;&nbsp;  
Type: UINT  
  
The y-coordinate of the upper-left corner of the destination region. For a 1D subresource, this must be zero.  

*DstZ* &nbsp;&nbsp;  
Type: UINT  
  
The z-coordinate of the upper-left corner of the destination region. For a 1D or 2D subresource, this must be zero.  

**pSrc* &nbsp;&nbsp;\_In\_  
Type: [D3D12_TEXTURE_COPY_LOCATION](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_texture_copy_location)  
  
Specifies the source. The subresource referred to must be in the D3D12_RESOURCE_STATE_COPY_SOURCE state.  

*pSrcBox* &nbsp;&nbsp;\_In\_opt\_  
Type: [D3D12_BOX*](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_box)  
  
Specifies an optional D3D12_BOX that sets the size of the source texture to copy.  

*Flags* &nbsp;&nbsp;  
Type: [D3D12XBOX_COPY_FLAGS](../../../enums/d3d12xbox_copy_flags.md)  
  
Copy flags.  
  
### Return value

Type: void
  
## Remarks

For additional information about usage of this method, see the remarks section of the D3D12 method [CopyTextureRegion](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12graphicscommandlist-copytextureregion).
  
The difference between this method and **CopyTextureRegion** is the addition of the **Flags** parameter.

## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)  
[CopyBufferRegion](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12graphicscommandlist-copybufferregion)

