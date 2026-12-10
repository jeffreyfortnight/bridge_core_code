---
author: sdgmiller
title: "D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE"
description: "Specifies the type of access that an application is given to the specified resource(s) at the transition into a render pass."
kindex: D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_render_pass_beginning_access_type.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE


Specifies the type of access that an application is given to the specified resource(s) at the transition into a render pass.



## Syntax

```cpp
typedef enum D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE
{
    D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_DISCARD = 0,
    D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_PRESERVE = 0,
    D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_CLEAR = 0,
    D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_NO_ACCESS = 0
} D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_DISCARD | Indicates that your application doesn't have any dependency on the prior contents of the resource(s). You also shouldn't have any expectations about those contents, because a display driver may return the previously-written contents, or it may return uninitialized data. You can be assured that reading from the resource(s) won't hang the GPU, even if you do get undefined data back. A read is defined as a traditional read from an unordered access view (UAV), a shader resource view (SRV), a constant buffer view (CBV), a vertex buffer view (VBV), an index buffer view (IBV), an IndirectArg binding/read, or a blend/depth-testing-induced read.  |
| D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_PRESERVE | Indicates that your application has a dependency on the prior contents of the resource(s), so the contents must be loaded from main memory.  |
| D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_CLEAR | Indicates that your application needs the resource(s) to be cleared to a specific value (a value that your application specifies). This clear occurs whether or not you interact with the resource(s) during the render pass. You specify the clear value at [BeginRenderPass](../interfaces/id3d12graphicscommandlist4/methods/id3d12graphicscommandlist4_beginrenderpass_public.md) time, in the <b>Clear</b> member of your [D3D12_RENDER_PASS_BEGINNING_ACCESS](../structs/d3d12_render_pass_beginning_access_public.md) structure.  |
| D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_NO_ACCESS | Indicates that your application will neither read from nor write  to the resource(s) during the render pass. You would most likely use this value to indicate that you won't be accessing the depth/stencil plane for a depth/stencil view (DSV). You must pair this value with [D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_NO_ACCESS](./d3d12_render_pass_ending_access_type_public.md) in the corresponding [D3D12_RENDER_PASS_ENDING_ACCESS](../structs/d3d12_render_pass_ending_access_public.md) structure.  |

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Rendering](https://learn.microsoft.com/windows/desktop/direct3d12/rendering)

