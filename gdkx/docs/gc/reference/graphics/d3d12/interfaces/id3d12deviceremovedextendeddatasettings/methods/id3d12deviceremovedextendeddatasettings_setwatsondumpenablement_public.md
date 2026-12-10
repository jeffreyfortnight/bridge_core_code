---
author: sdgmiller
title: "SetWatsonDumpEnablement"
description: "Configures the enablement settings for Device Removed Extended Data (DRED) Watson dump creation."
kindex: ID3D12DeviceRemovedExtendedDataSettings::SetWatsonDumpEnablement
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: dd61202b7080ba5bb83f87d5d3d4f3d20a25bc5f
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12deviceremovedextendeddatasettings-setwatsondumpenablement.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12DeviceRemovedExtendedDataSettings::SetWatsonDumpEnablement


Configures the enablement settings for Device Removed Extended Data (DRED) dump creation for [Windows Error Reporting (WER)](https://learn.microsoft.com/windows/desktop/wer/windows-error-reporting), also known as Watson.


## Syntax

```cpp
void SetWatsonDumpEnablement(
    D3D12_DRED_ENABLEMENT Enablement
)
```

### Parameters
*Enablement*  
Type: D3D12_DRED_ENABLEMENT

A [D3D12_DRED_ENABLEMENT](../../../enums/d3d12_dred_enablement_public.md) value. The default is **D3D12_DRED_ENABLEMENT_SYSTEM_CONTROLLED**.


### Return value
Type: void

None.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

* [ID3D12DeviceRemovedExtendedDataSettings interface](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)
* [Use DRED to diagnose GPU faults](https://learn.microsoft.com/windows/desktop/direct3d12/use-dred)


