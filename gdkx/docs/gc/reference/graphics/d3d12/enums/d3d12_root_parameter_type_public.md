---
author: sdgmiller
title: "D3D12_ROOT_PARAMETER_TYPE"
description: "Specifies the type of root signature slot."
kindex: D3D12_ROOT_PARAMETER_TYPE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_root_parameter_type.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_ROOT_PARAMETER_TYPE


Specifies the type of root signature slot.



## Syntax

```cpp
typedef enum D3D12_ROOT_PARAMETER_TYPE
{
    D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE = 0,
    D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS = 0,
    D3D12_ROOT_PARAMETER_TYPE_CBV = 0,
    D3D12_ROOT_PARAMETER_TYPE_SRV = 0,
    D3D12_ROOT_PARAMETER_TYPE_UAV = 0
} D3D12_ROOT_PARAMETER_TYPE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE | The slot is for a descriptor table.  |
| D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS | The slot is for root constants.  |
| D3D12_ROOT_PARAMETER_TYPE_CBV | The slot is for a constant-buffer view (CBV).  |
| D3D12_ROOT_PARAMETER_TYPE_SRV | The slot is for a shader-resource view (SRV).  |
| D3D12_ROOT_PARAMETER_TYPE_UAV | The slot is for a unordered-access view (UAV).  |

## Remarks

This enum is used by the [D3D12_ROOT_PARAMETER](../structs/d3d12_root_parameter_public.md) structure.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)



[Creating a Root Signature](https://learn.microsoft.com/windows/desktop/direct3d12/creating-a-root-signature)
