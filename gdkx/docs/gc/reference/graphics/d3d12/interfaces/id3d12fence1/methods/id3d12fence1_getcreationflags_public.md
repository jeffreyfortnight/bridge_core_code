---
author: sdgmiller
title: "GetCreationFlags"
description: "Gets the flags used to create the fence represented by the current instance."
kindex: ID3D12Fence1::GetCreationFlags
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 1b5d0bcdd134b975a1f3733162ce79e3c37e1754
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12fence1-getcreationflags.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Fence1::GetCreationFlags


Gets the flags used to create the fence represented by the current instance.




## Syntax

```cpp
D3D12_FENCE_FLAGS GetCreationFlags(
)
```

### Parameters
### Return value
Type: D3D12_FENCE_FLAGS

The flags used to create the fence.


## Remarks

The flags returned by <b>GetCreationFlags</b> are used mainly for opening a shared fence.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Id3d12fence1](../gc\reference\graphics\d3d12\interfaces\id3d12fence1/id3d12fence1_public.md)



[Multi-engine synchronization](https://learn.microsoft.com/windows/win32/direct3d12/user-mode-heap-synchronization)

