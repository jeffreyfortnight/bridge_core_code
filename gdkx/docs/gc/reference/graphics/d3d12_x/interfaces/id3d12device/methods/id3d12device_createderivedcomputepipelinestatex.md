---
author: sdgmiller
title: "CreateDerivedComputePipelineStateX (Xbox One family)"
description: "Efficiently creates a compute-pipeline state object derived from another pipeline state object."
kindex: ID3D12Device::CreateDerivedComputePipelineStateX
ms.author: mattbron
ms.topic: reference
edited: '08/05/2019'
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::CreateDerivedComputePipelineStateX (Xbox One family)  

Creates a compute-pipeline state object derived from another pipeline state object (PSO).  

## Syntax  
  
```cpp
HRESULT CreateDerivedComputePipelineStateX(  
         ID3D12PipelineState* pSrcPipelineState,  
         UINT NumDescs,  
         const D3D12XBOX_DERIVED_COMPUTE_STATE_DESC* pDescs,  
         REFIID riid,  
         void** ppDerivedPipelineState  
)  
```  
  
### Parameters  
  
*pSrcPipelineState* &nbsp;&nbsp;\_In\_  
Type: [ID3D12PipelineState](../../id3d12pipelinestate/id3d12pipelinestate.md)*  
  
A pointer to the source pipeline state.  

*NumDescs* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The number of derived compute state descriptions in **pDescs**.  

*pDescs* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_DERIVED_COMPUTE_STATE_DESC*](../../../structs/d3d12xbox_derived_compute_state_desc.md)  
  
A pointer to an array of derived compute state descriptions.  

*riid* &nbsp;&nbsp;\_In\_  
Type: REFIID  

The globally unique identifier (GUID) for the pipeline state interface, [ID3D12PipelineState](../../id3d12pipelinestate/id3d12pipelinestate.md).
  
To retrieve the [REFIID](https://learn.microsoft.com/openspecs/windows_protocols/ms-oaut/bbde795f-5398-42d8-9f59-3613da03c318) (or GUID) of the pipeline state, use the [__uuidof()](https://learn.microsoft.com/cpp/cpp/uuidof-operator?view=vs-2019) macro.

*ppDerivedPipelineState* &nbsp;&nbsp;\_Outptr\_  
Type: void**  
  
The resulting, derived compute-pipeline state object.  
  
### Return value

Type: HRESULT
  
One of the [Direct3D 12 return codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).  
  
## Remarks  
  
This method allows you to efficiently create a graphics-pipeline state object derived from another PSO. The new object is derived by using the source object's state as the base state ans allows changes to the shader limits. Any state not overridden will be set to the same values as those of the source PSO.  

Caller's responsibilities:  

* If the source PSO was created with [DeserializeComputePilelineStateX](./id3d12device_deserializecomputepipelinestatex.md), then it will ensure that the GPU instructions persist for the lifetimes of both the source PSO and derived PSO.  
* If the source PSO was created with [CreateComputePipelineStateX](./id3d12device_createcomputepipelinestatex.md), then D3D12.x will automatically add a reference count to the source object to ensure that its GPU instructions persist for the lifetime of the derived PSO.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)


