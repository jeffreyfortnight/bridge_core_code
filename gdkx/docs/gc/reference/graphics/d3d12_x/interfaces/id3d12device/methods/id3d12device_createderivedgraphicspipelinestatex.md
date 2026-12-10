---
author: sdgmiller
title: "CreateDerivedGraphicsPipelineStateX (Xbox One family)"
description: "Efficiently creates a graphics-pipeline state object derived from another pipeline state object."
kindex: ID3D12Device::CreateDerivedGraphicsPipelineStateX
ms.author: mattbron
ms.topic: reference
edited: '08/05/2019'
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::CreateDerivedGraphicsPipelineStateX (Xbox One family)  

Creates a graphics-pipeline state object derived from another pipeline state object (PSO).  

## Syntax  
  
```cpp
HRESULT CreateDerivedGraphicsPipelineStateX(  
         ID3D12PipelineState* pSrcPipelineState,  
         UINT NumDescs,  
         const D3D12XBOX_DERIVED_GRAPHICS_STATE_DESC* pDescs,  
         REFIID riid,  
         void** ppDerivedPipelineState  
)  
```  
  
### Parameters  
  
*pSrcPipelineState* &nbsp;&nbsp;\_In\_  
Type: [ID3D12PipelineState](../../id3d12pipelinestate/id3d12pipelinestate.md)*  
  
The source pipeline state as a pointer to [ID3D12PipelineState](https://learn.microsoft.com/windows/desktop/api/d3d12/nn-d3d12-id3d12pipelinestate).  

*NumDescs* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The number of [D3D12XBOX_DERIVED_GRAPHICS_STATE_DESC](../../../structs/d3d12xbox_derived_graphics_state_desc.md) structures in **pDescs**.  

*pDescs* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_DERIVED_GRAPHICS_STATE_DESC*](../../../structs/d3d12xbox_derived_graphics_state_desc.md)  
  
The descriptions as an array of **D3D12XBOX_DERIVED_GRAPHICS_STATE_DESC** structures.  

*riid* &nbsp;&nbsp;\_In\_  
Type: REFIID  
  
The globally unique identifier (GUID) for the pipeline state interface, [ID3D12PipelineState](https://learn.microsoft.com/windows/desktop/api/d3d12/nn-d3d12-id3d12pipelinestate).

To retrieve the [REFIID](https://learn.microsoft.com/openspecs/windows_protocols/ms-oaut/bbde795f-5398-42d8-9f59-3613da03c318) (or GUID) of the interface to the pipeline state, use the [__uuidof()](https://learn.microsoft.com/cpp/cpp/uuidof-operator?view=vs-2019) macro. For example, to get the GUID of the interface to a command list, do the following:

```cpp
__uuidof(ID3D12PipelineState)  
```

*ppDerivedPipelineState* &nbsp;&nbsp;\_Outptr\_  
Type: void**  
  
The resulting, derived graphics-pipeline state object.  
  
### Return value

Type: HRESULT
  
One of the [Direct3D 12 return codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).  
  
## Remarks  
  
This method allows you to create a graphics-pipeline state object derived from another PSO. The new object is derived by using the source object's state as the base state and allows changes to the depth/stencil, rasterizer, and/or blend state.

The method can be useful when not all permutations of PSO state can be known and created offline by using [ID3D12Device::DeserializeGraphicsPipelineStateX](./id3d12device_deserializegraphicspipelinestatex.md), because **CreateDerivedGraphicsPipelineStateX** allows for runtime creation with classes of arbitrary state. **CreateDerivedGraphicsPipelineStateX** is lightweight in terms of both CPU and memory.  

Individual state groupings (such as blend or rasterizer state) may be changed. Any state not overridden will be set to the same value as that of the source PSO. NumDescs describes the count of state groupings to be changed. Type identifies the type of each state grouping.  

The following lists the caller's responsibilities:  

* If the source PSO was created via [DeserializeGraphicsPipelineStateX](./id3d12device_deserializegraphicspipelinestatex.md): The caller must ensure that the GPU instructions persist for the lifetime of both the original object and derived object.  
* If the source PSO was created via [CreateGraphicsPipelineState](https://learn.microsoft.com/windows/desktop/api/d3d12/nf-d3d12-id3d12device-creategraphicspipelinestate): To ensure that its GPU instructions persist for the lifetime of the derived object, the D3D12 subsystem automatically adds a reference count to the source object.  

**CreateDerivedGraphicsPipelineStateX** guarantees that the shader won't be recompiled or patched as part of the creation process.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)
  


