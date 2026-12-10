---
author: sdgmiller
title: "OMSetBlendFactor"
description: "Sets the blend factor that modulate values for a pixel shader, render target, or both."
kindex: ID3D12GraphicsCommandList::OMSetBlendFactor
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12graphicscommandlist-omsetblendfactor.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12GraphicsCommandList::OMSetBlendFactor


Sets the blend factor that modulate values for a pixel shader, render target, or both.


## Syntax

```cpp
void OMSetBlendFactor(
    const FLOAT  BlendFactor
)
```

### Parameters
*BlendFactor [in, optional]*  
Type: const FLOAT *

Array of blend factors, one for each RGBA component.


### Return value
Type: void

None.

## Remarks

If you created the blend-state object with [D3D12_BLEND_BLEND_FACTOR](../../../enums/d3d12_blend_public.md) or **D3D12_BLEND_INV_BLEND_FACTOR**, then the blending stage uses the non-NULL array of blend factors. Otherwise,the blending stage doesn't use the non-NULL array of blend factors; the runtime stores the blend factors.

If you pass NULL, then the runtime uses or stores a blend factor equal to `{ 1, 1, 1, 1 }`.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12GraphicsCommandList](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12GraphicsCommandList/id3d12graphicscommandlist_xs.md)

