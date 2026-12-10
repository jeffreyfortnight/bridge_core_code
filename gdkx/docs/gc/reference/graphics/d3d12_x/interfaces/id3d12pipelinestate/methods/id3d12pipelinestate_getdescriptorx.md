---
author: sdgmiller
title: "GetDescriptorX (Xbox One family)"
description: "Gets the descriptor for this ID3D12PipelineState, for using ID3D12GraphicsCommandList::ExecuteIndirect."
kindex:
- ID3D12PipelineState::GetDescriptorX
- GetDescriptorX
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12PipelineState::GetDescriptorX (Xbox One family)  

Gets the descriptor for this **ID3D12PipelineState**, for using [ExecuteIndirect](https://msdn.microsoft.com/library/windows/desktop/Dn903884(v=VS.85).aspx).  

## Syntax  
  
```cpp
void GetDescriptorX(  
         D3D12XBOX_DESCRIPTOR_PIPELINE_STATE* pDescriptor  
)  
```  
  
### Parameters  
  
*pDescriptor* &nbsp;&nbsp;\_Out\_  
Type: [D3D12XBOX_DESCRIPTOR_PIPELINE_STATE*](../../../structs/d3d12xbox_descriptor_pipeline_state.md)  
  
The descriptor as a pointer to a [D3D12XBOX_DESCRIPTOR_PIPELINE_STATE](../../../structs/d3d12xbox_descriptor_pipeline_state.md) structure.  
  
### Return value

Type: void
  
## Remarks  
  
This method enables querying of a pipeline state descriptor for the purposes of [ExecuteIndirect](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12graphicscommandlist-executeindirect). The descriptor must always be queried via **GetDescriptorX** and after the corresponding pipeline state object is created; it's not possible to statically persist the descriptor across the lifetimes of a pipeline state object.

The implementation of **ExecuteIndirect** imposes the following limitations:

* Every the entire argument buffer, including any DWORDs skipped over by the stride, must be streamed. Therefore, the **ByteStride** member of the [D3D12_COMMAND_SIGNATURE_DESC](https://learn.microsoft.com/windows/win32/api/d3d12/ns-d3d12-d3d12_command_signature_desc) structure is limited to 256.
* The command processor has a limited space for arguments. Therefore, the **NumArgumentDescs** member of the **D3D12_COMMAND_SIGNATURE_DESC** structure is limited to 16.
* In the **Constant** structure within the [D3D12_INDIRECT_ARGUMENT_DESC](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_indirect_argument_desc) structure, **Constant.Num32BitValuesToSet** can't be 16 or greater.
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12PipelineState](./id3d12pipelinestate_getdescriptorx.md)

