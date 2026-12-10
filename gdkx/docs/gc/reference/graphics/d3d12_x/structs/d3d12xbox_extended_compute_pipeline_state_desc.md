---
author: sdgmiller
title: "D3D12XBOX_EXTENDED_COMPUTE_PIPELINE_STATE_DESC (Xbox One family)"
description: "Specifies the type of a structure stored in an extended compute-pipeline state object."
kindex: D3D12XBOX_EXTENDED_COMPUTE_PIPELINE_STATE_DESC
ms.author: mattbron
ms.topic: reference
edited: 07/06/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_EXTENDED_COMPUTE_PIPELINE_STATE_DESC (Xbox One family)  

Specifies the type of a structure stored in an extended compute-pipeline state object.  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_EXTENDED_COMPUTE_PIPELINE_STATE_DESC {  
    D3D12XBOX_EXTENDED_COMPUTE_PIPELINE_STATE_TYPE Type;  
    union  
    {  
        D3D12XBOX_COMPUTE_SHADER_LIMITS_DESC ShaderLimitsDesc;  
    };  
} D3D12XBOX_EXTENDED_COMPUTE_PIPELINE_STATE_DESC  
```
  
### Members  
  
*Type*  
Type: [D3D12XBOX_EXTENDED_COMPUTE_PIPELINE_STATE_TYPE](../enums/d3d12xbox_extended_compute_pipeline_state_type.md)  
  
Specifies the type of a structure stored in *ShaderLimitsDesc*.
  
*ShaderLimitsDesc*  
Type: [D3D12XBOX_COMPUTE_SHADER_LIMITS_DESC](./cd3d12xbox_compute_shader_limits_desc.md)  
  
A **D3D12XBOX_COMPUTE_SHADER_LIMITS_DESC** structure; currently, the only option.  

## Remarks

[CreateComputePipelineStateX](../interfaces/id3d12device/methods/id3d12device_createcomputepipelinestatex.md) uses this structure.
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  


