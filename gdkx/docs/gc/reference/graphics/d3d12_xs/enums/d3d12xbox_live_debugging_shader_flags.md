---
author: deepabh
title: "D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS (Xbox Series consoles)"
description: "Flags used to specify which shader to debug live"
kindex: D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: 02/07/2023
permissioned-type: secret
---

# D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS (Xbox Series consoles)  

Flags used to specify which shader to debug live

## Syntax  

```cpp
enum D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS
{
  D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS_NONE = 0x00,
  D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS_ANY = 0x01,
}
```

## Constants  

| Constant | Description |
| -------- | ----------- |
| D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS_NONE | Live debug a shader of the specified type with specified parameters. Rest of the parameters in D3D12XBOX_LIVE_DEBUGGING_xxx_SHADER_PARAMETERS struct in [D3D12XBOX_LIVE_DEBUGGING_PARAMETERS](../structs/d3d12xbox_live_debugging_parameters.md) are used to search the particular shader. |
| D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS_ANY | Live debug any shader of the specified type. Rest of the parameters in D3D12XBOX_LIVE_DEBUGGING_xxx_SHADER_PARAMETERS struct in [D3D12XBOX_LIVE_DEBUGGING_PARAMETERS](../structs/d3d12xbox_live_debugging_parameters.md) are ignored when this value is set. |

  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  

## See also  

[d3d12_xs members](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

