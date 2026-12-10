---
author: sdgmiller
title: "D3D12_ROOT_DESCRIPTOR1"
description: "Describes descriptors inline in the root signature version 1.1 that appear in shaders."
kindex: D3D12_ROOT_DESCRIPTOR1
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 3fbacf0d7d16e74840995b4e6f09cd728b5e76d6
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_root_descriptor1.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_ROOT_DESCRIPTOR1


Describes descriptors inline in the root signature version 1.1 that appear in shaders.



## Syntax

```cpp
typedef struct D3D12_ROOT_DESCRIPTOR1
{
    UINT ShaderRegister;
    UINT RegisterSpace;
    D3D12_ROOT_DESCRIPTOR_FLAGS Flags;
} D3D12_ROOT_DESCRIPTOR1
```

### Members
*ShaderRegister*  
Type: UINT

The shader register.


*RegisterSpace*  
Type: UINT

The register space.


*Flags*  
Type: D3D12_ROOT_DESCRIPTOR_FLAGS

Specifies the [D3D12_ROOT_DESCRIPTOR_FLAGS](../enums/d3d12_root_descriptor_flags_public.md) that determine the volatility of descriptors and the data they reference.


## Remarks

<b>D3D12_ROOT_DESCRIPTOR1</b> is the data type of the <b>Descriptor</b> member of [D3D12_ROOT_PARAMETER1](./d3d12_root_parameter1_public.md).
Use a <b>D3D12_ROOT_DESCRIPTOR1</b> when you set <b>D3D12_ROOT_PARAMETER1</b>'s <b>ParameterType</b> field to the D3D12_ROOT_PARAMETER_TYPE_CBV, D3D12_ROOT_PARAMETER_TYPE_SRV, or D3D12_ROOT_PARAMETER_TYPE_UAV members of [D3D12_ROOT_PARAMETER_TYPE](../enums/d3d12_root_parameter_type_public.md).


Refer to the helper structure [CD3DX12_ROOT_DESCRIPTOR1](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-root-descriptor1).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)



[D3D12_ROOT_DESCRIPTOR](./d3d12_root_descriptor_public.md)



[Root Signature Version 1.1](https://learn.microsoft.com/windows/desktop/direct3d12/root-signature-version-1-1)

