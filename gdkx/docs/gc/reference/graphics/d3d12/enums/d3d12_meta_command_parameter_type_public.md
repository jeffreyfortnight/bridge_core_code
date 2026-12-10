---
author: sdgmiller
title: "D3D12_META_COMMAND_PARAMETER_TYPE"
description: "Defines constants that specify the data type of a parameter to a meta command."
kindex: D3D12_META_COMMAND_PARAMETER_TYPE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_meta_command_parameter_type.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_META_COMMAND_PARAMETER_TYPE


Defines constants that specify the data type of a parameter to a meta command.



## Syntax

```cpp
typedef enum D3D12_META_COMMAND_PARAMETER_TYPE
{
    D3D12_META_COMMAND_PARAMETER_TYPE_FLOAT = 0,
    D3D12_META_COMMAND_PARAMETER_TYPE_UINT64 = 1,
    D3D12_META_COMMAND_PARAMETER_TYPE_GPU_VIRTUAL_ADDRESS = 2,
    D3D12_META_COMMAND_PARAMETER_TYPE_CPU_DESCRIPTOR_HANDLE_HEAP_TYPE_CBV_SRV_UAV = 3,
    D3D12_META_COMMAND_PARAMETER_TYPE_GPU_DESCRIPTOR_HANDLE_HEAP_TYPE_CBV_SRV_UAV = 4
} D3D12_META_COMMAND_PARAMETER_TYPE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_META_COMMAND_PARAMETER_TYPE_FLOAT | Specifies that the parameter is of type [FLOAT](https://learn.microsoft.com/windows/desktop/WinProg/windows-data-types).  |
| D3D12_META_COMMAND_PARAMETER_TYPE_UINT64 | Specifies that the parameter is of type [UINT64](https://learn.microsoft.com/windows/desktop/WinProg/windows-data-types).  |
| D3D12_META_COMMAND_PARAMETER_TYPE_GPU_VIRTUAL_ADDRESS | Specifies that the parameter is a GPU virtual address.  |
| D3D12_META_COMMAND_PARAMETER_TYPE_CPU_DESCRIPTOR_HANDLE_HEAP_TYPE_CBV_SRV_UAV | Specifies that the parameter is a CPU descriptor handle to a heap containing either constant buffer views, shader resource views, or unordered access views.  |
| D3D12_META_COMMAND_PARAMETER_TYPE_GPU_DESCRIPTOR_HANDLE_HEAP_TYPE_CBV_SRV_UAV | Specifies that the parameter is a GPU descriptor handle to a heap containing either constant buffer views, shader resource views, or unordered access views. |

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family