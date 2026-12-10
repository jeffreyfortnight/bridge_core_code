---
author: sdgmiller
title: "D3D12_DRED_ALLOCATION_NODE"
description: "Describes, as a node in a linked list, data about an allocation tracked by Device Removed Extended Data (DRED)."
kindex: D3D12_DRED_ALLOCATION_NODE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8f2547f96c61b4c1950a8bcfe2bc98739dc6f3b3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_dred_allocation_node.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_DRED_ALLOCATION_NODE


Describes, as a node in a linked list, data about an allocation tracked by Device Removed Extended Data (DRED). This data includes the GPU VA allocation ranges, and an associated runtime object debug name and type. Each **D3D12_DRED_ALLOCATION_NODE** object is singly linked to the next via its `pNext` member; except for the last node in the list, which has its `pNext` set to `nullptr`. A linked list structure is necessary because a runtime object can share allocation ranges with other objects.

If device removal is caused by a GPU page fault&mdash;and DRED page fault reporting is enabled&mdash;then DRED builds a list of D3D12_DRED_ALLOCATION_NODE structs that includes all matching allocation nodes for active and recently-freed runtime objects.



## Syntax

```cpp
typedef struct D3D12_DRED_ALLOCATION_NODE
{
    const char  ObjectNameA;
    const wchar_t  ObjectNameW;
    D3D12_DRED_ALLOCATION_TYPE AllocationType;
    const struct D3D12_DRED_ALLOCATION_NODE  pNext;
} D3D12_DRED_ALLOCATION_NODE
```

### Members
*ObjectNameA*  
Type: const char *

A pointer to the ANSI debug name of the allocated runtime object.


*ObjectNameW*  
Type: const wchar_t *

A pointer to the wide debug name of the allocated runtime object.


*AllocationType*  
Type: D3D12_DRED_ALLOCATION_TYPE

A [D3D12_DRED_ALLOCATION_TYPE](../enums/d3d12_dred_allocation_type_public.md) value representing the runtime object's allocation type.


*pNext*  
Type: const struct D3D12_DRED_ALLOCATION_NODE *

A pointer to a constant **D3D12_DRED_ALLOCATION_NODE** representing the next allocation node in the list, or `nullptr` if this is the last node.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

* [Core structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)
* [Use DRED to diagnose GPU faults](https://learn.microsoft.com/windows/desktop/direct3d12/use-dred)
