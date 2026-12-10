---
author: sdgmiller
title: "D3D12_FEATURE_DATA_D3D12_OPTIONS13"
description: "Indicates wether a collection of smaller API features are supported."
kindex: D3D12_FEATURE_DATA_D3D12_OPTIONS13
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 9c22aebb05e071adc7efd0a3a715b0f9ef04588f
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_feature_data_d3d12_options13.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_FEATURE_DATA_D3D12_OPTIONS13




## Syntax

```cpp
typedef struct D3D12_FEATURE_DATA_D3D12_OPTIONS13
{
    BOOL UnrestrictedBufferTextureCopyPitchSupported;
    BOOL UnrestrictedVertexElementAlignmentSupported;
    BOOL InvertedViewportHeightFlipsYSupported;
    BOOL InvertedViewportDepthFlipsZSupported;
    BOOL TextureCopyBetweenDimensionsSupported;
    BOOL AlphaBlendFactorSupported;
} D3D12_FEATURE_DATA_D3D12_OPTIONS13
```

### Members
*UnrestrictedBufferTextureCopyPitchSupported*  
Type: BOOL



*UnrestrictedVertexElementAlignmentSupported*  
Type: BOOL



*InvertedViewportHeightFlipsYSupported*  
Type: BOOL



*InvertedViewportDepthFlipsZSupported*  
Type: BOOL



*TextureCopyBetweenDimensionsSupported*  
Type: BOOL



*AlphaBlendFactorSupported*  
Type: BOOL



## Remarks

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also