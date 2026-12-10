---
author: sdgmiller
title: "D3D12_FEATURE_DATA_D3D12_OPTIONS2"
description: "Indicates the level of support that the adapter provides for depth-bounds tests and programmable sample positions."
kindex: D3D12_FEATURE_DATA_D3D12_OPTIONS2
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 67414882eaa5de6161aaffaacafbcf3ed4f52999
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_feature_data_d3d12_options2.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_FEATURE_DATA_D3D12_OPTIONS2


Indicates the level of support that the adapter provides for depth-bounds tests and programmable sample positions.



## Syntax

```cpp
typedef struct D3D12_FEATURE_DATA_D3D12_OPTIONS2
{
    BOOL DepthBoundsTestSupported;
    D3D12_PROGRAMMABLE_SAMPLE_POSITIONS_TIER ProgrammableSamplePositionsTier;
} D3D12_FEATURE_DATA_D3D12_OPTIONS2
```

### Members
*DepthBoundsTestSupported*  
Type: BOOL

[SAL](https://learn.microsoft.com/visualstudio/code-quality/annotating-structs-and-classes): <code>_Out_</code>

On return, contains true if depth-bounds tests are supported; otherwise, false.


*ProgrammableSamplePositionsTier*  
Type: D3D12_PROGRAMMABLE_SAMPLE_POSITIONS_TIER

[SAL](https://learn.microsoft.com/visualstudio/code-quality/annotating-structs-and-classes): <code>_Out_</code>

On return, contains a value that indicates the level of support offered for programmable sample positions.


## Remarks

Use this structure with [CheckFeatureSupport](../interfaces/id3d12device/methods/id3d12device_checkfeaturesupport_public.md) to determine the level of support offered for the optional Depth-bounds test and programmable sample positions features.

See the enumeration constant D3D12_FEATURE_D3D12_OPTIONS2 in the [D3D12_FEATURE](../enums/d3d12_feature_public.md) enumeration.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)



[D3D12_FEATURE](../enums/d3d12_feature_public.md)
