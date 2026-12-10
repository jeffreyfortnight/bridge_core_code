---
author: mstrgram
title: "D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETER_FLAGS (Xbox Series consoles)"
description: "Control flags for override parameters for compute pipeline state object launch settings."
kindex: D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETER_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETER_FLAGS (Xbox Series consoles)  

Control flags for override parameters for compute pipeline state object launch settings.

## Syntax  
  
```cpp
typedef enum D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETER_FLAGS : UINT
{
    D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETER_FLAG_BULKY            = 0x000000001,
    D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETER_FLAG_BULKY_ENABLE     = 0x000000002,
    D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETER_FLAG_LDS_SIZE         = 0x000000004,
    D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETER_FLAG_NUM_THREADS      = 0x000000008,
    D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETER_FLAG_WGP_MODE         = 0x000000020,
    D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETER_FLAG_WGP_MODE_ENABLE  = 0x000000040,
} D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETER_FLAGS;
```  
  
## Constants  

| Constant | Description |
| --- | --- |
| `D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETER_FLAG_BULKY` | Override bulky mode for dispatch. In bulky mode, only a single thread group is allow to be active on a CU/ WGP unit at a time (irrespective of resources being available).  |  
| `D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETER_FLAG_BULKY_ENABLE` | Combine this flag with `D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETER_FLAG_BULKY` to enable bulky mode. Use `D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETER_FLAG_BULKY` without this flag to disable bulky mode.  |  
| `D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETER_FLAG_LDS_SIZE` | Override the LDS size allocated to each thread group in the dispatch.  |  
| `D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETER_FLAG_NUM_THREADS` | Override the thread group size specified at shader compile time.  |  
| `D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETER_FLAG_WGP_MODE` | Override the CU/ WGP mode for thread groups.  |  
| `D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETER_FLAG_WGP_MODE_ENABLE` | Combine this flag with `D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETER_FLAG_WGP_MODE` to enable WGP mode. Use `D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETER_FLAG_WGP_MODE` without this flag to enable CU mode. The differences between CU and WGP mode are described [here](d3d12xbox_compute_shader_launch_params.md#wgp_vs_cu_mode). |  
  
## Remarks  

These flags are used by the [D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETERS](../structs/d3d12xbox_compute_shader_launch_params.md) structure.

To enable WGP mode, use flags: `D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETER_FLAG_WGP_MODE` \| `D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETER_FLAG_WGP_MODE_ENABLE`

To disable WGP mode (meaning: use CU mode), use flag: `D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETER_FLAG_WGP_MODE`

The same pattern is used to enable or disable BULKY mode.

## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

