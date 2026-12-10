---
author: sdgmiller
title: "D3D12XBOX_COMPUTE_SHADER_LIMITS_DESC (Xbox One family)"
description: "Describes limits for a compute shader."
kindex: D3D12XBOX_COMPUTE_SHADER_LIMITS_DESC
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_COMPUTE_SHADER_LIMITS_DESC (Xbox One family)  

Describes the limits for a compute shader.  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_COMPUTE_SHADER_LIMITS_DESC {  
    D3D12XBOX_SHADER_UNIT_DISABLE_FLAGS DisableFlags;  
    UINT MaxWaves;  
    UINT MaxThreadgroupsPerCu;  
    UINT MaxWavesForCuLocking;  
    UINT NumThreadgroupsWalkedPerCu;  
    D3D12XBOX_SHADER_CS_SIMD_WALK_ALGORITHM SimdWalkAlgorithm;  
} D3D12XBOX_COMPUTE_SHADER_LIMITS_DESC  
```
  
### Members  
  
*DisableFlags*  
Type: [D3D12XBOX_SHADER_UNIT_DISABLE_FLAGS](../enums/d3d12xbox_shader_unit_disable_flags.md)  
  
Specifies the compute units to disable.  
  
*MaxWaves*  
Type: UINT  
  
Specifies the maximum number of waves.  
  
*MaxThreadgroupsPerCu*  
Type: UINT  
  
Specifies the maximum number of thread groups per compute unit.  
  
*MaxWavesForCuLocking*  
Type: UINT  
  
Specifies the maximum number of waves for compute unit locking.  
  
*NumThreadgroupsWalkedPerCu*  
Type: UINT  
  
Specifies the number of thread groups walked per compute unit.  
  
*SimdWalkAlgorithm*  
Type: [D3D12XBOX_SHADER_CS_SIMD_WALK_ALGORITHM](../enums/d3d12xbox_shader_cs_simd_walk_algorithm.md)  
  
Specifies the algorithm that the Single Instruction Multiple Data (SIMD) processes are to use for each compute unit.  
  
## Remarks  
  
Use the inline helper function [D3D12XboxInitializeDefaultComputeShaderLimits](../functions/d3d12xboxinitializedefaultcomputeshaderlimits.md) to initialize a **D3D12XBOX_COMPUTE_SHADER_LIMITS_DESC** structure with defaults.  

The members of the structure are intialized as follows:

* *MaxWaves* is set to  **D3D12XBOX_SHADER_MAX_WAVES_DEFAULT**.
* *MaxThreadgroupsPerCu* is set to **D3D12XBOX_SHADER_MAX_THREADGROUPS_PER_CU_DEFAULT**.
* *MaxWavesForCuLocking* is set to **D3D12XBOX_SHADER_MAX_WAVES_FOR_CU_LOCKING_DEFAULT**.
* *NumThreadgroupsWalkedPerCu* is set to **D3D12XBOX_SHADER_NUM_THREADGROUPS_WALKED_PER_CU_DEFAULT**.
* *SimdWalkAlgorithm* is set to [D3D12XBOX_SHADER_CS_SIMD_WALK_ALGORITHM_DEFAULT](../enums/d3d12xbox_shader_cs_simd_walk_algorithm.md).

[SetComputeShaderLimitsX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_setcomputeshaderlimitsx.md), [XboxSetComputeShaderLimits](../interfaces/cd3dx12xbox_pipeline_state_stream_parse_helper/methods/cd3dx12xbox_pipeline_state_stream_parse_helper_xboxsetcomputeshaderlimits.md), and [ID3DX12PipelineParserCallbacks::XboxSetComputeShaderLimits](../interfaces/id3dx12pipelineparsercallbacks/methods/id3dx12pipelineparsercallbacks_xboxsetcomputeshaderlimits.md) use this structure.

## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)

