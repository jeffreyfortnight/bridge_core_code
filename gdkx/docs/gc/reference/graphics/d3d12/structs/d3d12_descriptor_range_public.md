---
author: sdgmiller
title: "D3D12_DESCRIPTOR_RANGE"
description: "Describes a descriptor range."
kindex: D3D12_DESCRIPTOR_RANGE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_descriptor_range.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_DESCRIPTOR_RANGE


Describes a descriptor range.



## Syntax

```cpp
typedef struct D3D12_DESCRIPTOR_RANGE
{
    D3D12_DESCRIPTOR_RANGE_TYPE RangeType;
    UINT NumDescriptors;
    UINT BaseShaderRegister;
    UINT RegisterSpace;
    UINT OffsetInDescriptorsFromTableStart;
} D3D12_DESCRIPTOR_RANGE
```

### Members
*RangeType*  
Type: D3D12_DESCRIPTOR_RANGE_TYPE

A [D3D12_DESCRIPTOR_RANGE_TYPE](../enums/d3d12_descriptor_range_type_public.md)-typed value that specifies the type of descriptor range.


*NumDescriptors*  
Type: UINT

The number of descriptors in the range. Use -1 or UINT_MAX to specify an unbounded size. If a given descriptor range is unbounded, then it must either be the last range in the table definition, or else the following range in the table definition must have a value for *OffsetInDescriptorsFromTableStart* that is not **D3D12_DESCRIPTOR_RANGE_OFFSET_APPEND**.


*BaseShaderRegister*  
Type: UINT

The base shader register in the range. For example, for shader-resource views (SRVs), 3 maps to ": register(t3);" in HLSL.


*RegisterSpace*  
Type: UINT

The register space. Can typically be 0, but allows multiple descriptor  arrays of unknown size to not appear to overlap.
For example, for SRVs, by extending the example in the <b>BaseShaderRegister</b> member description, 5 maps to ": register(t3,space5);" in HLSL.


*OffsetInDescriptorsFromTableStart*  
Type: UINT

The offset in descriptors, from the start of the descriptor table which was set as the root argument value for this parameter slot. This value can be <b>D3D12_DESCRIPTOR_RANGE_OFFSET_APPEND</b>, which indicates this range should immediately follow the preceding range.


## Remarks

This structure is a member of the [D3D12_ROOT_DESCRIPTOR_TABLE](./d3d12_root_descriptor_table_public.md) structure.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_DESCRIPTOR_RANGE](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-descriptor-range)



[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

