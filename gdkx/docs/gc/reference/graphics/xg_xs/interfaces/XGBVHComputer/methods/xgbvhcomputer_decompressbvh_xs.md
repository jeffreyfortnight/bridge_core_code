---
author: jstanard
title: "XGBVHComputer::DecompressBVH (Xbox Series consoles)"
description: "Deserializes a raytracing acceleration structure \"in place\". This avoids a redundant memory copy after loading from disk."
kindex: XGBVHComputer::DecompressBVH
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGBVHComputer::DecompressBVH (Xbox Series consoles)  

Decompresses a serialized and compressed BVH using the CPU to the destination BVH address.

<div class="alert"><b>NOTE: This API is deprecated and will be removed in the June 2024 GDK</b></div>

Please use [RehydrateRaytracingAccelerationStructureX](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12Device11\methods/id3d12device11_rehydrateraytracingaccelerationstructurex.md) instead.

## Syntax  
  
```cpp
HRESULT DecompressBVH(  
    _In_ const D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC& Desc
)  
```  
  
### Parameters  
  
*Desc* &nbsp;&nbsp;\_In\_  
Type: const D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC&  
  
A full build description of the acceleration structure including all geometry inputs needed to rehydrate the BLAS.  
  
### Return value  
  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Remarks  

The CPU-decompressible format differs from the GPU-decompressible format. To compress for CPU decompression, use D3D12XBOX_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE_SERIALIZE_AND_COMPRESS with CopyRaytracingAccelerationStructure().  
  
Desc.SourceAccelerationStructureData must point to the start of the BVH which immediately follows the serialized header. Desc.DestAccelerationStructureData should be allocated in GPU-visible, write combined memory. Desc.ScratchAccelerationStructureData is ignored.  

<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg_xs.h  
  
**Library:** xg_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[XGBVHComputer](../gc\reference\graphics\xg_xs\interfaces\XGBVHComputer/xgbvhcomputer_xs.md)  
[XGCreateBVHComputer](../../../functions/xgcreatebvhcomputer_xs.md)  

