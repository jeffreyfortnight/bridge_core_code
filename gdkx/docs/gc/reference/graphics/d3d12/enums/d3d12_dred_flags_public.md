---
author: sdgmiller
title: "D3D12_DRED_FLAGS"
description: "Defines constants used in the D3D12_DEVICE_REMOVED_EXTENDED_DATA structure to specify control flags for the Direct3D runtime."
kindex: D3D12_DRED_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8f2547f96c61b4c1950a8bcfe2bc98739dc6f3b3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_dred_flags.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_DRED_FLAGS


> **Note:**  
> As of Windows 10, version 1903, **D3D12_DRED_FLAGS** is deprecated, and it may not be available in future versions of Windows.

Defines constants used in the [D3D12_DEVICE_REMOVED_EXTENDED_DATA structure](../structs/d3d12_device_removed_extended_data_public.md) to specify control flags for the Direct3D runtime. Values can be bitwise OR'd together.



## Syntax

```cpp
typedef enum D3D12_DRED_FLAGS
{
    D3D12_DRED_FLAG_NONE (0x0) = 0,
    D3D12_DRED_FLAG_FORCE_ENABLE (0x1) = 0,
    D3D12_DRED_FLAG_DISABLE_AUTOBREADCRUMBS (0x2) = 0
} D3D12_DRED_FLAGS
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_DRED_FLAG_NONE (0x0) | Typically specifies that Device Removed Extended Data (DRED) is disabled, except for when user-initiated feedback is used to produce a repro, or when otherwise enabled by Windows via automatic detection of process-instability issues. This is the default value.  |
| D3D12_DRED_FLAG_FORCE_ENABLE (0x1) | Forces DRED to be enabled, regardless of the system state.  |
| D3D12_DRED_FLAG_DISABLE_AUTOBREADCRUMBS (0x2) | Disables DRED auto breadcrumbs.  |

## Remarks

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

* [Core enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
* [D3D12_DEVICE_REMOVED_EXTENDED_DATA structure](../structs/d3d12_device_removed_extended_data_public.md)
* [Use DRED to diagnose GPU faults](https://learn.microsoft.com/windows/desktop/direct3d12/use-dred)
