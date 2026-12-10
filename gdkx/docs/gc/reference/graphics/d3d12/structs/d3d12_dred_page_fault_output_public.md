---
author: sdgmiller
title: "D3D12_DRED_PAGE_FAULT_OUTPUT"
description: "Describes allocation data related to a GPU page fault on a given virtual address (VA)."
kindex: D3D12_DRED_PAGE_FAULT_OUTPUT
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8f2547f96c61b4c1950a8bcfe2bc98739dc6f3b3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_dred_page_fault_output.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_DRED_PAGE_FAULT_OUTPUT


Describes allocation data related to a GPU page fault on a given virtual address (VA). Contains the VA of a GPU page fault, together with a list of matching allocation nodes for active objects, and a list of allocation nodes for recently deleted objects.



## Syntax

```cpp
typedef struct D3D12_DRED_PAGE_FAULT_OUTPUT
{
    D3D12_GPU_VIRTUAL_ADDRESS PageFaultVA;
    const D3D12_DRED_ALLOCATION_NODE  pHeadExistingAllocationNode;
    const D3D12_DRED_ALLOCATION_NODE  pHeadRecentFreedAllocationNode;
} D3D12_DRED_PAGE_FAULT_OUTPUT
```

### Members
*PageFaultVA*  
Type: D3D12_GPU_VIRTUAL_ADDRESS

A [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12_gpu_virtual_address) containing the GPU virtual address (VA) of the faulting operation if device removal was due to a GPU page fault.


*pHeadExistingAllocationNode*  
Type: const D3D12_DRED_ALLOCATION_NODE *

A pointer to a constant [D3D12_DRED_ALLOCATION_NODE](./d3d12_dred_allocation_node_public.md) object representing the head of a linked list of allocation nodes for active allocated runtime objects with virtual address (VA) ranges that match the faulting VA (`PageFaultVA`). Has a value of `nullptr` if the list is empty.


*pHeadRecentFreedAllocationNode*  
Type: const D3D12_DRED_ALLOCATION_NODE *

A pointer to a constant [D3D12_DRED_ALLOCATION_NODE](./d3d12_dred_allocation_node_public.md) object representing the head of a linked list of allocation nodes for recently freed runtime objects with virtual address (VA) ranges that match the faulting VA (`PageFaultVA`). Has a value of `nullptr` if the list is empty.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

* [Core structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)
* [Use DRED to diagnose GPU faults](https://learn.microsoft.com/windows/desktop/direct3d12/use-dred)

