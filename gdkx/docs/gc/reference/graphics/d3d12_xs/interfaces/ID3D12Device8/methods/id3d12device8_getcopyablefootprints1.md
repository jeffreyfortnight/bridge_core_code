---
author: sdgmiller
title: "GetCopyableFootprints1 (Xbox Series consoles)"
description: "Gets a resource layout that can be copied."
kindex: ID3D12Device8::GetCopyableFootprints1
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device8::GetCopyableFootprints1 (Xbox Series consoles)  

Gets a resource layout that can be copied. Helps the app fill-in D3D12_PLACED_SUBRESOURCE_FOOTPRINT and D3D12_SUBRESOURCE_FOOTPRINT when suballocating space in upload heaps.

## Syntax  
  
```cpp
void GetCopyableFootprints1(  
         const D3D12_RESOURCE_DESC1* pResourceDesc,  
         UINT FirstSubresource,  
         UINT NumSubresources,  
         UINT64 BaseOffset,  
         D3D12_PLACED_SUBRESOURCE_FOOTPRINT* pLayouts,  
         UINT* pNumRows,  
         UINT64* pRowSizeInBytes,  
         UINT64* pTotalBytes  
)  
```  
  
### Parameters  
  
*pResourceDesc* &nbsp;&nbsp;\_In\_  
Type: [D3D12_RESOURCE_DESC1*](../../../structs/d3d12_resource_desc1.md)  
  
A description of the resource, as a pointer to a D3D12_RESOURCE_DESC1 structure.
  
*FirstSubresource* &nbsp;&nbsp;\_In\_range\_(0,D3D12\_REQ\_SUBRESOURCES)  
Type: UINT  
  
Index of the first subresource in the resource. The range of valid values is 0 to D3D12_REQ_SUBRESOURCES.
  
*NumSubresources* &nbsp;&nbsp;\_In\_range\_(0,D3D12\_REQ\_SUBRESOURCES-FirstSubresource)  
Type: UINT  
  
The number of subresources in the resource. The range of valid values is 0 to (D3D12_REQ_SUBRESOURCES - FirstSubresource).
  
*BaseOffset* &nbsp;&nbsp;  
Type: UINT64  
  
The offset, in bytes, to the resource.
  
*pLayouts* &nbsp;&nbsp;\_Out\_writes\_opt\_(NumSubresources)  
Type: D3D12_PLACED_SUBRESOURCE_FOOTPRINT*  
  
A pointer to an array (of length NumSubresources) of D3D12_PLACED_SUBRESOURCE_FOOTPRINT structures, to be filled with the description and placement of each subresource.
  
*pNumRows* &nbsp;&nbsp;\_Out\_writes\_opt\_(NumSubresources)  
Type: UINT*  
  
A pointer to an array (of length NumSubresources) of integer variables, to be filled with the number of rows for each subresource.
  
*pRowSizeInBytes* &nbsp;&nbsp;\_Out\_writes\_opt\_(NumSubresources)  
Type: UINT64*  
  
A pointer to an array (of length NumSubresources) of integer variables, each entry to be filled with the unpadded size in bytes of a row, of each subresource.

For example, if a Texture2D resource has a width of 32 and bytes per pixel of 4,

then pRowSizeInBytes returns 128.

pRowSizeInBytes should not be confused with row pitch, as examining pLayouts and getting the row pitch from that will give you 256 as it is aligned to D3D12_TEXTURE_DATA_PITCH_ALIGNMENT.
  
*pTotalBytes* &nbsp;&nbsp;\_Out\_opt\_  
Type: UINT64*  
  
A pointer to an integer variable, to be filled with the total size, in bytes.
  
  
### Return value  

None
  
## Remarks  
  
This routine assists the application in filling out D3D12_PLACED_SUBRESOURCE_FOOTPRINT and D3D12_SUBRESOURCE_FOOTPRINT structures, when suballocating space in upload heaps. The resulting structures are GPU adapter-agnostic, meaning that the values will not vary from one GPU adapter to the next. GetCopyableFootprints uses specified details about resource formats, texture layouts, and alignment requirements (from the D3D12_RESOURCE_DESC structure) to fill out the subresource structures. Applications have access to all these details, so this method, or a variation of it, could be written as part of the app.

## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[Sampler Feedback Direct3D 12 API overview](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/sfs/sf-api-design)

[ID3D12Device8](./id3d12device8_serializestateobjectx.md)

  
  

