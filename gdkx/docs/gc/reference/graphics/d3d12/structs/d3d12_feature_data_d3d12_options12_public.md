---
author: sdgmiller
title: "D3D12_FEATURE_DATA_D3D12_OPTIONS12"
description: "Indicates whether or not Enhanced Barriers are supported."
kindex: D3D12_FEATURE_DATA_D3D12_OPTIONS12
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 9c22aebb05e071adc7efd0a3a715b0f9ef04588f
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_feature_data_d3d12_options12.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_FEATURE_DATA_D3D12_OPTIONS12


Indicates whether or not Enhanced Barriers are supported.



## Syntax

```cpp
typedef struct D3D12_FEATURE_DATA_D3D12_OPTIONS12
{
    D3D12_TRI_STATE MSPrimitivesPipelineStatisticIncludesCulledPrimitives;
    BOOL EnhancedBarriersSupported;
    BOOL RelaxedFormatCastingSupported;
} D3D12_FEATURE_DATA_D3D12_OPTIONS12
```

### Members
*MSPrimitivesPipelineStatisticIncludesCulledPrimitives*  
Type: D3D12_TRI_STATE

State representing if this feature is supported or not.


*EnhancedBarriersSupported*  
Type: BOOL

Indicates whether or not Enhanced Barriers are supported. `true` if supported, otherwise `false`.

Enhanced Barriers is not currently a hardware or driver requirement. So before using command list Barrier APIs, or resource creation APIs using the *InitialLayout* parameter, you must check for optional driver support via *EnhancedBarriersSupported*.

Requires the DirectX 12 Agility SDK 1.7 or later; otherwise, the value is always `FALSE`.


*RelaxedFormatCastingSupported*  
Type: BOOL

Technically used to indicate support for the functionality that enables integer aliasing.

Requires the DirectX 12 Agility SDK 1.7 or later; otherwise, the value is always `FALSE`.


## Remarks

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also