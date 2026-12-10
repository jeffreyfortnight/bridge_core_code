---
author: sdgmiller
title: "CD3DX12XBOX_PIPELINE_STATE_STREAM (Xbox One family)"
description: "A helper structure for creating and working with graphics and compute pipeline states through a combined interface."
kindex: CD3DX12XBOX_PIPELINE_STATE_STREAM
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# CD3DX12XBOX_PIPELINE_STATE_STREAM (Xbox One family)  

A helper structure for creating and working with graphics pipeline states and compute pipeline states through a combined interface. For more information about graphics pipeline states and compute pipeline states, see [D3D12_GRAPHICS_PIPELINE_STATE_DESC](./d3d12_graphics_pipeline_state_desc.md) and [D3D12_COMPUTE_PIPELINE_STATE_DESC](https://learn.microsoft.com/windows/win32/api/d3d12/ns-d3d12-d3d12_compute_pipeline_state_desc).
  
## Syntax  
  
```cpp
typedef struct CD3DX12XBOX_PIPELINE_STATE_STREAM {  
    // ... begin Xbox-specific
    CD3DX12_PIPELINE_STATE_STREAM_PIXEL_SHADER_OPTIONS    PixelShaderOptionsX;
    CD3DX12_PIPELINE_STATE_STREAM_DEPTH_STENCIL_OPTIONS   DepthStencilOptionsX;
    CD3DX12_PIPELINE_STATE_STREAM_GRAPHICS_SHADER_LIMITS  GraphicsShaderLimitsX;
    CD3DX12_PIPELINE_STATE_STREAM_TESSELLATION_PARAMETERS TessellationParametersX;
    CD3DX12_PIPELINE_STATE_STREAM_COMPUTE_SHADER_LIMITS   ComputeShaderLimitsX;
    // ... end Xbox-specific

} CD3DX12XBOX_PIPELINE_STATE_STREAM  
```
  
### Members  
  
*PixelShaderOptionsX*  
Type: **CD3DX12_PIPELINE_STATE_STREAM_PIXEL_SHADER_OPTIONS**

Describes pixel shader options
  
*DepthStencilOptionsX*  
Type: **CD3DX12_PIPELINE_STATE_STREAM_PIXEL_SHADER_OPTIONS**

Describes depth stencil options
  
*GraphicsShaderLimitsX*  
Type: **CD3DX12_PIPELINE_STATE_STREAM_GRAPHICS_SHADER_LIMITS**

Describes graphics shader limits
  
*TessellationParametersX*  
Type: **CD3DX12_PIPELINE_STATE_STREAM_TESSELLATION_PARAMETER**

Describes tessellation parameters
  
*ComputeShaderLimitsX*  
Type: **CD3DX12_PIPELINE_STATE_STREAM_COMPUTE_SHADER_LIMITS**

Describes compute shader limits
  
## Remarks  
  
The Microsoft Game Development Kit (GDK) for Xbox One defines the **CD3DX12XBOX_PIPELINE_STATE_STREAM** interface  which is an expanded version of **CD3DX12_PIPELINE_STATE_STREAM**. It supports the Xbox-specific member variable documented here. For details about the common interface that supports both Xbox One and PC, see [CD3DX12_PIPELINE_STATE_STREAM](https://learn.microsoft.com/windows/win32/direct3d12/cd3dx12-pipeline-state-stream).

The following types are defined as templates:

* **CD3DX12_PIPELINE_STATE_STREAM_PIXEL_SHADER_OPTIONS**
* **CD3DX12_PIPELINE_STATE_STREAM_DEPTH_STENCIL_OPTIONS**
* **CD3DX12_PIPELINE_STATE_STREAM_GRAPHICS_SHADER_LIMITS**
* **CD3DX12_PIPELINE_STATE_STREAM_TESSELLATION_PARAMETER**
* **CD3DX12_PIPELINE_STATE_STREAM_COMPUTE_SHADER_LIMITS**

For information about how they are defined, see [CD3DX12_PIPELINE_STATE_STREAM_SUBOBJECT](../interfaces/cd3dx12_pipeline_state_stream_subobject/cd3dx12_pipeline_state_stream_subobject.md).

## Requirements  
  
**Header:** d3dx12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)


