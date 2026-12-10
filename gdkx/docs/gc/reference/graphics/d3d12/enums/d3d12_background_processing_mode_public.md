---
author: sdgmiller
title: "D3D12_BACKGROUND_PROCESSING_MODE (Xbox Series consoles)"
description: "Defines constants that specify a level of dynamic optimization to apply to GPU work that's subsequently submitted."
kindex: D3D12_BACKGROUND_PROCESSING_MODE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_background_processing_mode.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_BACKGROUND_PROCESSING_MODE (Xbox Series consoles)  


Defines constants that specify a level of dynamic optimization to apply to GPU work that's subsequently submitted.



## Syntax

```cpp
typedef enum D3D12_BACKGROUND_PROCESSING_MODE
{
    D3D12_BACKGROUND_PROCESSING_MODE_ALLOWED = 0,
    D3D12_BACKGROUND_PROCESSING_MODE_ALLOW_INTRUSIVE_MEASUREMENTS = 0,
    D3D12_BACKGROUND_PROCESSING_MODE_DISABLE_BACKGROUND_WORK = 0,
    D3D12_BACKGROUND_PROCESSING_MODE_DISABLE_PROFILING_BY_SYSTEM = 0
} D3D12_BACKGROUND_PROCESSING_MODE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_BACKGROUND_PROCESSING_MODE_ALLOWED | The default setting. Specifies that the driver may instrument workloads, and dynamically recompile shaders, in a low overhead, non-intrusive manner that avoids glitching the foreground workload.  |
| D3D12_BACKGROUND_PROCESSING_MODE_ALLOW_INTRUSIVE_MEASUREMENTS | Specifies that the driver may instrument as aggressively as possible. The understanding is that causing glitches is fine while in this mode, because the current work is being submitted specifically to train the system.  |
| D3D12_BACKGROUND_PROCESSING_MODE_DISABLE_BACKGROUND_WORK | Specifies that background work should stop. This ensures that background shader recompilation won't consume CPU cycles. Available only in <b>Developer mode</b>.  |
| D3D12_BACKGROUND_PROCESSING_MODE_DISABLE_PROFILING_BY_SYSTEM | Specifies that all dynamic optimization should be disabled. For example, if you're doing an A/B performance comparison, then using this constant ensures that the driver doesn't change anything that might interfere with your results. Available only in <b>Developer mode</b>.  |

## Remarks

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

[Core enumerations](https://learn.microsoft.com/windows/win32/direct3d12/direct3d-12-enumerations)