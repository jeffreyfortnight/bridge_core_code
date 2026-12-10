---
author: sdgmiller
title: "D3D12_SUBRESOURCE_RANGE_UINT64"
description: "Describes a subresource memory range."
kindex: D3D12_SUBRESOURCE_RANGE_UINT64
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_subresource_range_uint64.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_SUBRESOURCE_RANGE_UINT64


Describes a subresource memory range.



## Syntax

```cpp
typedef struct D3D12_SUBRESOURCE_RANGE_UINT64
{
    UINT Subresource;
    D3D12_RANGE_UINT64 Range;
} D3D12_SUBRESOURCE_RANGE_UINT64
```

### Members
*Subresource*  
Type: UINT

The index of the subresource.


*Range*  
Type: D3D12_RANGE_UINT64

A memory range within the subresource.


## Remarks

This structure is used by the [AtomicCopyBufferUINT](../interfaces/id3d12graphicscommandlist1/methods/id3d12graphicscommandlist1_atomiccopybufferuint_public.md) and [AtomicCopyBufferUINT64](../interfaces/id3d12graphicscommandlist1/methods/id3d12graphicscommandlist1_atomiccopybufferuint64_public.md) methods.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)
