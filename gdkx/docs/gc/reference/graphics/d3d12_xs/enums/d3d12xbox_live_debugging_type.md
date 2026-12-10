---
author: deepabh
title: "D3D12XBOX_LIVE_DEBUGGING_TYPE (Xbox Series consoles)"
description: "Desired type of live debugging"
kindex: D3D12XBOX_LIVE_DEBUGGING_TYPE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_LIVE_DEBUGGING_TYPE (Xbox Series consoles)  

Desired type of live debugging including disabiling it with 'none'.

Live debugging is limited to shader debugging currently. There are plans to extend it beyond shaders and provide live command buffer debugging as well in the near future.

## Syntax  

```cpp
enum D3D12XBOX_LIVE_DEBUGGING_TYPE
{
  D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_ANY = 0,
  D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_COMPUTE = 1,
  D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_VERTEX = 2,
  D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_PIXEL = 3,
  D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_GEOMETRY = 4,
  D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_HULL = 5,
  D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_DOMAIN = 6,
  D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_AMPLIFICATION = 7,
  D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_MESH = 8
  D3D12XBOX_LIVE_DEBUGGING_NONE = 0xFFFFFFFF,
}
```

## Constants  

| Constant | Description |
| -------- | ----------- |
| D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_ANY | Live debug any shader stage |
| D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_COMPUTE | Live debug compute shader stage |
| D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_VERTEX | Live debug vertex shader stage |
| D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_PIXEL | Live debug pixel shader stage |
| D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_GEOMETRY | Live debug geometry shader stage |
| D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_HULL | Live debug hull shader stage |
| D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_DOMAIN | Live debug domain shader stage |
| D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_AMPLIFICATION | Live debug amplification shader stage |
| D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_MESH | Live debug mesh shader stage |
| D3D12XBOX_LIVE_DEBUGGING_NONE | Disable live debugging |

## Remarks
First shader found of any type is made available to debug live when D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_ANY is set.

Live debugging can be disabled with D3D12XBOX_LIVE_DEBUGGING_NONE flag.

## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  

## See also  

[d3d12_xs members](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

