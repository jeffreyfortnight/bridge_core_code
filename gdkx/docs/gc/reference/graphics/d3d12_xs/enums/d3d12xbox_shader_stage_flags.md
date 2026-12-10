---
author: sdgmiller
title: "D3D12XBOX_SHADER_STAGE_FLAGS (Xbox Series consoles)"
description: "Enumeration of the different kinds of Shader stages."
kindex: D3D12XBOX_SHADER_STAGE_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_SHADER_STAGE_FLAGS (Xbox Series consoles)  

Enumeration of the different kinds of Shader stages. To be used with the [D3D12XBOX_SHADER_RECOMPILE_CALLBACK](../interfaces/ID3D12Device8/methods/id3d12device8_setshaderrecompilecallbackx.md) API.

## Syntax  

```cpp
enum D3D12XBOX_SHADER_STAGE_FLAGS
{
  D3D12XBOX_SHADER_STAGE_FLAG_NONE = 0x0,
  D3D12XBOX_SHADER_STAGE_FLAG_VERTEX = 0x1,
  D3D12XBOX_SHADER_STAGE_FLAG_HULL = 0x2,
  D3D12XBOX_SHADER_STAGE_FLAG_DOMAIN = 0x4,
  D3D12XBOX_SHADER_STAGE_FLAG_GEOMETRY = 0x8,
  D3D12XBOX_SHADER_STAGE_FLAG_PIXEL = 0x10,
  D3D12XBOX_SHADER_STAGE_FLAG_COMPUTE = 0x20,
  D3D12XBOX_SHADER_STAGE_FLAG_AMPLIFICATION = 0x40,
  D3D12XBOX_SHADER_STAGE_FLAG_MESH = 0x80
}
```

## Constants  

| Constant | Description |
| -------- | ----------- |
| D3D12XBOX_SHADER_STAGE_FLAG_NONE | No Shader |
| D3D12XBOX_SHADER_STAGE_FLAG_VERTEX | Vertex Shader |
| D3D12XBOX_SHADER_STAGE_FLAG_HULL | Hull Shader |
| D3D12XBOX_SHADER_STAGE_FLAG_DOMAIN | Domain Shader |
| D3D12XBOX_SHADER_STAGE_FLAG_GEOMETRY | Geometry Shader |
| D3D12XBOX_SHADER_STAGE_FLAG_PIXEL | Pixel Shader |
| D3D12XBOX_SHADER_STAGE_FLAG_COMPUTE | Compute Shader |
| D3D12XBOX_SHADER_STAGE_FLAG_AMPLIFICATION | Amplification Shader |
| D3D12XBOX_SHADER_STAGE_FLAG_MESH | Mesh Shader |


## Requirements  

**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series X&#124;S  

## See also  

[d3d12_xs members](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

