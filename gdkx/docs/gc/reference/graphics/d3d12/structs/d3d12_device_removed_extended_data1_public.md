---
author: sdgmiller
title: "D3D12_DEVICE_REMOVED_EXTENDED_DATA1"
description: "Represents Device Removed Extended Data (DRED) version 1.1 data."
kindex: D3D12_DEVICE_REMOVED_EXTENDED_DATA1
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8f2547f96c61b4c1950a8bcfe2bc98739dc6f3b3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_device_removed_extended_data1.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_DEVICE_REMOVED_EXTENDED_DATA1


Represents Device Removed Extended Data (DRED) version 1.1 device removal data, so that debuggers and debugger extensions can access DRED data. Also see [D3D12_VERSIONED_DEVICE_REMOVED_EXTENDED_DATA](./d3d12_versioned_device_removed_extended_data_public.md).

This structure is not used by any interface methods, and it provides no runtime API access.



## Syntax

```cpp
typedef struct D3D12_DEVICE_REMOVED_EXTENDED_DATA1
{
    UNKNOWN_TYPE DeviceRemovedReason;
    UNKNOWN_TYPE AutoBreadcrumbsOutput;
    D3D12_AUTO_BREADCRUMB_NODE  pHeadAutoBreadcrumbNode;
    UNKNOWN_TYPE PageFaultOutput;
} D3D12_DEVICE_REMOVED_EXTENDED_DATA1
```

### Members
*DeviceRemovedReason*  
An [HRESULT](https://learn.microsoft.com/windows/desktop/com/structure-of-com-error-codes) containing the reason the device was removed (matches the return value of [GetDeviceRemovedReason](../interfaces/id3d12device/methods/id3d12device_getdeviceremovedreason_public.md)). Also see [COM Error Codes (UI, Audio, DirectX, Codec)](https://learn.microsoft.com/windows/desktop/com/com-error-codes-10).


*AutoBreadcrumbsOutput*  
A [D3D12_DRED_AUTO_BREADCRUMBS_OUTPUT](./d3d12_auto_breadcrumb_node_public.md) value that contains the auto-breadcrumb state prior to device removal.


*pHeadAutoBreadcrumbNode*  
Type: D3D12_AUTO_BREADCRUMB_NODE *

An output parameter of type pointer to [D3D12_AUTO_BREADCRUMB_NODE](./d3d12_auto_breadcrumb_node_public.md) representing the returned auto-breadcrumb object(s). This is a pointer to the head of a linked list of auto-breadcrumb node objects. All of the nodes in the linked list represent potentially incomplete command list execution on the GPU at the time of the device-removal event.


*PageFaultOutput*  
A [D3D12_DRED_PAGE_FAULT_OUTPUT](./d3d12_auto_breadcrumb_node_public.md) value that contains page fault data if device removal was the result of a GPU page fault.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

* [Core structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)
* [D3D12_VERSIONED_DEVICE_REMOVED_EXTENDED_DATA](./d3d12_versioned_device_removed_extended_data_public.md)
* [Use DRED to diagnose GPU faults](https://learn.microsoft.com/windows/desktop/direct3d12/use-dred)

