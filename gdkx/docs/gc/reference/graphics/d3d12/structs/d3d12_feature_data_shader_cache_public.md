---
author: sdgmiller
title: "D3D12_FEATURE_DATA_SHADER_CACHE"
description: "Describes the level of shader caching supported in the current graphics driver. (D3D12_FEATURE_DATA_SHADER_CACHE)"
kindex: D3D12_FEATURE_DATA_SHADER_CACHE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 67414882eaa5de6161aaffaacafbcf3ed4f52999
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_feature_data_shader_cache.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_FEATURE_DATA_SHADER_CACHE


Describes the level of shader caching supported in the current graphics driver.



## Syntax

```cpp
typedef struct D3D12_FEATURE_DATA_SHADER_CACHE
{
    D3D12_SHADER_CACHE_SUPPORT_FLAGS SupportFlags;
} D3D12_FEATURE_DATA_SHADER_CACHE
```

### Members
*SupportFlags*  
Type: D3D12_SHADER_CACHE_SUPPORT_FLAGS

[SAL](https://learn.microsoft.com/visualstudio/code-quality/annotating-structs-and-classes): <code>_Out_</code>

Indicates the level of caching supported.


## Remarks

Use this structure with [CheckFeatureSupport](../interfaces/id3d12device/methods/id3d12device_checkfeaturesupport_public.md) to determine the level of support offered for the optional shader-caching features.

See the enumeration constant D3D12_FEATURE_SHADER_CACHE in the [D3D12_FEATURE](../enums/d3d12_feature_public.md) enumeration.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)



[D3D12_FEATURE](../enums/d3d12_feature_public.md)
