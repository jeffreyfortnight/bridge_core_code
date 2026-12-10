---
author: sdgmiller
title: "D3D12XBOX_COMPUTE_SHADER_LIMITS_DESC (Xbox Series consoles)"
description: "Set registers in the compute pipeline state to program various compute shader runtime parameters.  "
kindex: D3D12XBOX_COMPUTE_SHADER_LIMITS_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_COMPUTE_SHADER_LIMITS_DESC (Xbox Series consoles)  

Set registers in the compute pipeline state to program various compute shader runtime parameters. If moving from Durango please note that distinction between the number of Shader Arrays on Xbox Series X&#124;S hardware (always one SA per SE on Durango and always 2 SAs per SE on Xbox Series X&#124;S).

## Syntax  
  
```cpp
typedef struct D3D12XBOX_COMPUTE_SHADER_LIMITS_DESC {  
    D3D12XBOX_SHADER_UNIT_DISABLE_FLAGS DisableFlagsPerSa;  
    UINT MaxWavesPerSa;  
    UINT MaxThreadgroupsPerCu;  
    UINT MaxWavesForCuLocking;  
    UINT NumThreadgroupsWalkedPerCu;  
    D3D12XBOX_SHADER_CS_SIMD_WALK_ALGORITHM SimdWalkAlgorithm;  
} D3D12XBOX_COMPUTE_SHADER_LIMITS_DESC  
```
  
### Members  
  
*DisableFlagsPerSa*  
Type: [D3D12XBOX_SHADER_UNIT_DISABLE_FLAGS](../enums/d3d12xbox_shader_unit_disable_flags_xs.md)  
  
Disallow the shader waves to launch on the compute units designated by the given mask. Programs COMPUTE_STATIC_THREAD_MGMT_SE[0|1].SA[0|1]_CU_EN.
  
*MaxWavesPerSa*  
Type: UINT  
  
Sets or disables the limit of the number of waves. Set per shader array. Programs COMPUTE_RESOURCE_LIMITS.WAVES_PER_SH.
  
*MaxThreadgroupsPerCu*  
Type: UINT  
  
Sets or disables the limit of the number of threadgroups per compute unit. Programs COMPUTE_RESOURCE_LIMITS.TG_PER_CU.
  
*MaxWavesForCuLocking*  
Type: UINT  
  
Sets or disables the limit for locking of the CU. Programs COMPUTE_RESOURCE_LIMITS.LOCK_THRESHOLD.
  
*NumThreadgroupsWalkedPerCu*  
Type: UINT  
  
Programs COMPUTE_RESOURCE_LIMITS.CU_GROUP_COUNT.
  
*SimdWalkAlgorithm*  
Type: [D3D12XBOX_SHADER_CS_SIMD_WALK_ALGORITHM](../../d3d12_x/enums/d3d12xbox_shader_cs_simd_walk_algorithm.md)  
  
Programs COMPUTE_RESOURCE_LIMITS.FORCE_SIMD_DIST and COMPUTE_RESOURCE_LIMITS.SIMD_DEST_CNTL.
  
## Remarks  
  

  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

