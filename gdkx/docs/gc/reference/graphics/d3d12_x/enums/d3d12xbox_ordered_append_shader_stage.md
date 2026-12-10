---
author: sdgmiller
title: "D3D12XBOX_ORDERED_APPEND_SHADER_STAGE (Xbox One family)"
description: "Associates an Ordered Append counter with a shader stage. Only Compute Shader is currently supported."
kindex: D3D12XBOX_ORDERED_APPEND_SHADER_STAGE
ms.author: mattbron
ms.topic: reference
edited: '08/08/2019'
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_ORDERED_APPEND_SHADER_STAGE (Xbox One family)  
  
Associates an Ordered Append counter with a shader stage. Only Compute Shader is currently supported.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_ORDERED_APPEND_SHADER_STAGE
{  
    D3D12XBOX_ORDERED_APPEND_SHADER_STAGE_VS = 0,  
    D3D12XBOX_ORDERED_APPEND_SHADER_STAGE_PS = 1,  
    D3D12XBOX_ORDERED_APPEND_SHADER_STAGE_CS = 2  
} D3D12XBOX_ORDERED_APPEND_SHADER_STAGE  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_ORDERED_APPEND_SHADER_STAGE_VS | Vertex shader. Not supported at this time. |  
| D3D12XBOX_ORDERED_APPEND_SHADER_STAGE_PS | Pixel shader. Not supported at this time. |  
| D3D12XBOX_ORDERED_APPEND_SHADER_STAGE_CS | Compute shader. |  
  
## Remarks  

`D3D12XBOX_ORDERED_APPEND_SHADER_STAGE` associates an Ordered Append counter with a shader stage. 
**D3D12XBOX_ORDERED_APPEND_SHADER_STAGE_CS** is the only supported value. 
[SetupOrderedAppendCounterX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_setuporderedappendcounterx.md) uses this enumeration.  
  
## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also  
  
[ID3D12GraphicsCommandList](../interfaces/id3d12graphicscommandlist/id3d12graphicscommandlist.md) 
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  

