---
author: sdgmiller
title: "ID3D12DeviceRemovedExtendedData"
description: "Provides runtime access to Device Removed Extended Data (DRED) data."
kindex: ID3D12DeviceRemovedExtendedData
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8f2547f96c61b4c1950a8bcfe2bc98739dc6f3b3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nn-d3d12-id3d12deviceremovedextendeddata.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12DeviceRemovedExtendedData


Provides runtime access to Device Removed Extended Data (DRED) data. To retrieve the **ID3D12DeviceRemovedExtendedData** interface, call [QueryInterface](https://learn.microsoft.com/windows/desktop/api/unknwn/nf-unknwn-iunknown-queryinterface(refiid_void)) on an [ID3D12Device](../../../d3d12_x/interfaces/id3d12device/id3d12device.md) (or derived) interface, passing the interface identifier (IID) of **ID3D12DeviceRemovedExtendedData**.

## Inheritance

The **ID3D12DeviceRemovedExtendedData** interface inherits from the [IUnknown](https://learn.microsoft.com/windows/desktop/api/unknwn/nn-unknwn-iunknown) interface.


## Remarks

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

* [Core interfaces](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-interfaces)
* [Use DRED to diagnose GPU faults](https://learn.microsoft.com/windows/desktop/direct3d12/use-dred)
