---
author: sdgmiller
title: "D3D12_RENDER_PASS_ENDING_ACCESS_TYPE"
description: "Specifies the type of access that an application is given to the specified resource(s) at the transition out of a render pass."
kindex: D3D12_RENDER_PASS_ENDING_ACCESS_TYPE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_render_pass_ending_access_type.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RENDER_PASS_ENDING_ACCESS_TYPE


Specifies the type of access that an application is given to the specified resource(s) at the transition out of a render pass.



## Syntax

```cpp
typedef enum D3D12_RENDER_PASS_ENDING_ACCESS_TYPE
{
    D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_DISCARD = 0,
    D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_PRESERVE = 0,
    D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_RESOLVE = 0,
    D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_NO_ACCESS = 0
} D3D12_RENDER_PASS_ENDING_ACCESS_TYPE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_DISCARD | Indicates that your application won't have any future dependency on any data that you wrote to the resource(s) during this render pass. For example, a depth buffer that won't be textured from before it's written to again.  |
| D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_PRESERVE | Indicates that your application will have a dependency on the written contents of the resource(s) in the future, and so they must be preserved.  |
| D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_RESOLVE | Indicates that the resource(s)â€”for example, a multi-sample anti-aliasing (MSAA) surfaceâ€”should be directly resolved to a separate resource at the conclusion of the render pass. For a tile-based deferred renderer, this should ideally happen while the MSAA contents are still in the tile cache. You should ensure that the resolve destination is in the [D3D12_RESOURCE_STATE_RESOLVE_DEST](../../d3d12_x/enums/d3d12_resource_states.md) resource state when the render pass ends. The resolve source is left in its initial resource state at the time the render pass ends.  A resolve operation submitted by a render pass doesn't implicitly change the state of any resource.  |
| D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_NO_ACCESS | Indicates that your application will neither read from nor write  to the resource(s) during the render pass. You would most likely use this value to indicate that you won't be accessing the depth/stencil plane for a depth/stencil view (DSV). You must pair this value with [D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_NO_ACCESS](./d3d12_render_pass_beginning_access_type_public.md) in the corresponding [D3D12_RENDER_PASS_BEGINNING_ACCESS](../structs/d3d12_render_pass_beginning_access_public.md) structure.  |

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Rendering](https://learn.microsoft.com/windows/desktop/direct3d12/rendering)

