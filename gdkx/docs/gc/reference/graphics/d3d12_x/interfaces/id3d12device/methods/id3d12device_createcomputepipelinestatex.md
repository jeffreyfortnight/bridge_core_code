---
author: sdgmiller
title: "CreateComputePipelineStateX (Xbox One family)"
description: "Creates a compute-pipeline state object with additional details, such as shader limits."
kindex: ID3D12Device::CreateComputePipelineStateX
ms.author: mattbron
ms.topic: reference
edited: 07/20/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::CreateComputePipelineStateX (Xbox One family)  

Creates a compute-pipeline state object with additional details, such as shader limits.

## Syntax  
  
```cpp
HRESULT CreateComputePipelineStateX(  
         const D3D12_COMPUTE_PIPELINE_STATE_DESC* pBaseDesc,  
         UINT NumExtendedDescs,  
         const D3D12XBOX_EXTENDED_COMPUTE_PIPELINE_STATE_DESC* pExtendedDescs,  
         REFIID riid,  
         void** ppPipelineState  
)  
```  
  
### Parameters  
  
*pBaseDesc* &nbsp;&nbsp;\_In\_  
Type: [D3D12_COMPUTE_PIPELINE_STATE_DESC*](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_compute_pipeline_state_desc)  
  
The address of the base compute-pipeline state description.  

*NumExtendedDescs* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The number of extended compute-pipeline state descriptions in **pExtendedDescs**.  

*pExtendedDescs* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_EXTENDED_COMPUTE_PIPELINE_STATE_DESC*](../../../structs/d3d12xbox_extended_compute_pipeline_state_desc.md)  
  
A pointer to an array of extended compute-pipeline state descriptions that specify additional compute-pipeline state details, such as shader limits.  

*riid* &nbsp;&nbsp;  
Type: REFIID  
  
The globally unique identifier (GUID) for the pipeline state interface, [ID3D12PipelineState](../../id3d12pipelinestate/id3d12pipelinestate.md).

To retrieve the [REFIID](https://learn.microsoft.com/openspecs/windows_protocols/ms-oaut/bbde795f-5398-42d8-9f59-3613da03c318) (or GUID) of the pipeline state, use the [__uuidof()](https://learn.microsoft.com/cpp/cpp/uuidof-operator?view=vs-2019) macro.

*ppPipelineState* &nbsp;&nbsp;\_Outptr\_  
Type: void**  
  
The resulting extended graphics-pipeline state object.  
  
### Return value

Type: HRESULT
  
One of the [Direct3D 12 return codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues), or **S_RUNTIME_COMPILATION**, which indicates that the function succeeded but that runtime recompilation of shaders was performed.

S_RUNTIME_COMPILATION is an Xbox-only return value. It may also be returned by [CreateGraphicsPipelineState](https://learn.microsoft.com/windows/desktop/api/d3d12/nf-d3d12-id3d12device-creategraphicspipelinestate) or [CreateComputePipelineState](https://learn.microsoft.com/windows/desktop/api/d3d12/nf-d3d12-id3d12device-createcomputepipelinestate) (on Xbox only).

## Remarks

[CreateDerivedComputePipelineStateX](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md) can use the resulting graphics-pipeline state object to create a derived graphics-pipeline state object.

## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)


