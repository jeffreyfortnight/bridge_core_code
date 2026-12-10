---
author: jstanard
title: "XGBVHComputer::DecompressBVH_BatchedGPU (Xbox Series consoles)"
description: "Decompress one or more BVHs using the GPU"
kindex: XGBVHComputer::DecompressBVH_BatchedGPU
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGBVHComputer::DecompressBVH_BatchedGPU (Xbox Series consoles)  

Decompress one or more BVHs using the GPU.

<div class="alert"><b>NOTE: This API is deprecated and will be removed in the June 2024 GDK</b></div>

Please use [RehydrateRaytracingAccelerationStructureX](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12GraphicsCommandList8\methods/id3d12graphicscommandlist8_rehydrateraytracingaccelerationstructurebatchedx.md) instead.

## Syntax  
  
```cpp
HRESULT DecompressBVH_BatchedGPU(  
    _In_ ID3D12GraphicsCommandList* pCommandList,
    _In_reads_(NumDescs) const D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC Descs[],
    _In_ UINT32                     NumDescs
)  
```  
  
### Parameters  
  
*pCommandList* &nbsp;&nbsp;\_In\_  
Type: ID3D12GraphicsCommandList*  
  
A D3D12 command list on which to issue compute work  

*Descs* &nbsp;&nbsp;\_In\_  
Type: const D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC[]  
  
An array of BVH descriptions to be decompressed  

*NumDescs* &nbsp;&nbsp;\_In\_  
Type: UINT32  
  
The number of BVHs to be decompressed  

### Return value  
  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Remarks  

This API requires a D3D device. Use [XGCreateBVHComputer2](../../../functions/xgcreatebvhcomputer2_xs.md).  
  
The GPU-decompressible format differs from the CPU-decompressible format. To ensure compatibility with this API, use D3D12XBOX_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE_SERIALIZE_AND_COMPRESS_FOR_GPU instead of D3D12XBOX_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE_SERIALIZE_AND_COMPRESS with CopyRaytracingAccelerationStructure().  

Each BVH requires scratch memory to decompress. The related method, GetRequiredGpuScratchSizeInBytes(), should be used to query how much GPU memory to allocate for each BVH. Assign the scratch pointer with Desc.ScratchAccelerationStructureData.  
  
This API is unavailable in the offline driver.  

<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg_xs.h  
  
**Library:** xg_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[XGBVHComputer](../gc\reference\graphics\xg_xs\interfaces\XGBVHComputer/xgbvhcomputer_xs.md)  
[XGCreateBVHComputer2](../../../functions/xgcreatebvhcomputer2_xs.md)  
[DecompressBVH](./xgbvhcomputer_decompressbvh_xs.md)  
[GetRequiredGpuScratchSizeInBytes](./xgbvhcomputer_getrequiredgpuscratchsizeinbytes_xs.md)  


