---
author: sdgmiller
title: "GetTimestampFrequency"
description: "This method is used to determine the rate at which the GPU timestamp counter increments."
kindex: ID3D12CommandQueue::GetTimestampFrequency
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12commandqueue-gettimestampfrequency.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12CommandQueue::GetTimestampFrequency


This method is used to determine the rate at which the GPU timestamp counter increments.


## Syntax

```cpp
HRESULT GetTimestampFrequency(
    UINT64  pFrequency
)
```

### Parameters
*pFrequency [out]*  
Type: UINT64 *

The GPU timestamp counter frequency (in ticks/second).


### Return value
Type: HRESULT

This method returns one of the [Direct3D 12 Return Codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).


## Remarks

For more information, refer to [Timing](https://learn.microsoft.com/windows/desktop/direct3d12/timing).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12CommandQueue](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12CommandQueue/id3d12commandqueue_xs.md)

