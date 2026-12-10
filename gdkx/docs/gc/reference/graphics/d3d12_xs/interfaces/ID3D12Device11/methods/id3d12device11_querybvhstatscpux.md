---
author: nicom1
title: "QueryBVHStatsCPUX (Xbox Series consoles)"
description: "Use the CPU to query statistics for a BVH that's already complete and visible from the CPU."
kindex:
- ID3D12Device11::QueryBVHStatsCPUX
- QueryBVHStatsCPUX
ms.author: nicomay
ms.topic: reference
edited: 00/00/0000
ms.date: 04/29/2024
permissioned-type: secret
---

# QueryBVHStatsCPUX (Xbox Series consoles)  

Use the CPU to query statistics for a BLAS that is complete and visible from the CPU.

## Syntax  
  
```cpp
HRESULT QueryBVHStatsCPUX(
    _In_ const void* pBlasHeaderAddressCPU,
    _Out_ D3D12XBOX_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_OFFLINE_STATISTICS_DESC* pResultStatisticsDesc
)
```  
  
### Parameters  
  
*pBlasHeaderAddressCPU* &nbsp;&nbsp;\_In\_  
Type: const void*  
  
Pointer to the start of a BLAS in CPU-visible memory.  

*pResultStatisticsDesc* &nbsp;&nbsp;\_Out\_  
Type: [D3D12XBOX_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_OFFLINE_STATISTICS_DESC*](../gc\reference\graphics\d3d12\structs/d3d12xbox_raytracing_acceleration_structure_postbuild_info_offline_statistics_desc_public.md)  

Pointer to struct for returning statistics results.
  
### Return value

Type: HRESULT

S_OK returned for successful statistics query. E_INVALIDARG returned for dehydrated or otherwise incomplete BVH in memory.

## Remarks

See [D3D12XBOX_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_OFFLINE_STATISTICS_DESC](../gc\reference\graphics\d3d12\structs/d3d12xbox_raytracing_acceleration_structure_postbuild_info_offline_statistics_desc_public.md) for explanations of the statistics returned by this function.
  
## Requirements  
  
**Header:** d3d12_xs.h
  
**Library:** d3d12_xs.lib
  
**Supported platforms:** Xbox Series consoles
  
## See also

[D3D12XBOX_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_OFFLINE_STATISTICS_DESC](../gc\reference\graphics\d3d12\structs/d3d12xbox_raytracing_acceleration_structure_postbuild_info_offline_statistics_desc_public.md)  
[ID3D12Device11](./id3d12device11_rehydrateraytracingaccelerationstructurex.md)



