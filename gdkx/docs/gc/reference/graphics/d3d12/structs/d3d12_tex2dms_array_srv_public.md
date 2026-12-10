---
author: sdgmiller
title: "D3D12_TEX2DMS_ARRAY_SRV"
description: "Describes the subresources from an array of multi sampled 2D textures to use in a shader-resource view."
kindex: D3D12_TEX2DMS_ARRAY_SRV
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_tex2dms_array_srv.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_TEX2DMS_ARRAY_SRV


Describes the subresources from an array of multi sampled 2D textures to use in a shader-resource view.



## Syntax

```cpp
typedef struct D3D12_TEX2DMS_ARRAY_SRV
{
    UINT FirstArraySlice;
    UINT ArraySize;
} D3D12_TEX2DMS_ARRAY_SRV
```

### Members
*FirstArraySlice*  
Type: UINT

The index of the first texture to use in an array of textures.


*ArraySize*  
Type: UINT

Number of textures to use.


## Remarks

This structure is one member of a shader-resource-view description, [D3D12_SHADER_RESOURCE_VIEW_DESC](./d3d12_shader_resource_view_desc_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

