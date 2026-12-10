---
author: sdgmiller
title: "D3D12_VERSIONED_DEVICE_REMOVED_EXTENDED_DATA"
description: "Represents versioned Device Removed Extended Data (DRED) data."
kindex: D3D12_VERSIONED_DEVICE_REMOVED_EXTENDED_DATA
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8f2547f96c61b4c1950a8bcfe2bc98739dc6f3b3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_versioned_device_removed_extended_data.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_VERSIONED_DEVICE_REMOVED_EXTENDED_DATA


Represents versioned Device Removed Extended Data (DRED) data, so that debuggers and debugger extensions can access DRED data.



## Syntax

```cpp
typedef struct D3D12_VERSIONED_DEVICE_REMOVED_EXTENDED_DATA
{
    D3D12_DRED_VERSION Version;
    D3D12_DEVICE_REMOVED_EXTENDED_DATA Dred_1_0;
    D3D12_DEVICE_REMOVED_EXTENDED_DATA1 Dred_1_1;
} D3D12_VERSIONED_DEVICE_REMOVED_EXTENDED_DATA
```

### Members
*Version*  
Type: D3D12_DRED_VERSION

A [D3D12_DRED_VERSION](../enums/d3d12_dred_version_public.md) value, specifying a DRED version. This value determines which inner data member (of the union) is active.


*Dred_1_0*  
Type: D3D12_DEVICE_REMOVED_EXTENDED_DATA

A [D3D12_DEVICE_REMOVED_EXTENDED_DATA](./d3d12_device_removed_extended_data_public.md) value, containing DRED version 1.0 data.


*Dred_1_1*  
Type: D3D12_DEVICE_REMOVED_EXTENDED_DATA1

A [D3D12_DEVICE_REMOVED_EXTENDED_DATA1](./d3d12_device_removed_extended_data1_public.md) value, containing DRED version 1.1 data.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

* [Core structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)
* [Use DRED to diagnose GPU faults](https://learn.microsoft.com/windows/desktop/direct3d12/use-dred)

