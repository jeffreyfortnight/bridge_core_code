---
author: sdgmiller
title: "D3D12_AUTO_BREADCRUMB_NODE"
description: "Represents Device Removed Extended Data (DRED) auto-breadcrumb data as a node in a linked list."
kindex: D3D12_AUTO_BREADCRUMB_NODE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8f2547f96c61b4c1950a8bcfe2bc98739dc6f3b3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_auto_breadcrumb_node.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_AUTO_BREADCRUMB_NODE


Represents Device Removed Extended Data (DRED) auto-breadcrumb data as a node in a linked list. Each **D3D12_AUTO_BREADCRUMB_NODE** object is singly linked to the next via its `pNext` member; except for the last node in the list, which has its `pNext` set to `nullptr`.

The Direct3D 12 runtime creates one of these for each graphics command list, and tracks them in the command allocator associated with the list. When a command list is executed, the command queue information is set. After device removal is detected, the Direct3D 12 runtime links together the auto-breadcrumb nodes for any GPU work that is still outstanding.



## Syntax

```cpp
typedef struct D3D12_AUTO_BREADCRUMB_NODE
{
    const char  pCommandListDebugNameA;
    const wchar_t  pCommandListDebugNameW;
    const char  pCommandQueueDebugNameA;
    const wchar_t  pCommandQueueDebugNameW;
    ID3D12GraphicsCommandList  pCommandList;
    ID3D12CommandQueue  pCommandQueue;
    UINT32 BreadcrumbCount;
    UINT32  pLastBreadcrumbValue;
    D3D12_AUTO_BREADCRUMB_OP  pCommandHistory;
    struct D3D12_AUTO_BREADCRUMB_NODE  pNext;
} D3D12_AUTO_BREADCRUMB_NODE
```

### Members
*pCommandListDebugNameA*  
Type: const char *

A pointer to the ANSI debug name of the outstanding command list (if any).


*pCommandListDebugNameW*  
Type: const wchar_t *

A pointer to the wide debug name of the outstanding command list (if any).


*pCommandQueueDebugNameA*  
Type: const char *

A pointer to the ANSI debug name of the outstanding command queue (if any).


*pCommandQueueDebugNameW*  
Type: const wchar_t *

A pointer to the wide debug name of the outstanding command queue (if any).


*pCommandList*  
Type: ID3D12GraphicsCommandList *

A pointer to the [ID3D12GraphicsCommandList interface](../../d3d12_xs/interfaces/ID3D12GraphicsCommandList/id3d12graphicscommandlist_xs.md) representing the outstanding command list at the time of execution.


*pCommandQueue*  
Type: ID3D12CommandQueue *

A pointer to the [ID3D12CommandQueue interface](../../d3d12_xs/interfaces/ID3D12CommandQueue/id3d12commandqueue_xs.md) representing the outstanding command queue.


*BreadcrumbCount*  
Type: UINT32

A **UINT32** containing the count of [D3D12_AUTO_BREADCRUMB_OP](../enums/d3d12_auto_breadcrumb_op_public.md) values in the array pointed to by `pCommandHistory`.


*pLastBreadcrumbValue*  
Type: UINT32 *

A pointer to a constant **UINT32** containing the index (within the array pointed to by `pCommandHistory`) of the last render/compute operation that was completed by the GPU while executing the associated command list.


*pCommandHistory*  
Type: D3D12_AUTO_BREADCRUMB_OP *

A pointer to a constant array of [D3D12_AUTO_BREADCRUMB_OP](../enums/d3d12_auto_breadcrumb_op_public.md) values representing all of the render/compute operations recorded into the associated command list.


*pNext*  
Type: struct D3D12_AUTO_BREADCRUMB_NODE *

A pointer to a constant **D3D12_AUTO_BREADCRUMB_NODE** representing the next auto-breadcrumb node in the list, or `nullptr` if this is the last node.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

* [Core structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)
* [Use DRED to diagnose GPU faults](https://learn.microsoft.com/windows/desktop/direct3d12/use-dred)
