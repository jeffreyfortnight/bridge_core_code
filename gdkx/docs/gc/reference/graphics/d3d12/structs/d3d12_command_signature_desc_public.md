---
author: sdgmiller
title: "D3D12_COMMAND_SIGNATURE_DESC"
description: "Describes the arguments (parameters) of a command signature."
kindex: D3D12_COMMAND_SIGNATURE_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: cb12e7a455a405183abb3cbbebbf434709010bd4
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_command_signature_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_COMMAND_SIGNATURE_DESC


Describes the arguments (parameters) of a command signature.



## Syntax

```cpp
typedef struct D3D12_COMMAND_SIGNATURE_DESC
{
    UINT ByteStride;
    UINT NumArgumentDescs;
    const D3D12_INDIRECT_ARGUMENT_DESC  pArgumentDescs;
    UINT NodeMask;
} D3D12_COMMAND_SIGNATURE_DESC
```

### Members
*ByteStride*  
Type: UINT

Specifies the size of each command in the drawing buffer, in bytes.


*NumArgumentDescs*  
Type: UINT

Specifies the number of arguments in the command signature.


*pArgumentDescs*  
Type: const D3D12_INDIRECT_ARGUMENT_DESC *

An array of [D3D12_INDIRECT_ARGUMENT_DESC](../../d3d12_x/structs/d3d12_indirect_argument_desc.md) structures,
containing details of the arguments, including whether the argument is a vertex buffer, constant, constant buffer view, shader resource view, or unordered access view.


*NodeMask*  
Type: UINT

For single GPU operation, set this to zero. If there are multiple GPU nodes, set bits to identify the nodes (the  device's physical adapters) for which the command signature is to apply.
Each bit in the mask corresponds to a single node.
Refer to [Multi-adapter systems](https://learn.microsoft.com/windows/win32/direct3d12/multi-engine).


## Remarks

Use this structure by [CreateCommandSignature](../interfaces/id3d12device/methods/id3d12device_createcommandsignature_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/win32/direct3d12/direct3d-12-structures)
