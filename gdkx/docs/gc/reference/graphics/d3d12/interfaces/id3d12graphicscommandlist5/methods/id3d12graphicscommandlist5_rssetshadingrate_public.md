---
author: sdgmiller
title: "RSSetShadingRate (Xbox Series consoles)"
description: "The ID3D12GraphicsCommandList5::RSSetShadingRate method (d3d12.h) sets the base shading rate, and combiners, for variable-rate shading (VRS)."
kindex: ID3D12GraphicsCommandList5::RSSetShadingRate
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 67414882eaa5de6161aaffaacafbcf3ed4f52999
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12graphicscommandlist5-rssetshadingrate.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12GraphicsCommandList5::RSSetShadingRate (Xbox Series consoles)  


Sets the base shading rate, and combiners, for variable-rate shading (VRS). For more info, see [Variable-rate shading (VRS)](https://learn.microsoft.com/windows/desktop/direct3d12/vrs).


## Syntax

```cpp
void RSSetShadingRate(
    D3D12_SHADING_RATE baseShadingRate,
    const D3D12_SHADING_RATE_COMBINER  combiners
)
```

### Parameters
*baseShadingRate*  
Type: D3D12_SHADING_RATE

A constant from the [D3D12_SHADING_RATE](../../../enums/d3d12_shading_rate_public.md) enumeration describing the base shading rate to set.


*combiners*  
Type: const D3D12_SHADING_RATE_COMBINER *

An optional pointer to a constant array of [**D3D12_SHADING_RATE_COMBINER**](../../../enums/d3d12_shading_rate_combiner_public.md) containing the shading rate combiners to set. The count of [**D3D12_SHADING_RATE_COMBINER**](../../../enums/d3d12_shading_rate_combiner_public.md) elements in the array must be equal to the constant [**D3D12_RS_SET_SHADING_RATE_COMBINER_COUNT**](https://learn.microsoft.com/windows/win32/direct3d12/constants), which is equal to **2**.

Because per-primitive and screen-space image-based VRS isn't supported on Tier1 [Variable-rate shading (VRS)](https://learn.microsoft.com/windows/win32/direct3d12/vrs), for these values to be meaningful, the adapter requires Tier2 VRS support. See [**D3D12_FEATURE_DATA_D3D12_OPTIONS6**](../../../structs/d3d12_feature_data_d3d12_options6_public.md) and [**D3D12_VARIABLE_SHADING_RATE_TIER**](../../../enums/d3d12_variable_shading_rate_tier_public.md).

A **NULL** pointer is equivalent to the default shading combiners, which are both [**D3D12_SHADING_RATE_COMBINER_PASSTHROUGH**](../../../enums/d3d12_shading_rate_combiner_public.md).

The algorithm for final shading-rate is determined by the following.

```cpp
postRasterizerRate = ApplyCombiner(Combiners[0], CommandListShadingRate, Primitive->PrimitiveSpecifiedShadingRate);
finalRate = ApplyCombiner(Combiners[1], postRasterizerRate, ScreenSpaceImage[xy]);
```

where `ApplyCombiner` is

```cpp
UINT ApplyCombiner(D3D12_SHADING_RATE_COMBINER combiner, UINT a, UINT b)
{
MaxShadingRate = options6.AdditionalShadingRatesSupported ? 4 : 2;
switch (combiner)
{
case D3D12_SHADING_RATE_COMBINER_PASSTHROUGH: // default
return a;
case D3D12_SHADING_RATE_COMBINER_OVERRIDE:
return b;
case D3D12_SHADING_RATE_COMBINER_MAX:
return max(a, b);
case D3D12_SHADING_RATE_COMBINER_MIN:
return min(a, b);
case D3D12_SHADING_RATE_COMBINER_SUM:
return min(MaxShadingRate, a + b);
case default:
return a;
}
}
```


### Return value
Type: void

None.

## Remarks

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

[Variable-rate shading (VRS)](https://learn.microsoft.com/windows/desktop/direct3d12/vrs)
