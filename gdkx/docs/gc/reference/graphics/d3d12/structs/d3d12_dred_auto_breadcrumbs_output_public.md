---
author: sdgmiller
title: "D3D12_DRED_AUTO_BREADCRUMBS_OUTPUT"
description: "Contains a pointer to the head of a linked list of D3D12_AUTO_BREADCRUMB_NODE objects."
kindex: D3D12_DRED_AUTO_BREADCRUMBS_OUTPUT
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8f2547f96c61b4c1950a8bcfe2bc98739dc6f3b3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_dred_auto_breadcrumbs_output.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_DRED_AUTO_BREADCRUMBS_OUTPUT


Contains a pointer to the head of a linked list of [D3D12_AUTO_BREADCRUMB_NODE](./d3d12_auto_breadcrumb_node_public.md) objects. The list represents the auto-breadcrumb state prior to device removal.



## Syntax

```cpp
typedef struct D3D12_DRED_AUTO_BREADCRUMBS_OUTPUT
{
    const D3D12_AUTO_BREADCRUMB_NODE  pHeadAutoBreadcrumbNode;
} D3D12_DRED_AUTO_BREADCRUMBS_OUTPUT
```

### Members
*pHeadAutoBreadcrumbNode*  
Type: const D3D12_AUTO_BREADCRUMB_NODE *

A pointer to a constant [D3D12_AUTO_BREADCRUMB_NODE](./d3d12_auto_breadcrumb_node_public.md) object representing the head of a linked list of auto-breadcrumb nodes, or `nullptr` if the list is empty.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

* [Core structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)
* [Use DRED to diagnose GPU faults](https://learn.microsoft.com/windows/desktop/direct3d12/use-dred)

