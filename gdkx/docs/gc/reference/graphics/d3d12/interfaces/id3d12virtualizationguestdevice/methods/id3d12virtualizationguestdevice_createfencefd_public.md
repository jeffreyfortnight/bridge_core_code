---
author: sdgmiller
title: "CreateFenceFd"
description: "Unused on Xbox"
kindex: ID3D12VirtualizationGuestDevice::CreateFenceFd
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 83a5e1477f7ac288683d2246557e0598a167b447
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12virtualizationguestdevice-createfencefd.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12VirtualizationGuestDevice::CreateFenceFd

Unused on Xbox

## Syntax

```cpp
HRESULT CreateFenceFd(
    ID3D12Fence  pFence,
    UINT64 FenceValue,
    int  pFenceFd
)
```

### Parameters
*pFence*  
Type: ID3D12Fence *



*FenceValue*  
Type: UINT64



*pFenceFd*  
Type: int *



### Return value
Type: HRESULT



## Remarks

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also