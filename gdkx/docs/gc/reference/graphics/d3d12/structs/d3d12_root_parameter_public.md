---
author: sdgmiller
title: "D3D12_ROOT_PARAMETER"
description: "Describes the slot of a root signature version 1.0."
kindex: D3D12_ROOT_PARAMETER
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_root_parameter.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_ROOT_PARAMETER


Describes the slot of a root signature version 1.0.



## Syntax

```cpp
typedef struct D3D12_ROOT_PARAMETER
{
    D3D12_ROOT_PARAMETER_TYPE ParameterType;
    D3D12_ROOT_DESCRIPTOR_TABLE DescriptorTable;
    D3D12_ROOT_CONSTANTS Constants;
    D3D12_ROOT_DESCRIPTOR Descriptor;
    D3D12_SHADER_VISIBILITY ShaderVisibility;
} D3D12_ROOT_PARAMETER
```

### Members
*ParameterType*  
Type: D3D12_ROOT_PARAMETER_TYPE

A [D3D12_ROOT_PARAMETER_TYPE](../enums/d3d12_root_parameter_type_public.md)-typed value that  specifies the type of root signature slot. This member determines which type to use in the union below.


*DescriptorTable*  
Type: D3D12_ROOT_DESCRIPTOR_TABLE

A [D3D12_ROOT_DESCRIPTOR_TABLE](./d3d12_root_descriptor_table_public.md) structure that describes the layout of a descriptor table as a collection of descriptor ranges that appear one after the other in a descriptor heap.


*Constants*  
Type: D3D12_ROOT_CONSTANTS

A [D3D12_ROOT_CONSTANTS](./d3d12_root_constants_public.md) structure that describes constants inline in the root signature that appear in shaders as one constant buffer.


*Descriptor*  
Type: D3D12_ROOT_DESCRIPTOR

A [D3D12_ROOT_DESCRIPTOR](./d3d12_root_descriptor_public.md) structure that describes descriptors inline in the root signature that appear in shaders.


*ShaderVisibility*  
Type: D3D12_SHADER_VISIBILITY

A [D3D12_SHADER_VISIBILITY](../enums/d3d12_shader_visibility_public.md)-typed value that  specifies the shaders that can access the contents of the root signature slot.


## Remarks

A [D3D12_ROOT_SIGNATURE_DESC](./d3d12_root_signature_desc_public.md) can contain descriptor tables and inline constants. More capable hardware could support inline descriptors in the root signature as well. The number of bind slots in the root signature are most efficient if kept below a certain size, and can have an upper bound as well.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_ROOT_PARAMETER](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-root-parameter)



[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)



[Creating a Root Signature](https://learn.microsoft.com/windows/desktop/direct3d12/creating-a-root-signature)



[D3D12_ROOT_PARAMETER1](./d3d12_root_parameter1_public.md)

