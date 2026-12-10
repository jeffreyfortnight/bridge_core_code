---
author: sdgmiller
title: "D3D12_DRED_VERSION"
description: "Defines constants that specify a version of Device Removed Extended Data (DRED), as used by the D3D12_VERSIONED_DEVICE_REMOVED_EXTENDED_DATA structure."
kindex: D3D12_DRED_VERSION
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8f2547f96c61b4c1950a8bcfe2bc98739dc6f3b3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_dred_version.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_DRED_VERSION


Defines constants that specify a version of Device Removed Extended Data (DRED), as used by the [D3D12_VERSIONED_DEVICE_REMOVED_EXTENDED_DATA structure](../structs/d3d12_versioned_device_removed_extended_data_public.md).



## Syntax

```cpp
typedef enum D3D12_DRED_VERSION
{
    D3D12_DRED_VERSION_1_0 (0x1) = 0,
    D3D12_DRED_VERSION_1_1 (0x2) = 0
} D3D12_DRED_VERSION
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_DRED_VERSION_1_0 (0x1) | Specifies DRED version 1.0.  |
| D3D12_DRED_VERSION_1_1 (0x2) | Specifies DRED version 1.1.  |

## Remarks

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

* [Core enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
* [Use DRED to diagnose GPU faults](https://learn.microsoft.com/windows/desktop/direct3d12/use-dred)
