---
author: sdgmiller
title: "D3D12_DEVICE_REMOVED_EXTENDED_DATA"
description: "Represents Device Removed Extended Data (DRED) version 1.0 data."
kindex: D3D12_DEVICE_REMOVED_EXTENDED_DATA
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8f2547f96c61b4c1950a8bcfe2bc98739dc6f3b3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_device_removed_extended_data.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_DEVICE_REMOVED_EXTENDED_DATA


> **Note:**  
> As of Windows 10, version 1903, **D3D12_DEVICE_REMOVED_EXTENDED_DATA** is deprecated, and it may not be available in future versions of Windows. Use [**D3D12_DEVICE_REMOVED_EXTENDED_DATA1**](./d3d12_device_removed_extended_data1_public.md), instead.

Represents Device Removed Extended Data (DRED) version 1.0 data.



## Syntax

```cpp
typedef struct D3D12_DEVICE_REMOVED_EXTENDED_DATA
{
    D3D12_DRED_FLAGS Flags;
    D3D12_AUTO_BREADCRUMB_NODE  pHeadAutoBreadcrumbNode;
} D3D12_DEVICE_REMOVED_EXTENDED_DATA
```

### Members
*Flags*  
Type: D3D12_DRED_FLAGS

An input parameter of type [D3D12_DRED_FLAGS](../enums/d3d12_dred_flags_public.md), specifying control flags for the Direct3D runtime.


*pHeadAutoBreadcrumbNode*  
Type: D3D12_AUTO_BREADCRUMB_NODE *

An output parameter of type pointer to [D3D12_AUTO_BREADCRUMB_NODE](./d3d12_auto_breadcrumb_node_public.md) representing the returned auto-breadcrumb object(s). This is a pointer to the head of a linked list of auto-breadcrumb objects. All of the nodes in the linked list represent potentially incomplete command list execution on the GPU at the time of the device-removal event.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

* [Core structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)
* [Use DRED to diagnose GPU faults](https://learn.microsoft.com/windows/desktop/direct3d12/use-dred)

