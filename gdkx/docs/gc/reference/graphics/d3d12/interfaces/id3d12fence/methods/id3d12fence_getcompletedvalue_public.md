---
author: sdgmiller
title: "GetCompletedValue"
description: "Gets the current value of the fence. (ID3D12Fence.GetCompletedValue)"
kindex: ID3D12Fence::GetCompletedValue
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12fence-getcompletedvalue.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Fence::GetCompletedValue


Gets the current value of the fence.




## Syntax

```cpp
UINT64 GetCompletedValue(
)
```

### Parameters
### Return value
Type: UINT64

Returns the current value of the fence. If the device has been removed, the return value will be <b>UINT64_MAX</b>.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Fence](../gc\reference\graphics\d3d12\interfaces\id3d12fence/id3d12fence_public.md)



[Multi-engine synchronization](https://learn.microsoft.com/windows/win32/direct3d12/user-mode-heap-synchronization)

