---
author: sdgmiller
title: "D3D12_DESCRIPTOR_RANGE1"
description: "Describes a descriptor range, with flags to determine their volatility."
kindex: D3D12_DESCRIPTOR_RANGE1
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_descriptor_range1.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_DESCRIPTOR_RANGE1


Describes a descriptor range, with flags to determine their volatility.



## Syntax

```cpp
typedef struct D3D12_DESCRIPTOR_RANGE1
{
    D3D12_DESCRIPTOR_RANGE_TYPE RangeType;
    UINT NumDescriptors;
    UINT BaseShaderRegister;
    UINT RegisterSpace;
    D3D12_DESCRIPTOR_RANGE_FLAGS Flags;
    UINT OffsetInDescriptorsFromTableStart;
} D3D12_DESCRIPTOR_RANGE1
```

### Members
*RangeType*  
Type: D3D12_DESCRIPTOR_RANGE_TYPE

A [D3D12_DESCRIPTOR_RANGE_TYPE](../enums/d3d12_descriptor_range_type_public.md)-typed value that specifies the type of descriptor range.


*NumDescriptors*  
Type: UINT

The number of descriptors in the range. Use -1 or UINT_MAX to specify unbounded size. Only the last entry in a table can have unbounded size.


*BaseShaderRegister*  
Type: UINT

The base shader register in the range. For example, for shader-resource views (SRVs), 3 maps to ": register(t3);" in HLSL.


*RegisterSpace*  
Type: UINT

The register space. Can typically be 0, but allows multiple descriptor  arrays of unknown size to not appear to overlap.
For example, for SRVs, by extending the example in the <b>BaseShaderRegister</b> member description, 5 maps to ": register(t3,space5);" in HLSL.


*Flags*  
Type: D3D12_DESCRIPTOR_RANGE_FLAGS

Specifies the [D3D12_DESCRIPTOR_RANGE_FLAGS](../enums/d3d12_descriptor_range_flags_public.md) that determine descriptor and data volatility.


*OffsetInDescriptorsFromTableStart*  
Type: UINT

The offset in descriptors from the start of the root signature. This value can be <b>D3D12_DESCRIPTOR_RANGE_OFFSET_APPEND</b>, which indicates this range should immediately follow the preceding range.


## Remarks

This structure is a member of the [D3D12_ROOT_DESCRIPTOR_TABLE1](./d3d12_root_descriptor_table1_public.md) structure.


Refer to the helper structure [CD3DX12_DESCRIPTOR_RANGE1](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-descriptor-range1).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)



[Root Signature Version 1.1](https://learn.microsoft.com/windows/desktop/direct3d12/root-signature-version-1-1)

