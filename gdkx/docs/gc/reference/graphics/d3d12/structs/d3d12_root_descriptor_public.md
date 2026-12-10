---
author: sdgmiller
title: "D3D12_ROOT_DESCRIPTOR"
description: "Describes descriptors inline in the root signature version 1.0 that appear in shaders."
kindex: D3D12_ROOT_DESCRIPTOR
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 594ac4a3d4c45a65806d413de4da843475493bea
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_root_descriptor.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_ROOT_DESCRIPTOR


Describes descriptors inline in the root signature version 1.0 that appear in shaders.



## Syntax

```cpp
typedef struct D3D12_ROOT_DESCRIPTOR
{
    UINT ShaderRegister;
    UINT RegisterSpace;
} D3D12_ROOT_DESCRIPTOR
```

### Members
*ShaderRegister*  
Type: UINT

The shader register.


*RegisterSpace*  
Type: UINT

The register space.


## Remarks

<b>D3D12_ROOT_DESCRIPTOR</b> is the data type of the <b>Descriptor</b> member of [D3D12_ROOT_PARAMETER](./d3d12_root_parameter_public.md).
Use a <b>D3D12_ROOT_DESCRIPTOR</b> when you set <b>D3D12_ROOT_PARAMETER</b>'s <b>ParameterType</b> field to the D3D12_ROOT_PARAMETER_TYPE_CBV, D3D12_ROOT_PARAMETER_TYPE_SRV, or D3D12_ROOT_PARAMETER_TYPE_UAV members of [D3D12_ROOT_PARAMETER_TYPE](../enums/d3d12_root_parameter_type_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_ROOT_DESCRIPTOR](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-root-descriptor)



[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)



[D3D12_ROOT_DESCRIPTOR1](./d3d12_root_descriptor1_public.md)



[Using descriptors directly in the root signature](https://learn.microsoft.com/windows/desktop/direct3d12/using-descriptors-directly-in-the-root-signature)

