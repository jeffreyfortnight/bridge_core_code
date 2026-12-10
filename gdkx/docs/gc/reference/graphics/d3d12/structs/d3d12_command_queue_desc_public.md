---
author: sdgmiller
title: "D3D12_COMMAND_QUEUE_DESC"
description: "Describes a command queue."
kindex: D3D12_COMMAND_QUEUE_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 930a98df2ce7e014c4a18f321ce24109cf4e4d8d
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_command_queue_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_COMMAND_QUEUE_DESC


Describes a command queue.



## Syntax

```cpp
typedef struct D3D12_COMMAND_QUEUE_DESC
{
    D3D12_COMMAND_LIST_TYPE Type;
    INT Priority;
    D3D12_COMMAND_QUEUE_FLAGS Flags;
    UINT NodeMask;
} D3D12_COMMAND_QUEUE_DESC
```

### Members
*Type*  
Type: D3D12_COMMAND_LIST_TYPE

Specifies one member of [D3D12_COMMAND_LIST_TYPE](../../d3d12_x/enums/d3d12_command_list_type.md).


*Priority*  
Type: INT

The priority for the command queue, as a
[D3D12_COMMAND_QUEUE_PRIORITY](../enums/d3d12_command_queue_priority_public.md) enumeration constant to select normal or high priority.


*Flags*  
Type: D3D12_COMMAND_QUEUE_FLAGS

Specifies any flags from the [D3D12_COMMAND_QUEUE_FLAGS](../../d3d12_x/enums/d3d12_command_queue_flags.md) enumeration.


*NodeMask*  
Type: UINT

For single GPU operation, set this to zero. If there are multiple GPU nodes, set a bit to identify the node (the  device's physical adapter) to which the command queue applies.
Each bit in the mask corresponds to a single node.
Only 1 bit must be set.
Refer to [Multi-adapter systems](https://learn.microsoft.com/windows/win32/direct3d12/multi-engine).


## Remarks

This structure is passed into [CreateCommandQueue](../interfaces/id3d12device/methods/id3d12device_createcommandqueue_public.md).


This structure is returned by [ID3D12CommandQueue::GetDesc](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_getdesc_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/win32/direct3d12/direct3d-12-structures)
