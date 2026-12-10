---
author: sdgmiller
title: "D3D12_BUFFER_RTV"
description: "Describes the elements in a buffer resource to use in a render-target view."
kindex: D3D12_BUFFER_RTV
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: e4aa3d378eeb742f6508ba859cb9c086fef257b1
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_buffer_rtv.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_BUFFER_RTV


Describes the elements in a buffer resource to use in a render-target view.



## Syntax

```cpp
typedef struct D3D12_BUFFER_RTV
{
    UINT64 FirstElement;
    UINT NumElements;
} D3D12_BUFFER_RTV
```

### Members
*FirstElement*  
Type: UINT64

Number of elements between the beginning of the buffer and the first element to access.


*NumElements*  
Type: UINT

The total number of elements in the view.


## Remarks

Use this structure with a [D3D12_RENDER_TARGET_VIEW_DESC](./d3d12_render_target_view_desc_public.md) structure to view the resource as a buffer.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

