---
author: sdgmiller
title: "D3D12XboxInitializeDefaultComputeShaderLimits (Xbox One family)"
description: "Initializes a D3D12XBOX_COMPUTE_SHADER_LIMITS_DESC structure with default limits."
kindex: D3D12XboxInitializeDefaultComputeShaderLimits
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XboxInitializeDefaultComputeShaderLimits (Xbox One family)  

Initializes a **D3D12XBOX_COMPUTE_SHADER_LIMITS_DESC** structure with default limits.  

## Syntax  
  
```cpp
void D3D12XboxInitializeDefaultComputeShaderLimits(  
         bool ApplyLowCuLimits,  
         D3D12XBOX_COMPUTE_SHADER_LIMITS_DESC* pDesc  
)  
```  
  
### Parameters  
  
*ApplyLowCuLimits* &nbsp;&nbsp;  
Type: bool  

When set to **true**, disables compute units 1 through 4.

*pDesc* &nbsp;&nbsp;  
Type: [D3D12XBOX_COMPUTE_SHADER_LIMITS_DESC](../structs/d3d12xbox_compute_shader_limits_desc.md)*
  
The address of the structure to initialize.

### Return value

Type: void
  
## Remarks  
  
The members of the structure are intialized as follows:

* *MaxWaves* is set to  **D3D12XBOX_SHADER_MAX_WAVES_DEFAULT**.
* *MaxThreadgroupsPerCu* is set to **D3D12XBOX_SHADER_MAX_THREADGROUPS_PER_CU_DEFAULT**.
* *MaxWavesForCuLocking* is set to **D3D12XBOX_SHADER_MAX_WAVES_FOR_CU_LOCKING_DEFAULT**.
* *NumThreadgroupsWalkedPerCu* is set to **D3D12XBOX_SHADER_NUM_THREADGROUPS_WALKED_PER_CU_DEFAULT**.
* *SimdWalkAlgorithm* is set to [D3D12XBOX_SHADER_CS_SIMD_WALK_ALGORITHM_DEFAULT](../enums/d3d12xbox_shader_cs_simd_walk_algorithm.md).
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** Use d3d12_x.h (inline function)
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
[D3D12XboxInitializeDefaultComputeShaderLimits](./d3d12xboxinitializedefaultcomputeshaderlimits.md)  
[SetComputeShaderLimitsX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_setcomputeshaderlimitsx.md)  
[XboxSetComputeShaderLimits](../interfaces/cd3dx12xbox_pipeline_state_stream_parse_helper/methods/cd3dx12xbox_pipeline_state_stream_parse_helper_xboxsetcomputeshaderlimits.md)
[XboxSetComputeShaderLimits](../interfaces/id3dx12pipelineparsercallbacks/methods/id3dx12pipelineparsercallbacks_xboxsetcomputeshaderlimits.md)


