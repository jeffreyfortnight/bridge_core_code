---
author: sdgmiller
title: "D3D12_DISPATCH_ARGUMENTS"
description: "Describes dispatch parameters, for use by the compute shader."
kindex: D3D12_DISPATCH_ARGUMENTS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 3f565be3559f8ffffefc46d291fa6b0eae45459e
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_dispatch_arguments.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_DISPATCH_ARGUMENTS


Describes dispatch parameters, for use by the compute shader.



## Syntax

```cpp
typedef struct D3D12_DISPATCH_ARGUMENTS
{
    UINT ThreadGroupCountX;
    UINT ThreadGroupCountY;
    UINT ThreadGroupCountZ;
} D3D12_DISPATCH_ARGUMENTS
```

### Members
*ThreadGroupCountX*  
Type: UINT

The size, in thread groups, of the x-dimension of the thread-group grid.


*ThreadGroupCountY*  
Type: UINT

The size, in thread groups, of the y-dimension of the thread-group grid.


*ThreadGroupCountZ*  
Type: UINT

The size, in thread groups, of the z-dimension of the thread-group grid.


## Remarks

The members of this structure serve the same purpose as the parameters of [Dispatch](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_dispatch_public.md).

A compiled compute shader defines the set of instructions to execute per thread and the number of threads to run per group. The thread-group parameters  indicate how many thread groups to execute. Each thread group contains the same number of threads, as defined by the compiled compute shader. The thread groups are organized in a three-dimensional grid. The total number of thread groups that the compiled compute shader executes is determined by the following calculation:


``` syntax
ThreadGroupCountX * ThreadGroupCountY * ThreadGroupCountZ
```

In particular, if any of the values in the thread-group parameters are 0, nothing will happen.


The maximum size of any dimension is 65535.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)
