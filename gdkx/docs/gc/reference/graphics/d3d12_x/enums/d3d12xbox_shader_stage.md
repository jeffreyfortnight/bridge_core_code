---
author: sdgmiller
title: "D3D12XBOX_SHADER_STAGE (Xbox One family)"
description: "Specifies a shader stage."
kindex: D3D12XBOX_SHADER_STAGE
ms.author: mattbron
ms.topic: reference
edited: 07/12/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_SHADER_STAGE (Xbox One family)  

Specifies a shader stage.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_SHADER_STAGE  : UINT  
{  
    D3D12XBOX_SHADER_STAGE_VERTEX = 0,  
    D3D12XBOX_SHADER_STAGE_HULL = 1,  
    D3D12XBOX_SHADER_STAGE_DOMAIN = 2,  
    D3D12XBOX_SHADER_STAGE_GEOMETRY = 3,  
    D3D12XBOX_SHADER_STAGE_PIXEL = 4,  
    D3D12XBOX_SHADER_STAGE_COMPUTE = 5,  
} D3D12XBOX_SHADER_STAGE  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_SHADER_STAGE_VERTEX | The vertex shader stage. |  
| D3D12XBOX_SHADER_STAGE_HULL | The hull shader stage. |  
| D3D12XBOX_SHADER_STAGE_DOMAIN | The domain shader stage. |  
| D3D12XBOX_SHADER_STAGE_GEOMETRY | The geometry shader stage. |  
| D3D12XBOX_SHADER_STAGE_PIXEL | The pixel shader stage. |  
| D3D12XBOX_SHADER_STAGE_COMPUTE | The compute shader stage. |  
  
## Remarks

[Write32BitValueBottomOfShaderX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_write32bitvaluebottomofshaderx.md) uses this enumeration.

For more information on the graphics pipeline state, see [Managing Graphics Pipeline State in Direct3D 12](https://learn.microsoft.com/windows/win32/direct3d12/managing-graphics-pipeline-state-in-direct3d-12).

## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  

