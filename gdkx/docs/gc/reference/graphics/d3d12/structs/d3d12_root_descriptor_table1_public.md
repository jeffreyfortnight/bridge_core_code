---
author: sdgmiller
title: "D3D12_ROOT_DESCRIPTOR_TABLE1"
description: "Describes the root signature 1.1 layout of a descriptor table as a collection of descriptor ranges that are all relative to a single base descriptor handle."
kindex: D3D12_ROOT_DESCRIPTOR_TABLE1
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 76216716ea0b4912c8905eaa4aa1b0c91c33d0a9
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_root_descriptor_table1.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_ROOT_DESCRIPTOR_TABLE1


Describes the root signature 1.1 layout of a descriptor table as a collection of descriptor ranges that are all relative to a single base descriptor handle.



## Syntax

```cpp
typedef struct D3D12_ROOT_DESCRIPTOR_TABLE1
{
    UINT NumDescriptorRanges;
    const D3D12_DESCRIPTOR_RANGE1  pDescriptorRanges;
} D3D12_ROOT_DESCRIPTOR_TABLE1
```

### Members
*NumDescriptorRanges*  
Type: UINT

The number of descriptor ranges in the table layout.


*pDescriptorRanges*  
Type: const D3D12_DESCRIPTOR_RANGE1 *

An array of [D3D12_DESCRIPTOR_RANGE1](./d3d12_descriptor_range1_public.md) structures that describe the descriptor ranges.


## Remarks

Samplers are not allowed in the same descriptor table as constant-buffer views (CBVs), unordered-access views (UAVs), and shader-resource views (SRVs).


<b>D3D12_ROOT_DESCRIPTOR_TABLE1</b> is the data type of the
<b>DescriptorTable</b> member of
[D3D12_ROOT_PARAMETER1](./d3d12_root_parameter1_public.md).
Use a
<b>D3D12_ROOT_DESCRIPTOR_TABLE1</b> when you set <b>D3D12_ROOT_PARAMETER1</b>'s <b>SlotType</b> member to [D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE](../enums/d3d12_root_parameter_type_public.md).


Refer to the helper structure [CD3DX12_ROOT_DESCRIPTOR_TABLE1](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-root-descriptor-table1).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)



[D3D12_ROOT_DESCRIPTOR_TABLE](./d3d12_root_descriptor_table_public.md)



[Root Signature Version 1.1](https://learn.microsoft.com/windows/desktop/direct3d12/root-signature-version-1-1)

