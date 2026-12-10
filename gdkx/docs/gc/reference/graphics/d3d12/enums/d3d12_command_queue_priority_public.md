---
author: sdgmiller
title: "D3D12_COMMAND_QUEUE_PRIORITY"
description: "Defines priority levels for a command queue."
kindex: D3D12_COMMAND_QUEUE_PRIORITY
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_command_queue_priority.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_COMMAND_QUEUE_PRIORITY


Defines priority levels for a command queue.



## Syntax

```cpp
typedef enum D3D12_COMMAND_QUEUE_PRIORITY
{
    D3D12_COMMAND_QUEUE_PRIORITY_NORMAL = 0,
    D3D12_COMMAND_QUEUE_PRIORITY_HIGH = 100,
    D3D12_COMMAND_QUEUE_PRIORITY_GLOBAL_REALTIME = 10000
} D3D12_COMMAND_QUEUE_PRIORITY
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_COMMAND_QUEUE_PRIORITY_NORMAL | Normal priority.  |
| D3D12_COMMAND_QUEUE_PRIORITY_HIGH | High priority.  |
| D3D12_COMMAND_QUEUE_PRIORITY_GLOBAL_REALTIME | Global realtime priority.  |

## Remarks

This enumeration is used by the <b>Priority</b> member of the
[D3D12_COMMAND_QUEUE_DESC](../structs/d3d12_command_queue_desc_public.md) structure.


An application must be sufficiently privileged in order to create a command queue that has global realtime priority. If the application is not sufficiently privileged or if neither the adapter or driver can provide the necessary preemption, then requests to create a global realtime priority queue fail; such a failure could be due to a lack of hardware support or due to conflicts with other command queue parameters. Requests to create a global realtime command queue won't silently downgrade the priority when it can't be supported; the request succeeds or fails as-is to indicate to the application whether or not the command queue is guaranteed to execute before any other queue.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
