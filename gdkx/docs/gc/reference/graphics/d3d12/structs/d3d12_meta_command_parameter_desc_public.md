---
author: sdgmiller
title: "D3D12_META_COMMAND_PARAMETER_DESC"
description: "Describes a parameter to a meta command."
kindex: D3D12_META_COMMAND_PARAMETER_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_meta_command_parameter_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_META_COMMAND_PARAMETER_DESC


Describes a parameter to a meta command.



## Syntax

```cpp
typedef struct D3D12_META_COMMAND_PARAMETER_DESC
{
    LPCWSTR Name;
    D3D12_META_COMMAND_PARAMETER_TYPE Type;
    D3D12_META_COMMAND_PARAMETER_FLAGS Flags;
    D3D12_RESOURCE_STATES RequiredResourceState;
    UINT StructureOffset;
} D3D12_META_COMMAND_PARAMETER_DESC
```

### Members
*Name*  
Type: LPCWSTR

The parameter name.


*Type*  
Type: D3D12_META_COMMAND_PARAMETER_TYPE

A [D3D12_META_COMMAND_PARAMETER_TYPE](../enums/d3d12_meta_command_parameter_type_public.md) specifying the parameter type.


*Flags*  
Type: D3D12_META_COMMAND_PARAMETER_FLAGS

A [D3D12_META_COMMAND_PARAMETER_FLAGS](../enums/d3d12_meta_command_parameter_flags_public.md) specifying the parameter flags.


*RequiredResourceState*  
Type: D3D12_RESOURCE_STATES

A [D3D12_RESOURCE_STATES](../../d3d12_x/enums/d3d12_resource_states.md) specifying the expected state of a resource parameter.


*StructureOffset*  
Type: UINT

The 4-byte aligned offset for this parameter, within the structure containing the parameter values, which you pass when creating/initializing/executing the meta command, as appropriate.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family
