---
author: sdgmiller
title: "D3D12XBOX_SHADER_CS_SIMD_WALK_ALGORITHM (Xbox One family)"
description: "Specifies the algorithm the SIMD (Single Instruction Multiple Data) processes are to use for each Compute Unit (CU)."
kindex: D3D12XBOX_SHADER_CS_SIMD_WALK_ALGORITHM
ms.author: mattbron
ms.topic: reference
edited: 07/12/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_SHADER_CS_SIMD_WALK_ALGORITHM (Xbox One family)  

Specifies the algorithm that the Single Instruction Multiple Data (SIMD) processes use for each Compute Unit (CU).  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_SHADER_CS_SIMD_WALK_ALGORITHM  : UINT  
{  
    D3D12XBOX_SHADER_CS_SIMD_WALK_ALGORITHM_DEFAULT = 0,  
    D3D12XBOX_SHADER_CS_SIMD_WALK_ALGORITHM_GLOBAL_BALANCED = 1,  
    D3D12XBOX_SHADER_CS_SIMD_WALK_ALGORITHM_GLOBAL_STRICT = 2,  
    D3D12XBOX_SHADER_CS_SIMD_WALK_ALGORITHM_PER_CU = 3,  
} D3D12XBOX_SHADER_CS_SIMD_WALK_ALGORITHM  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_SHADER_CS_SIMD_WALK_ALGORITHM_DEFAULT | Sets the default algorithm. |  
| D3D12XBOX_SHADER_CS_SIMD_WALK_ALGORITHM_GLOBAL_BALANCED | Walk the SIMDs across CUs, but maintain a balanced distribution per CU. |  
| D3D12XBOX_SHADER_CS_SIMD_WALK_ALGORITHM_GLOBAL_STRICT | Walk the SIMDs across CUs disregarding wave distribution within each CU. |  
| D3D12XBOX_SHADER_CS_SIMD_WALK_ALGORITHM_PER_CU | Walk SIMDs independently for each CU. |  
  
## Remarks  
  
The [D3D12XBOX_COMPUTE_SHADER_LIMITS_DESC](../structs/d3d12xbox_compute_shader_limits_desc.md) structure and the [D3D12XboxInitializeDefaultComputeShaderLimits](../functions/d3d12xboxinitializedefaultcomputeshaderlimits.md) inline function use this enumeration.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  

