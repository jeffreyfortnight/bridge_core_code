---
author: sdgmiller
title: "D3D12_DRED_ENABLEMENT"
description: "Defines constants that specify render/compute GPU operations. (D3D12_DRED_ENABLEMENT)"
kindex: D3D12_DRED_ENABLEMENT
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_dred_enablement.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_DRED_ENABLEMENT


Defines constants (used by the [ID3D12DeviceRemovedExtendedDataSettings interface](../interfaces/id3d12deviceremovedextendeddatasettings/id3d12deviceremovedextendeddatasettings_public.md)) that specify how individual Device Removed Extended Data (DRED) features are enabled. As of DRED version 1.1, the default value for all settings is **D3D12_DRED_ENABLEMENT_SYSTEM_CONTROLLED**.



## Syntax

```cpp
typedef enum D3D12_DRED_ENABLEMENT
{
    D3D12_DRED_ENABLEMENT_SYSTEM_CONTROLLED (0) = 0,
    D3D12_DRED_ENABLEMENT_FORCED_OFF (1) = 0,
    D3D12_DRED_ENABLEMENT_FORCED_ON (2) = 0
} D3D12_DRED_ENABLEMENT
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_DRED_ENABLEMENT_SYSTEM_CONTROLLED (0) | Specifies that a DRED feature is enabled only when DRED is turned on by the system automatically (for example, when a user is reproducing a problem via FeedbackHub).  |
| D3D12_DRED_ENABLEMENT_FORCED_OFF (1) | Specifies that a DRED feature should be force-disabled, regardless of the system state.  |
| D3D12_DRED_ENABLEMENT_FORCED_ON (2) | Specifies that a DRED feature should be force-enabled, regardless of the system state.  |

## Remarks

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

* [Core enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
* [Use DRED to diagnose GPU faults](https://learn.microsoft.com/windows/desktop/direct3d12/use-dred)
