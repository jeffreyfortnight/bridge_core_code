---
author: sdgmiller
title: "D3D12_BLEND"
description: "Specifies blend factors, which modulate values for the pixel shader and render target."
kindex: D3D12_BLEND
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 83a5e1477f7ac288683d2246557e0598a167b447
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_blend.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_BLEND


Specifies blend factors, which modulate values for the pixel shader and render target.



## Syntax

```cpp
typedef enum D3D12_BLEND
{
    D3D12_BLEND_ZERO = 1,
    D3D12_BLEND_ONE = 2,
    D3D12_BLEND_SRC_COLOR = 3,
    D3D12_BLEND_INV_SRC_COLOR = 4,
    D3D12_BLEND_SRC_ALPHA = 5,
    D3D12_BLEND_INV_SRC_ALPHA = 6,
    D3D12_BLEND_DEST_ALPHA = 7,
    D3D12_BLEND_INV_DEST_ALPHA = 8,
    D3D12_BLEND_DEST_COLOR = 9,
    D3D12_BLEND_INV_DEST_COLOR = 10,
    D3D12_BLEND_SRC_ALPHA_SAT = 11,
    D3D12_BLEND_BLEND_FACTOR = 14,
    D3D12_BLEND_INV_BLEND_FACTOR = 15,
    D3D12_BLEND_SRC1_COLOR = 16,
    D3D12_BLEND_INV_SRC1_COLOR = 17,
    D3D12_BLEND_SRC1_ALPHA = 18,
    D3D12_BLEND_INV_SRC1_ALPHA = 19,
    D3D12_BLEND_ALPHA_FACTOR = 20,
    D3D12_BLEND_INV_ALPHA_FACTOR = 21
} D3D12_BLEND
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_BLEND_ZERO | The blend factor is (0, 0, 0, 0). No pre-blend operation.  |
| D3D12_BLEND_ONE | The blend factor is (1, 1, 1, 1). No pre-blend operation.  |
| D3D12_BLEND_SRC_COLOR | The blend factor is (Râ‚›, Gâ‚›, Bâ‚›, Aâ‚›), that is color data (RGB) from a pixel shader. No pre-blend operation.  |
| D3D12_BLEND_INV_SRC_COLOR | The blend factor is (1 - Râ‚›, 1 - Gâ‚›, 1 - Bâ‚›, 1 - Aâ‚›), that is color data (RGB) from a pixel shader. The pre-blend operation inverts the data, generating 1 - RGB.  |
| D3D12_BLEND_SRC_ALPHA | The blend factor is (Aâ‚›, Aâ‚›, Aâ‚›, Aâ‚›), that is alpha data (A) from a pixel shader. No pre-blend operation.  |
| D3D12_BLEND_INV_SRC_ALPHA | The blend factor is ( 1 - Aâ‚›, 1 - Aâ‚›, 1 - Aâ‚›, 1 - Aâ‚›), that is alpha data (A) from a pixel shader. The pre-blend operation inverts the data, generating 1 - A.  |
| D3D12_BLEND_DEST_ALPHA | The blend factor is (A<sub>d</sub> A<sub>d</sub> A<sub>d</sub> A<sub>d</sub>), that is alpha data from a render target. No pre-blend operation.  |
| D3D12_BLEND_INV_DEST_ALPHA | The blend factor is (1 - A<sub>d</sub> 1 - A<sub>d</sub> 1 - A<sub>d</sub> 1 - A<sub>d</sub>), that is alpha data from a render target. The pre-blend operation inverts the data, generating 1 - A.  |
| D3D12_BLEND_DEST_COLOR | The blend factor is (R<sub>d</sub>, G<sub>d</sub>, B<sub>d</sub>, A<sub>d</sub>), that is color data from a render target. No pre-blend operation.  |
| D3D12_BLEND_INV_DEST_COLOR | The blend factor is (1 - R<sub>d</sub>, 1 - G<sub>d</sub>, 1 - B<sub>d</sub>, 1 - A<sub>d</sub>), that is color data from a render target. The pre-blend operation inverts the data, generating 1 - RGB.  |
| D3D12_BLEND_SRC_ALPHA_SAT | The blend factor is (f, f, f, 1); where f = min(Aâ‚›, 1 - A<sub>d</sub>). The pre-blend operation clamps the data to 1 or less.  |
| D3D12_BLEND_BLEND_FACTOR | The blend factor is the blend factor set with [ID3D12GraphicsCommandList::OMSetBlendFactor](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_omsetblendfactor_public.md). No pre-blend operation.  |
| D3D12_BLEND_INV_BLEND_FACTOR | The blend factor is the blend factor set with [ID3D12GraphicsCommandList::OMSetBlendFactor](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_omsetblendfactor_public.md). The pre-blend operation inverts the blend factor, generating 1 - blend_factor.  |
| D3D12_BLEND_SRC1_COLOR | The blend factor is data sources both as color data output by a pixel shader. There is no pre-blend operation. This blend factor supports dual-source color blending.  |
| D3D12_BLEND_INV_SRC1_COLOR | The blend factor is data sources both as color data output by a pixel shader. The pre-blend operation inverts the data, generating 1 - RGB. This blend factor supports dual-source color blending.  |
| D3D12_BLEND_SRC1_ALPHA | The blend factor is data sources as alpha data output by a pixel shader. There is no pre-blend operation. This blend factor supports dual-source color blending.  |
| D3D12_BLEND_INV_SRC1_ALPHA | The blend factor is data sources as alpha data output by a pixel shader. The pre-blend operation inverts the data, generating 1 - A. This blend factor supports dual-source color blending.  |
| D3D12_BLEND_ALPHA_FACTOR | The blend factor is (A, A, A, A), where the constant, A, is taken from the blend factor set with [OMSetBlendFactor](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_omsetblendfactor_public.md).  To successfully use this constant on a target machine, the [D3D12_FEATURE_DATA_D3D12_OPTIONS13](../structs/d3d12_feature_data_d3d12_options13_public.md) returned from [capability querying](https://learn.microsoft.com/windows/win32/direct3d12/capability-querying) must have its *AlphaBlendFactorSupported* set to `TRUE`.  |
| D3D12_BLEND_INV_ALPHA_FACTOR | The blend factor is (1 - A, 1 - A, 1 - A, 1 - A), where the constant, A, is taken from the blend factor set with [OMSetBlendFactor](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_omsetblendfactor_public.md).  To successfully use this constant on a target machine, the [D3D12_FEATURE_DATA_D3D12_OPTIONS13](../structs/d3d12_feature_data_d3d12_options13_public.md) returned from [capability querying](https://learn.microsoft.com/windows/win32/direct3d12/capability-querying) must have its *AlphaBlendFactorSupported* set to `TRUE`.  |

## Remarks

Source and destination blend operations are specified in a [D3D12_RENDER_TARGET_BLEND_DESC](../structs/d3d12_render_target_blend_desc_public.md) structure.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
