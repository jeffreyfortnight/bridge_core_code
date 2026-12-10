---
author: mstrgram
title: "SetComputeShaderLaunchParametersX (Xbox Series consoles)"
description: "Selective override of compute pipeline state object launch parameters."
kindex:
- ID3D12GraphicsCommandList6::SetComputeShaderLaunchParametersX
- SetComputeShaderLaunchParametersX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList6::SetComputeShaderLaunchParametersX (Xbox Series consoles)  

Selective override of compute pipeline state object launch parameters.

## Syntax  
  
```cpp
void SetComputeShaderLaunchParametersX(
         const D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETERS* pLaunchParameters  
)
```  
  
### Parameters  

*pLaunchParameters* &nbsp;&nbsp;\_In\_opt\_  
Type: [D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETERS*](../../../structs/d3d12xbox_compute_shader_launch_params.md)  
  
A pointer to the computer shader launch parameters to override in the pipeline state object.

### Return value  

Type: void
  
No return value.
  
## Remarks  

Used to selectively override LDS and thread group sizes and WGP/ CU mode parameters of the currently set compute pipeline state object's launch settings. The function allows you to change settings in a light-weight fashion suitable for use-cases where you can't statically build all needed permutations of the compute pipeline state objects.

This function can also be used for indirect dispatches using the `D3D12XBOX_INDIRECT_ARGUMENT_TYPE_COMPUTE_SHADER_LAUNCH_PARAMETERSX` argument type (see [D3D12_INDIRECT_ARGUMENT_TYPE](../../../enums/d3d12_indirect_argument_type_xs.md)) on the graphics command queue.

> **Important:**    
> You must call `SetPipelineState` (or use the corresponding `D3D12XBOX_INDIRECT_ARGUMENT_TYPE_PIPELINE_STATE` arg to set it indirectly) with a compute pipeline state object prior to using this function. Parameters stay overridden until you set a new compute pipeline state object or the driver performs an operation (such as a clear or resource decompression) that otherwise resets the currently set compute pipeline state object.

> **Important:**    
> When overriding the thread group size, your shader can't rely on `SV_DispatchThreadID` or `SV_GroupIndex` system values since they are calculated using the group size specified at shader compile time (HLSL `[numthreads(XSize, YSize, ZSize)]` attribute on the shader entry point). The only exception to this limitation is when the shader was originally compiled as a 1D thread group and you only mutate that same dimension which allows you to keep using `SV_GroupIndex`.

> **Important:**    
> If your shader was compiled with a thread group size lower or equal to the underlying wave size, the shader compiler can optimize away any calls you make to `GroupMemoryBarrier[WithGroupSync]`. If these conditions apply and you intend to mutate the group size beyond a single wave, you must make sure the shader gets compiled with a `numthreads` groups size above a single wave to prevent such optimization. We recommend setting `numthreads` in the shader to the maximum group size you intend to run it at.

## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  

[ID3D12GraphicsCommandList6](./id3d12graphicscommandlist6_prefetchpipelinestatex.md)

