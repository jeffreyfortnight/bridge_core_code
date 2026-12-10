---
author: sdgmiller
title: "D3D12XBOX_DESCRIPTOR_PIPELINE_STATE (Xbox Series consoles)"
description: "The command processor packet descriptor for setting a pipeline state object."
kindex: D3D12XBOX_DESCRIPTOR_PIPELINE_STATE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_DESCRIPTOR_PIPELINE_STATE (Xbox Series consoles)  

The command processor packet descriptor for setting a pipeline state object. This structure is output by **ID3D12PipelineState::GetDescriptorX**.

## Syntax  
  
```cpp
typedef struct D3D12XBOX_DESCRIPTOR_PIPELINE_STATE {  
    union  
    {  
        struct   
        {  
            UINT32 Data[7];  
        };  
        struct   
        {  
            UINT32 Header;  
            UINT32 ContextHash;  
            UINT32 Data2;  
            UINT32 Data3;  
            UINT32 Data4;  
            UINT32 Data5;  
            UINT32 Data6;  
        };  
    };  
} D3D12XBOX_DESCRIPTOR_PIPELINE_STATE  
```
  
### Members  
  
*Data*  
Type: UINT32[7]  
  
An opaque array of data for setting a pipeline state object. Reserved; don't modify this field.  
  
*Header*  
Type: UINT32  
  
The packet header for the GPU command processor packet. Reserved; don't modify this field.  
  
*ContextHash*  
Type: UINT32  
  
A context hash for running a GPU sort and thereby perfectly minimizing context rolls. This field is relevant only for graphics-pipeline state objects, not for Compute.  
  
*Data2*  
Type: UINT32  
  
Reserved; don't modify this field.  
  
*Data3*  
Type: UINT32  
  
Reserved; don't modify this field.  
  
*Data4*  
Type: UINT32  
  
Reserved; don't modify this field.  
  
*Data5*  
Type: UINT32  
  
Reserved; don't modify this field.  
  
*Data6*  
Type: UINT32  
  
Reserved; don't modify this field.  
  
## Remarks  
  
This structure is output by [GetDescriptorX](../../d3d12_x/interfaces/id3d12pipelinestate/methods/id3d12pipelinestate_getdescriptorx.md).

This structure contains either a single array that contains 6 values, or a header, context hash, and 4 values.

This is the command processor packet descriptor for setting a pipeline state object. This structure cannot be pre-created offline. To obtain an instance, query it by calling [GetDescriptorX](../../d3d12_x/interfaces/id3d12pipelinestate/methods/id3d12pipelinestate_getdescriptorx.md) at runtime from the pipeline state object created by Direct3D.

The *ContextHash* field, in conjunction with [ExecuteIndirect](https://learn.microsoft.com/windows/desktop/api/d3d12/nf-d3d12-id3d12graphicscommandlist-executeindirect) or [ExecuteIndirectBundleX](../../d3d12_x/interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_executeindirectbundlex.md), allows running a GPU sort and thereby perfectly minimizing context rolls. *ContextHash* is relevant only for graphics-pipeline state objects, not for Compute.
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

