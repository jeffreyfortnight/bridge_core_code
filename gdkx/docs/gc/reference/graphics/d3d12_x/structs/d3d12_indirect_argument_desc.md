---
author: sdgmiller
title: "D3D12_INDIRECT_ARGUMENT_DESC (Xbox One family)"
description: "Describes an indirect argument (an indirect parameter) for use with a command signature."
kindex: D3D12_INDIRECT_ARGUMENT_DESC
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_INDIRECT_ARGUMENT_DESC (Xbox One family)  

Describes an indirect argument (parameter) for use with a command signature.

## Syntax  
  
```cpp
typedef struct D3D12_INDIRECT_ARGUMENT_DESC {  
    D3D12_INDIRECT_ARGUMENT_TYPE Type;  
    union  
    {  
        struct
        {
            UINT Slot;
        } VertexBuffer;
        struct
        {
            UINT RootParameterIndex;
            UINT DestOffsetIn32BitValues;
            UINT Num32BitValuesToSet;
        } Constant;
        struct
        {
            UINT RootParameterIndex;
        } ConstantBufferView;
        struct
        {
            UINT RootParameterIndex;
        } ShaderResourceView;
        struct
        {
            UINT RootParameterIndex;
        } UnorderedAccessView;
        struct
        {
            UINT RootParameterIndex;
        } DescriptorTable;
        struct  
        {
            UINT SizeInBytes;
        } Padding;
        struct
        {
            D3D12XBOX_DISPATCH_FLAGS Flags;
        } DispatchL2;
    };  
} D3D12_INDIRECT_ARGUMENT_DESC  
```
  
### Members  
  
*Type*  
Type: [D3D12_INDIRECT_ARGUMENT_TYPE](../enums/d3d12_indirect_argument_type.md)  
  
A **D3D12_INDIRECT_ARGUMENT_TYPE** enumeration constant that specifies type of argument that the structure contains.
  
*VertexBuffer.Slot*  
Type: UINT  
  
Specifies the slot that contains the vertex buffer address.  
  
*Constant.RootParameterIndex*  
Type: UINT  
  
Specifies the root index of the constant.  
  
*Constant.DestOffsetIn32BitValues*  
Type: UINT  
  
Specifies offset of the first constant of the group. Supports multi-value constants at a specified root index. Root constant entries must be sorted from smallest to largest.  
  
*Constant.Num32BitValuesToSet*  
Type: UINT  
  
Specifies the number of 32-bit constants that are set at the specified root index. Supports multi-value constants at a specified root index.  
  
*ConstantBufferView.RootParameterIndex*  
Type: UINT  
  
Specifies the root index of the Constant Buffer View (CBV).  
  
*ShaderResourceView.RootParameterIndex*  
Type: UINT  
  
Specifies the root index of the Shader Resource View (SRV).
  
*UnorderedAccessView.RootParameterIndex*  
Type: UINT  
  
Specifies the root index of the Unordered Access View (UAV).  
  
*DescriptorTableRootParameterIndex*  
Type: UINT  
  
Specifies the root parameter index in the descriptor table.
  
*SPadding.SizeInBytes*  
Type: UINT  
  
The size of the padding, in bytes. state-setting capabilities.
  
*DispatchL2.Flags*  
Type: [D3D12XBOX_DISPATCH_FLAGS](../enums/d3d12xbox_dispatch_flags.md)  
  
A set of D3D12XBOX_DISPATCH_FLAGS provided as a direct argument to the command signature and applied to all ExecuteIndirect calls matching this signature. This Xbox extension for [ID3D12GraphicsCommandList::ExecuteIndirect](https://learn.microsoft.com/windows/desktop/api/d3d12/nf-d3d12-id3d12graphicscommandlist-executeindirect) supports additional state-setting capabilities.  
  
## Remarks

This structure is used by the [D3D12_COMMAND_SIGNATURE_DESC](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_command_signature_desc) structure. It adds Xbox specific extensions for [ExecuteIndirect](https://learn.microsoft.com/windows/desktop/api/d3d12/nf-d3d12-id3d12graphicscommandlist-executeindirect) that support additional state-setting capabilities.  

**D3D12_INDIRECT_ARGUMENT_DESC** adds the following members:

* *DescriptorTableRootParameterIndex*  
* *SPadding.SizeInBytes*  
* *DispatchL2.Flags*

## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)

