---
author: sdgmiller
title: "D3D12XBOX_SHADER_UNIT_DISABLE_FLAGS (Xbox One family)"
description: "Disables compute units (CUs) from specific shaders."
kindex: D3D12XBOX_SHADER_UNIT_DISABLE_FLAGS
ms.author: mattbron
ms.topic: reference
edited: 07/31/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_SHADER_UNIT_DISABLE_FLAGS (Xbox One family)  

Specifies the compute units (CUs) to disable on a shader.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_SHADER_UNIT_DISABLE_FLAGS  : UINT  
{  
    D3D12XBOX_SHADER_UNIT_DISABLE_FLAG_NONE = 0,  
    D3D12XBOX_SHADER_UNIT_DISABLE_FLAG_CU_0 = D3D12XBOX_SHADER_DISABLE_CU ( 0 ),  
    D3D12XBOX_SHADER_UNIT_DISABLE_FLAG_CU_1 = D3D12XBOX_SHADER_DISABLE_CU ( 1 ),  
    D3D12XBOX_SHADER_UNIT_DISABLE_FLAG_CU_2 = D3D12XBOX_SHADER_DISABLE_CU ( 2 ),  
    D3D12XBOX_SHADER_UNIT_DISABLE_FLAG_CU_3 = D3D12XBOX_SHADER_DISABLE_CU ( 3 ),  
    D3D12XBOX_SHADER_UNIT_DISABLE_FLAG_CU_4 = D3D12XBOX_SHADER_DISABLE_CU ( 4 ),  
    D3D12XBOX_SHADER_UNIT_DISABLE_FLAG_CU_5 = D3D12XBOX_SHADER_DISABLE_CU ( 5 ),  
    D3D12XBOX_SHADER_UNIT_DISABLE_FLAG_CU_6 = D3D12XBOX_SHADER_DISABLE_CU ( 6 ),  
    D3D12XBOX_SHADER_UNIT_DISABLE_FLAG_CU_7 = D3D12XBOX_SHADER_DISABLE_CU ( 7 ),  
    D3D12XBOX_SHADER_UNIT_DISABLE_FLAG_CU_8 = D3D12XBOX_SHADER_DISABLE_CU ( 8 ),  
    D3D12XBOX_SHADER_UNIT_DISABLE_FLAG_CU_9 = D3D12XBOX_SHADER_DISABLE_CU ( 9 ),  
    D3D12XBOX_SHADER_UNIT_DISABLE_FLAG_CU_10 = D3D12XBOX_SHADER_DISABLE_CU ( 10 ),  
} D3D12XBOX_SHADER_UNIT_DISABLE_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_SHADER_UNIT_DISABLE_FLAG_NONE | Do not disable any CUs. |  
| D3D12XBOX_SHADER_UNIT_DISABLE_FLAG_CU_0 | Disable CU 0. |  
| D3D12XBOX_SHADER_UNIT_DISABLE_FLAG_CU_1 | Disable CU 1. |  
| D3D12XBOX_SHADER_UNIT_DISABLE_FLAG_CU_2 | Disable CU 2. |  
| D3D12XBOX_SHADER_UNIT_DISABLE_FLAG_CU_3 | Disable CU 3. |  
| D3D12XBOX_SHADER_UNIT_DISABLE_FLAG_CU_4 | Disable CU 4. |  
| D3D12XBOX_SHADER_UNIT_DISABLE_FLAG_CU_5 | Disable CU 5. |  
| D3D12XBOX_SHADER_UNIT_DISABLE_FLAG_CU_6 | Disable CU 6. This CU is available only on Xbox One X hardware. |  
| D3D12XBOX_SHADER_UNIT_DISABLE_FLAG_CU_7 | Disable CU 7. This CU is available only on Xbox One X hardware. |  
| D3D12XBOX_SHADER_UNIT_DISABLE_FLAG_CU_8 | Disable CU 8. This CU is available only on Xbox One X hardware. |  
| D3D12XBOX_SHADER_UNIT_DISABLE_FLAG_CU_9 | Disable CU 9. This CU is available only on Xbox One X hardware. |  
| D3D12XBOX_SHADER_UNIT_DISABLE_FLAG_CU_10 | Disable CU 10. This CU is available only on Xbox One X DevKit hardware. |  
  
## Remarks  

[D3D12XBOX_GRAPHICS_SHADER_LIMITS_DESC](../structs/d3d12xbox_graphics_shader_limits_desc.md) and [D3D12XBOX_COMPUTE_SHADER_LIMITS_DESC](../structs/d3d12xbox_compute_shader_limits_desc.md) use this enumeration.  

## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)

