---
author: jstanard
title: "XGBVHComputer::DeserializeBVH (Xbox Series consoles)"
description: "Deserializes a raytracing acceleration structure \"in place\". This avoids a redundant memory copy after loading from disk."
kindex: XGBVHComputer::DeserializeBVH
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGBVHComputer::DeserializeBVH (Xbox Series consoles)  

Deserialize a BVH "in place". The blob is validated as a serialized BVH and that it has the proper 256-byte alignment and that the BVH was built using the current GDK version. This buffer should be GPU-visible (e.g. write combined memory.)   

## Syntax  
  
```cpp
HRESULT DeserializeBVH(  
    _In_    const   D3D12_SERIALIZED_RAYTRACING_ACCELERATION_STRUCTURE_HEADER* pSerializedHeader,
    _Out_           D3D12_GPU_VIRTUAL_ADDRESS&                                 vaBvhStartAddress
)  
```  
  
### Parameters  
  
*pSerializedHeader* &nbsp;&nbsp;\_In\_  
Type: const D3D12_SERIALIZED_RAYTRACING_ACCELERATION_STRUCTURE_HEADER*  
  
A pointer to the start of the serialized BVH blob (256B-aligned).  
  
*vaBvhStartAddress* &nbsp;&nbsp;\_Out\_  
Type: D3D12_GPU_VIRTUAL_ADDRESS&  
  
The resultant address of the start of the BVH (located within the blob).  
  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Remarks  

The serialized buffer must be 256-byte aligned and be GPU-visible memory. Some simple validation will be employed such as to match GDK versions of the BVH. No memory copy is required, and the returned BVH start address will be at an unspecified offset within the buffer.  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg_xs.h  
  
**Library:** xg_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[XGBVHComputer](../gc\reference\graphics\xg_xs\interfaces\XGBVHComputer/xgbvhcomputer_xs.md)

  
  

