---
author: sdgmiller
title: "D3D12_RANGE_UINT64"
description: "Describes a memory range in a 64-bit address space."
kindex: D3D12_RANGE_UINT64
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_range_uint64.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RANGE_UINT64


Describes a memory range in a 64-bit address space.



## Syntax

```cpp
typedef struct D3D12_RANGE_UINT64
{
    UINT64 Begin;
    UINT64 End;
} D3D12_RANGE_UINT64
```

### Members
*Begin*  
Type: UINT64

The offset, in bytes, denoting the beginning of a memory range.


*End*  
Type: UINT64

The offset, in bytes, denoting the end of a memory range.
<b>End</b> is one-past-the-end.


## Remarks

<b>End</b> is one-past-the-end.
When <b>Begin</b> equals <b>End</b>, the range is empty.
The size of the range is (<b>End</b> - <b>Begin</b>).


This structure is used by the [D3D12_SUBRESOURCE_RANGE_UINT64](./d3d12_subresource_range_uint64_public.md) structure.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

