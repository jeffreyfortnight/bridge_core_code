---
author: sdgmiller
title: "D3D12_RENDER_PASS_FLAGS (Xbox Series consoles)"
description: "Specifies the nature of the render pass; for example, whether it is a suspending or a resuming render pass."
kindex: D3D12_RENDER_PASS_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_render_pass_flags.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RENDER_PASS_FLAGS (Xbox Series consoles)  


Specifies the nature of the render pass; for example, whether it is a suspending or a resuming render pass.



## Syntax

```cpp
typedef enum D3D12_RENDER_PASS_FLAGS
{
    D3D12_RENDER_PASS_FLAG_NONE = 0,
    D3D12_RENDER_PASS_FLAG_ALLOW_UAV_WRITES = 1,
    D3D12_RENDER_PASS_FLAG_SUSPENDING_PASS = 2,
    D3D12_RENDER_PASS_FLAG_RESUMING_PASS = 4
} D3D12_RENDER_PASS_FLAGS
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_RENDER_PASS_FLAG_NONE | Indicates that the render pass has no special requirements.  |
| D3D12_RENDER_PASS_FLAG_ALLOW_UAV_WRITES | Indicates that writes to unordered access view(s) should be allowed during the render pass.  |
| D3D12_RENDER_PASS_FLAG_SUSPENDING_PASS | Indicates that this is a suspending render pass.  |
| D3D12_RENDER_PASS_FLAG_RESUMING_PASS | Indicates that this is a resuming render pass.  |

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

[Rendering](https://learn.microsoft.com/windows/desktop/direct3d12/rendering)