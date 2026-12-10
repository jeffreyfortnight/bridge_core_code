---
author: sdgmiller
title: "D3D12_RANGE"
description: "Describes a memory range."
kindex: D3D12_RANGE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_range.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RANGE


Describes a memory range.



## Syntax

```cpp
typedef struct D3D12_RANGE
{
    SIZE_T Begin;
    SIZE_T End;
} D3D12_RANGE
```

### Members
*Begin*  
Type: SIZE_T

The offset, in bytes, denoting the beginning of a memory range.


*End*  
Type: SIZE_T

The offset, in bytes, denoting the end of a memory range.
<b>End</b> is one-past-the-end.


## Remarks

<b>End</b> is one-past-the-end.
When <b>Begin</b> equals <b>End</b>, the range is empty.
The size of the range is (<b>End</b> - <b>Begin</b>).


This structure is used by the [Map](../interfaces/id3d12resource/methods/id3d12resource_map_public.md) and [Unmap](../interfaces/id3d12resource/methods/id3d12resource_unmap_public.md) methods.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_RANGE](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-range)



[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)
