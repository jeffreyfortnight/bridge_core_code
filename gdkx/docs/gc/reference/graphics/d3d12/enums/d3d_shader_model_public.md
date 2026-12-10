---
author: sdgmiller
title: "D3D_SHADER_MODEL"
description: "Specifies a shader model."
kindex: D3D_SHADER_MODEL
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 72d6e7b90240c0e5bff2a5bec2516b451184114b
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d_shader_model.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D_SHADER_MODEL


Specifies a shader model.



## Syntax

```cpp
typedef enum D3D_SHADER_MODEL
{
    D3D_SHADER_MODEL_5_1 = 81,
    D3D_SHADER_MODEL_6_0 = 96,
    D3D_SHADER_MODEL_6_1 = 97,
    D3D_SHADER_MODEL_6_2 = 98,
    D3D_SHADER_MODEL_6_3 = 99,
    D3D_SHADER_MODEL_6_4 = 100,
    D3D_SHADER_MODEL_6_5 = 101,
    D3D_SHADER_MODEL_6_6 = 102,
    D3D_SHADER_MODEL_6_7 = 103
} D3D_SHADER_MODEL
```

## Constants

| Constant | Description |
| --- | --- |
| D3D_SHADER_MODEL_5_1 | Indicates shader model 5.1.  |
| D3D_SHADER_MODEL_6_0 | Indicates shader model 6.0. Compiling a shader model 6.0 shader requires using the DXC compiler (see [DirectX Shader Compiler](https://github.com/Microsoft/DirectXShaderCompiler)), and is not supported by legacy **FXC**.  |
| D3D_SHADER_MODEL_6_1 | Indicates shader model 6.1.  |
| D3D_SHADER_MODEL_6_2 |  |
| D3D_SHADER_MODEL_6_3 |  |
| D3D_SHADER_MODEL_6_4 | Shader model 6.4 support was added in Windows 10, Version 1903, and is required for DirectX Raytracing (DXR).  |
| D3D_SHADER_MODEL_6_5 | Shader model 6.5 support was added in Windows 10, Version 2004, and is required for Direct Machine Learning.  |
| D3D_SHADER_MODEL_6_6 | Shader model 6.6 support was added in Windows 11 and the DirectX 12 Agility SDK.  |
| D3D_SHADER_MODEL_6_7 | Shader model 6.7 support was added in the DirectX 12 Agility SDK v1.6. See [Agility SDK 1.606.3: Shader Model 6.7 is now publicly available!](https://devblogs.microsoft.com/directx/shader-model-6-7/) on the DirectX developer blog.  |

## Remarks

This enum is used by the [D3D12_FEATURE_DATA_SHADER_MODEL](../structs/d3d12_feature_data_shader_model_public.md) structure.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
