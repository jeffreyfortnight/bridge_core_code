---
author: sdgmiller
title: "GetAdapterLuid"
description: "Gets a locally unique identifier for the current device (adapter)."
kindex: ID3D12Device::GetAdapterLuid
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 1b5d0bcdd134b975a1f3733162ce79e3c37e1754
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device-getadapterluid.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device::GetAdapterLuid


Gets a locally unique identifier for the current device (adapter).




## Syntax

```cpp
LUID GetAdapterLuid(
)
```

### Parameters
### Return value
Type: LUID

The locally unique identifier for the adapter.


## Remarks

This method returns a unique identifier for the adapter that is specific to the adapter hardware.
Applications can use this identifier to define robust mappings across various APIs (Direct3D 12, DXGI).


A locally unique identifier (LUID) is a 64-bit value that is guaranteed to be unique only on the system on which it was generated.
The uniqueness of a locally unique identifier (LUID) is guaranteed only until the system is restarted.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Device](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)

