---
author: sdgmiller
title: "D3D12_ROOT_CONSTANTS"
description: "Describes constants inline in the root signature that appear in shaders as one constant buffer."
kindex: D3D12_ROOT_CONSTANTS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_root_constants.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_ROOT_CONSTANTS


Describes constants inline in the root signature that appear in shaders as one constant buffer.



## Syntax

```cpp
typedef struct D3D12_ROOT_CONSTANTS
{
    UINT ShaderRegister;
    UINT RegisterSpace;
    UINT Num32BitValues;
} D3D12_ROOT_CONSTANTS
```

### Members
*ShaderRegister*  
Type: UINT

The shader register.


*RegisterSpace*  
Type: UINT

The register space.


*Num32BitValues*  
Type: UINT

The number of constants that occupy a single shader slot (these constants appear like a single constant buffer).
All constants occupy a single root signature bind slot.


## Remarks

Refer to [Resource Binding in HLSL](https://learn.microsoft.com/windows/desktop/direct3d12/resource-binding-in-hlsl) for more information on shader registers and spaces.

<b>D3D12_ROOT_CONSTANTS</b> is the data type of the <b>Constants</b> member of [D3D12_ROOT_PARAMETER](./d3d12_root_parameter_public.md).
Use a <b>D3D12_ROOT_CONSTANTS</b> when you set <b>D3D12_ROOT_PARAMETER</b>'s <b>SlotType</b> field to the D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS member of [D3D12_ROOT_PARAMETER_TYPE](../enums/d3d12_root_parameter_type_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_ROOT_CONSTANTS](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-root-constants)



[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)



[Creating a Root Signature](https://learn.microsoft.com/windows/desktop/direct3d12/creating-a-root-signature)



[Using constants directly in the root signature](https://learn.microsoft.com/windows/desktop/direct3d12/using-constants-directly-in-the-root-signature)

