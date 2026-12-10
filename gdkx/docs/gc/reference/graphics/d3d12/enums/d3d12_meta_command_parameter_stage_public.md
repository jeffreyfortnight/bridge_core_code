---
author: sdgmiller
title: "D3D12_META_COMMAND_PARAMETER_STAGE"
description: "Defines constants that specify the stage of a parameter to a meta command."
kindex: D3D12_META_COMMAND_PARAMETER_STAGE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_meta_command_parameter_stage.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_META_COMMAND_PARAMETER_STAGE


Defines constants that specify the stage of a parameter to a meta command.



## Syntax

```cpp
typedef enum D3D12_META_COMMAND_PARAMETER_STAGE
{
    D3D12_META_COMMAND_PARAMETER_STAGE_CREATION = 0,
    D3D12_META_COMMAND_PARAMETER_STAGE_INITIALIZATION = 1,
    D3D12_META_COMMAND_PARAMETER_STAGE_EXECUTION = 2
} D3D12_META_COMMAND_PARAMETER_STAGE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_META_COMMAND_PARAMETER_STAGE_CREATION | Specifies that the parameter is used at the meta command creation stage.  |
| D3D12_META_COMMAND_PARAMETER_STAGE_INITIALIZATION | Specifies that the parameter is used at the meta command initialization stage.  |
| D3D12_META_COMMAND_PARAMETER_STAGE_EXECUTION | Specifies that the parameter is used at the meta command execution stage.  |

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family