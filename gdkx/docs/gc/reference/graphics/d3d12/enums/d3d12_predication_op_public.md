---
author: sdgmiller
title: "D3D12_PREDICATION_OP"
description: "Specifies the predication operation to apply."
kindex: D3D12_PREDICATION_OP
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_predication_op.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_PREDICATION_OP


Specifies the predication operation to apply.



## Syntax

```cpp
typedef enum D3D12_PREDICATION_OP
{
    D3D12_PREDICATION_OP_EQUAL_ZERO = 0,
    D3D12_PREDICATION_OP_NOT_EQUAL_ZERO = 1
} D3D12_PREDICATION_OP
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_PREDICATION_OP_EQUAL_ZERO | Enables predication if all 64-bits are zero.  |
| D3D12_PREDICATION_OP_NOT_EQUAL_ZERO | Enables predication if at least one of the 64-bits are not zero.  |

## Remarks

This enum is used by [SetPredication](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_setpredication_public.md).


Predication is decoupled from queries.
Predication can be set based on the value of 64-bits within a buffer.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)



[Predication](https://learn.microsoft.com/windows/desktop/direct3d12/predication)
