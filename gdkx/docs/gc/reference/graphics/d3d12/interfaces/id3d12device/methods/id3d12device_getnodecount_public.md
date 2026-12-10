---
author: sdgmiller
title: "GetNodeCount"
description: "Reports the number of physical adapters (nodes) that are associated with this device."
kindex: ID3D12Device::GetNodeCount
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 1b5d0bcdd134b975a1f3733162ce79e3c37e1754
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device-getnodecount.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device::GetNodeCount


Reports the number of physical adapters (nodes) that are associated with this device.




## Syntax

```cpp
UINT GetNodeCount(
)
```

### Parameters
### Return value
Type: UINT

The number of physical adapters (nodes) that this device has.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Device](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)

