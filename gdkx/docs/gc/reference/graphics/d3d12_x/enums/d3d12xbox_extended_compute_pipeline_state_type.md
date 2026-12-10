---
author: sdgmiller
title: "D3D12XBOX_EXTENDED_COMPUTE_PIPELINE_STATE_TYPE (Xbox One family)"
description: "Specifies the type of a structure stored in an extended compute state object."
kindex: D3D12XBOX_EXTENDED_COMPUTE_PIPELINE_STATE_TYPE
ms.author: mattbron
ms.topic: reference
edited: 07/25/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_EXTENDED_COMPUTE_PIPELINE_STATE_TYPE (Xbox One family)  

Specifies the type of a structure stored in an extended compute state object.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_EXTENDED_COMPUTE_PIPELINE_STATE_TYPE
{  
    D3D12XBOX_EXTENDED_COMPUTE_PIPELINE_STATE_SHADER_LIMITS = 0  
} D3D12XBOX_EXTENDED_COMPUTE_PIPELINE_STATE_TYPE  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_EXTENDED_COMPUTE_PIPELINE_STATE_SHADER_LIMITS | The structure is a [D3D12XBOX_COMPUTE_SHADER_LIMITS_DESC](../structs/d3d12xbox_compute_shader_limits_desc.md). |  
  
## Remarks  
  
`D3D12XBOX_EXTENDED_COMPUTE_PIPELINE_STATE_TYPE` specifies the type of a structure stored in an extended compute state object.  
The [D3D12XBOX_EXTENDED_COMPUTE_PIPELINE_STATE_DESC](../structs/d3d12xbox_extended_compute_pipeline_state_desc.md) structure uses this enumeration.  
For more information about creating compute-pipeline state objects, see [CreateComputePipelineStateX](../interfaces/id3d12device/methods/id3d12device_createcomputepipelinestatex.md).  
  
## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also  
  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  

