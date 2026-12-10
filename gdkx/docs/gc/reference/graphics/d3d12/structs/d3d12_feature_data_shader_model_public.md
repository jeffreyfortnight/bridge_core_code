---
author: sdgmiller
title: "D3D12_FEATURE_DATA_SHADER_MODEL"
description: "Contains the supported shader model."
kindex: D3D12_FEATURE_DATA_SHADER_MODEL
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 00c2f6738ef50d937fc6443520a11258a1cfa929
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_feature_data_shader_model.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_FEATURE_DATA_SHADER_MODEL


Contains the supported shader model.



## Syntax

```cpp
typedef struct D3D12_FEATURE_DATA_SHADER_MODEL
{
    D3D_SHADER_MODEL HighestShaderModel;
} D3D12_FEATURE_DATA_SHADER_MODEL
```

### Members
*HighestShaderModel*  
Type: D3D_SHADER_MODEL

Specifies one member of [D3D_SHADER_MODEL](../enums/d3d_shader_model_public.md) that indicates the maximum supported shader model.


## Remarks

Refer to the enumeration constant *D3D12_FEATURE_SHADER_MODEL* in the [D3D12_FEATURE](../enums/d3d12_feature_public.md).

When used with the [ID3D12Device::CheckFeatureSupport](../interfaces/id3d12device/methods/id3d12device_checkfeaturesupport_public.md) function, before calling the function initialize the *HighestShaderModel* field to the highest shader model that your application understands. After the function completes successfully, the *HighestShaderModel* field contains the highest shader model that is both supported by the device and no higher than the shader model passed in.

> **Note:**  
> **ID3D12Device::CheckFeatureSupport** returns **E_INVALIDARG** if *HighestShaderModel* isn't known by the current runtime. For that reason, we recommend that you call this in a loop with decreasing shader models to determine the highest supported shader model. Alternatively, use the caps checking helper to simplify this; see the blog post [Introducing a New API for Checking Feature Support in Direct3D 12](https://devblogs.microsoft.com/directx/introducing-a-new-api-for-checking-feature-support-in-direct3d-12/).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

* [Core structures](https://learn.microsoft.com/windows/win32/direct3d12/direct3d-12-structures)
* [D3D12_FEATURE](../enums/d3d12_feature_public.md)
