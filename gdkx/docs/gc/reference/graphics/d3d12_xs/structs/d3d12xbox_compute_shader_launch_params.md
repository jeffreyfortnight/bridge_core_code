---
author: mstrgram
title: "D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETERS (Xbox Series consoles)"
description: "Override parameters for compute pipeline state object launch settings."
kindex: D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETERS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETERS (Xbox Series consoles)  

Overridable settings for compute pipeline state object launch settings.

## Syntax  
  
```cpp
typedef struct D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETERS
{
    union
    {
        struct
        {
            UINT Flags          :  7;
            UINT LDSSize        :  9;
            UINT NumThreadZ     : 16;
        };
        UINT Dword0;
    };
    union
    {
        struct
        {
             UINT NumThreadX    : 16;
             UINT NumThreadY    : 16;
        };
        UINT Dword1;
    };
} D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETERS;
```
  
### Members  
  
*Flags*  
Type: [D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETER_FLAGS](../enums/d3d12xbox_compute_shader_launch_param_flags.md)  
  
Control flags determine what part of the launch settings get overridden.
  
*LDSSize*  
Type: UINT  
  
Overridden LDS size. This value controls the amount of LDS memory allocated for each thread group. The valid range is 0 - 128 (unit is 128 DWORDs). Thread groups can allocate a maximum of 64 KB irrespective of CU/ WPG mode.
  
*NumThreadZ*  
Type: UINT
  
Number of threads in group Z dimension. Maximum 2048 (see remarks below).
  
*NumThreadX*  
Type: UINT
  
Number of threads in group X dimension. Maximum 2048 (see remarks below).
  
*NumThreadY*  
Type: UINT  
  
Number of threads in group Y dimension. Maximum 2048 (see remarks below).

## Remarks  

This structure is used in the [SetComputeShaderLaunchParametersX](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_setcomputeshaderlaunchparametersx.md) command list API and as indirect arg value when using the API through the `D3D12XBOX_INDIRECT_ARGUMENT_TYPE_COMPUTE_SHADER_LAUNCH_PARAMETERSX` argument type (see [D3D12_INDIRECT_ARGUMENT_TYPE](../enums/d3d12_indirect_argument_type_xs.md)) in indirect execution.

### WGP vs CU mode
<a id="wgp_vs_cu_mode"></a>

Group shared (LDS) memory can operate in two different modes on Xbox Series consoles. Each WGP has 128 KB of LDS memory which can either be split in two (CU mode) or treated as a single shared memory (WGP mode).

When in CU mode, each of the compute units (each containing 2 SIMDs) in a WGP will be assigned waves belonging to different thread groups. Each CU has access to 64 KB of LDS memory through a dedicated bus allowing for a total of 2 * 128 = 256 bytes/ clock of data transfer. Waves within each CU share a 256 KB physical pool for VGPRs.

In WPG mode all 4 SIMDs within a WGP are assigned waves from the same thread group. All 128 KB of LDS memory can be accessed as a single pool, but it happens through only one of the physical busses present which means the data transfer rate is limited to 128 bytes/ clock. Waves share a 512 KB physical pool for VGPRs.

### Thread group sizes

On Xbox Series consoles, the maximum thread group size is 32 waves regardless of wave width. That means a compute shader compiled as wave-64 (the default) supports thread group sizes up to 2048 (`NumThreadX` * `NumThreadY` * `NumThreadZ`) threads, while the same shader compiled as wave-32 only supports groups up to 1024 threads. You can enable wave-32 compilation by setting the `__XBOX_ENABLE_WAVE32` define to 1.

## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

