---
author: sdgmiller
title: "D3D12_ROOT_DESCRIPTOR_TABLE"
description: "Describes the root signature 1.0 layout of a descriptor table as a collection of descriptor ranges that are all relative to a single base descriptor handle."
kindex: D3D12_ROOT_DESCRIPTOR_TABLE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 9ae255c36e6dbcbd143439a2d6306c06030e2fa3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_root_descriptor_table.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_ROOT_DESCRIPTOR_TABLE


Describes the root signature 1.0 layout of a descriptor table as a collection of descriptor ranges that are all relative to a single base descriptor handle.



## Syntax

```cpp
typedef struct D3D12_ROOT_DESCRIPTOR_TABLE
{
    UINT NumDescriptorRanges;
    const D3D12_DESCRIPTOR_RANGE  pDescriptorRanges;
} D3D12_ROOT_DESCRIPTOR_TABLE
```

### Members
*NumDescriptorRanges*  
Type: UINT

The number of descriptor ranges in the table layout.


*pDescriptorRanges*  
Type: const D3D12_DESCRIPTOR_RANGE *

An array of [D3D12_DESCRIPTOR_RANGE](./d3d12_descriptor_range_public.md) structures that describe the descriptor ranges.


## Remarks

Samplers are not allowed in the same descriptor table as constant-buffer views (CBVs), unordered-access views (UAVs), and shader-resource views (SRVs).


<b>D3D12_ROOT_DESCRIPTOR_TABLE</b> is the data type of the
<b>DescriptorTable</b> member of
[D3D12_ROOT_PARAMETER](./d3d12_root_parameter_public.md).
Use a
<b>D3D12_ROOT_DESCRIPTOR_TABLE</b> when you set <b>D3D12_ROOT_PARAMETER</b>'s <b>ParameterType</b> member to [D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE](../enums/d3d12_root_parameter_type_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_ROOT_DESCRIPTOR_TABLE](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-root-descriptor-table)



[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)



[D3D12_ROOT_DESCRIPTOR_TABLE1](./d3d12_root_descriptor_table1_public.md)

