---
author: sdgmiller
title: "D3D12_TEX2DMS_SRV"
description: "Describes the subresources from a multi sampled 2D texture to use in a shader-resource view."
kindex: D3D12_TEX2DMS_SRV
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_tex2dms_srv.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_TEX2DMS_SRV


Describes the subresources from a multi sampled 2D texture to use in a shader-resource view.



## Syntax

```cpp
typedef struct D3D12_TEX2DMS_SRV
{
    UINT UnusedField_NothingToDefine;
} D3D12_TEX2DMS_SRV
```

### Members
*UnusedField_NothingToDefine*  
Type: UINT

Integer of any value. See remarks.


## Remarks

This structure is a member of the [D3D12_SHADER_RESOURCE_VIEW_DESC](./d3d12_shader_resource_view_desc_public.md) structure.

Since a multi sampled 2D texture contains a single subresource, there is actually nothing to specify in <b>D3D12_TEX2DMS_SRV</b>. Consequently, <b>UnusedField_NothingToDefine</b> is included so that this structure will compile in C.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

