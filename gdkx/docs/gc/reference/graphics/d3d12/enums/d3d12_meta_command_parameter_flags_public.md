---
author: sdgmiller
title: "D3D12_META_COMMAND_PARAMETER_FLAGS"
description: "Defines constants that specify the flags for a parameter to a meta command. Values can be bitwise OR'd together."
kindex: D3D12_META_COMMAND_PARAMETER_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_meta_command_parameter_flags.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_META_COMMAND_PARAMETER_FLAGS


Defines constants that specify the flags for a parameter to a meta command. Values can be bitwise OR'd together.



## Syntax

```cpp
typedef enum D3D12_META_COMMAND_PARAMETER_FLAGS
{
    D3D12_META_COMMAND_PARAMETER_FLAG_INPUT = 1,
    D3D12_META_COMMAND_PARAMETER_FLAG_OUTPUT = 2
} D3D12_META_COMMAND_PARAMETER_FLAGS
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_META_COMMAND_PARAMETER_FLAG_INPUT | Specifies that the parameter is an input resource.  |
| D3D12_META_COMMAND_PARAMETER_FLAG_OUTPUT | Specifies that the parameter is an output resource.  |

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family