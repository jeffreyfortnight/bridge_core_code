---
author: sdgmiller
title: "D3D12XBOX_GRAPHICS_SHADER_LIMITS_DESC (Xbox One family)"
description: "Defines a graphics shader's limits."
kindex: D3D12XBOX_GRAPHICS_SHADER_LIMITS_DESC
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_GRAPHICS_SHADER_LIMITS_DESC (Xbox One family)  

Defines a graphics shader's limits.  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_GRAPHICS_SHADER_LIMITS_DESC {  
    UINT MaxWavesWithLateAllocParameterCache;  
    D3D12XBOX_SHADER_UNIT_DISABLE_FLAGS VSDisableFlags;  
    D3D12XBOX_SHADER_UNIT_DISABLE_FLAGS DSDisableFlags;  
    D3D12XBOX_SHADER_UNIT_DISABLE_FLAGS GSDisableFlags;  
    D3D12XBOX_SHADER_UNIT_DISABLE_FLAGS PSDisableFlags;  
    UINT VSMaxWaves;  
    UINT HSMaxWaves;  
    UINT DSMaxWaves;  
    UINT GSMaxWaves;  
    UINT PSMaxWaves;  
    UINT VSMaxWavesForCuLocking;  
    UINT HSMaxWavesForCuLocking;  
    UINT DSMaxWavesForCuLocking;  
    UINT GSMaxWavesForCuLocking;  
    UINT PSMaxWavesForCuLocking;  
} D3D12XBOX_GRAPHICS_SHADER_LIMITS_DESC  
```
  
### Members  
  
*MaxWavesWithLateAllocParameterCache*  
Type: UINT 
  
Specifies the mSpaximum number of last-stage waves allowed to run without allocating space in the late-allocation parameter cache. Higher numbers allow more waves to run but might cause contention in the Single Instruction Multiple Data units (SIMDs), because the shaders will stall on the first *exp* instruction until there's space, potentially hoarding wave slots, GPRs, and other shared resources.

"Last-stage" is the stage that occurs before the pixel shader: VS, DS, or GS. For GS, this only affects the pass-through part of the shader.  

To find optimal settings for different parts of a scene, consider using Dr. PIX experiments.  

Setting **MaxWavesWithLateAllocParameterCache** higher than 22 might lead to GPU deadlocks. If these deadlocks are caused by a GPU pipeline transition, they might be rare and difficult to reproduce. To prevent such deadlocks with high settings of the **MaxWavesWithLateAllocParameterCache** member, ensure that the **VSDisableCUMask** member has a nonzero value, so at least one compute unit (CU) is not running vertex shaders, thus preventing deadlocks. Typically, relative to the performance gains from setting **MaxWavesWithLateAllocParameterCache**, the performance impact due to the masking operation is negligible.
  
*VSDisableFlags*  
Type: [D3D12XBOX_SHADER_UNIT_DISABLE_FLAGS](../enums/d3d12xbox_shader_unit_disable_flags.md)  
  
Bit-field that specifies the compute units to be disabled for the vertex shader.  
  
*DSDisableFlags*  
Type: [D3D12XBOX_SHADER_UNIT_DISABLE_FLAGS](../enums/d3d12xbox_shader_unit_disable_flags.md)  
  
Bit-field that specifies the compute units to be disabled for the domain shader.  
  
*GSDisableFlags*  
Type: [D3D12XBOX_SHADER_UNIT_DISABLE_FLAGS](../enums/d3d12xbox_shader_unit_disable_flags.md)  
  
Bit-field that specifies the compute units to be disabled for the geometry shader.  
  
*PSDisableFlags*  
Type: [D3D12XBOX_SHADER_UNIT_DISABLE_FLAGS](../enums/d3d12xbox_shader_unit_disable_flags.md)  
  
Bit-field that specifies the compute units to be disabled for the pixel shader.  
  
*VSMaxWaves*  
Type: UINT  
  
Specifies the maximum number of VS waves that are allowed to run simultaneously on the GPU.  
  
*HSMaxWaves*  
Type: UINT  
  
Specifies the maximum number of HS waves that are allowed to run simultaneously on the GPU.  
  
*DSMaxWaves*  
Type: UINT  
  
Specifies the maximum number of DS waves that are allowed to run simultaneously on the GPU.  
  
*GSMaxWaves*  
Type: UINT  
  
Specifies the maximum number of GS waves that are allowed to run simultaneously on the GPU.
  
*PSMaxWaves*  
Type: UINT  
  
Specifies the maximum number of PS waves that are allowed to run simultaneously on the GPU.
  
*VSMaxWavesForCuLocking*  
Type: UINT  
  
Specifies the maximum number of VS waves that allow CU locking to occur.
  
*HSMaxWavesForCuLocking*  
Type: UINT  
  
Specifies the maximum number of HS waves that allow CU locking to occur.
  
*DSMaxWavesForCuLocking*  
Type: UINT  
  
Specifies the maximum number of DS waves that allow CU locking to occur.
  
*GSMaxWavesForCuLocking*  
Type: UINT  
  
Specifies the maximum number of GS waves that allow CU locking to occur.  
  
*PSMaxWavesForCuLocking*  
Type: UINT  
  
Specifies the maximum number of PS waves that allow CU locking to occur.
  
## Remarks  
  
With the **MaxWavesForCuLocking** parameters, if the number of waves running is less than this maximum number, and if a new wave is ready but can't be scheduled anywhere, then the GPU will "lock" a compute unit (CU) such that no new waves from other stages (or pipes) can use it until the new wave for this stage is finally launched. This helps control "starvation".

Use the inline helper function [D3D12XboxInitializeDefaultGraphicsShaderLimits](../functions/d3d12xboxinitializedefaultgraphicsshaderlimits.md) to initialize a **D3D12XBOX_GRAPHICS_SHADER_LIMITS_DESC** structure with defaults.

The following methods and structures use this structure:

* [D3D12XboxInitializeDefaultGraphicsShaderLimits](../functions/d3d12xboxinitializedefaultgraphicsshaderlimits.md)
* [SetGraphicsShaderLimitsX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_setgraphicsshaderlimitsx.md)
* [XboxSetGraphicsShaderLimits](../interfaces/cd3dx12xbox_pipeline_state_stream_parse_helper/methods/cd3dx12xbox_pipeline_state_stream_parse_helper_xboxsetgraphicsshaderlimits.md)
* [XboxSetGraphicsShaderLimits](../interfaces/cd3dx12xbox_pipeline_state_stream_parse_helper/methods/cd3dx12xbox_pipeline_state_stream_parse_helper_xboxsetgraphicsshaderlimits.md)
* [D3D12XBOX_DERIVED_GRAPHICS_STATE_DESC](./d3d12xbox_derived_graphics_state_desc.md)
* [D3D12XBOX_EXTENDED_GRAPHICS_PIPELINE_STATE_DESC](./d3d12xbox_extended_graphics_pipeline_state_desc.md)
* [D3D12XBOX_EXTENDED_GRAPHICS_PIPELINE_STATE_DESC](../enums/d3d12xbox_extended_graphics_pipeline_state_type.md)
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)


