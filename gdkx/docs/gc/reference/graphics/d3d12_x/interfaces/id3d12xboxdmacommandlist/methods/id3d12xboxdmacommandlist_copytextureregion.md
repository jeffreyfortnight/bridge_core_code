---
author: sdgmiller
title: "CopyTextureRegion (Xbox One family)"
description: "Copies a region of a source texture to a specified location in a destination texture."
kindex:
- ID3D12XboxDmaCommandList::CopyTextureRegion
- CopyTextureRegion
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12XboxDmaCommandList::CopyTextureRegion (Xbox One family)  

Copies a region of a source texture to a specified location in a destination texture.  

## Syntax  
  
```cpp
void CopyTextureRegion(  
         const D3D12_TEXTURE_COPY_LOCATION *pDst,  
         UINT DstX,  
         UINT DstY,  
         UINT DstZ,  
         const D3D12_TEXTURE_COPY_LOCATION *pSrc,  
         const D3D12_BOX* pSrcBox  
)  
```  
  
### Parameters  
  
**pDst* &nbsp;&nbsp;\_In\_  
Type: [D3D12_TEXTURE_COPY_LOCATION](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_texture_copy_location)  

A pointer to a view description for the destination subresource. This pDstViewDesc parameter can point to a **D3D12_TEXTURE_COPY_LOCATION** or **D3D12_PLACED_PITCHED_SUBRESOURCE_DESC** structure.  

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

Specifies the source location.  

*pSrcBox* &nbsp;&nbsp;\_In\_opt\_  
Type: [D3D12_BOX*](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_box)  
  
Specifies an optional D3D12_BOX that sets the size of the source texture to copy.  

### Return value

Type: void
  
## Remarks  
  
This API is designed such that you can call it frequently without impacting performance.

**CopyTextureRegion** supports only copy; it does not support any stretch, color key, or blend. **CopyTextureRegion** can reinterpret the resource data between a few format types. If your app needs to copy an entire resource, we recommend that you instead use [CopyResource](./id3d12xboxdmacommandlist_copyresource.md).

For additional information, see [CopyTextureRegion](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12graphicscommandlist-copytextureregion) in the D3D12/PC documentation.
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12XboxDmaCommandList](./id3d12xboxdmacommandlist_jpegdecodememoryx.md)  

