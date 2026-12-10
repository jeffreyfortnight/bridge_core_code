---
author: sdgmiller
title: "D3D12XBOX_DERIVED_COMPUTE_STATE_TYPE (Xbox One family)"
description: "Specifies the type of a structure stored in a derived compute state object."
kindex: D3D12XBOX_DERIVED_COMPUTE_STATE_TYPE
ms.author: mattbron
ms.topic: reference
edited: 07/25/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_DERIVED_COMPUTE_STATE_TYPE (Xbox One family)  
  
Specifies the type of a structure stored in a derived compute state object.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_DERIVED_COMPUTE_STATE_TYPE    
{  
    D3D12XBOX_DERIVED_COMPUTE_STATE_TYPE_SHADER_LIMITS = 0  
} D3D12XBOX_DERIVED_COMPUTE_STATE_TYPE  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_DERIVED_COMPUTE_STATE_TYPE_SHADER_LIMITS | The structure is a [D3D12XBOX_COMPUTE_SHADER_LIMITS_DESC](../structs/d3d12xbox_compute_shader_limits_desc.md). |  
  
## Remarks  
  
`D3D12XBOX_DERIVED_COMPUTE_STATE_TYPE` specifies the type of a structure stored in a derived compute state object. 
This enum is used by the `D3D12XBOX_DERIVED_COMPUTE_STATE_DESC` structure. 
For more information about `D3D12XBOX_DERIVED_COMPUTE_STATE_DESC`, see [D3D12XBOX_DERIVED_COMPUTE_STATE_DESC](../structs/d3d12xbox_derived_compute_state_desc.md). 
  
## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also  
  
[D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE](./d3d12xbox_derived_graphics_state_type.md)
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
  


