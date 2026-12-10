---
author: sdgmiller
title: "DeserializeGraphicsPipelineStateX (Xbox One family)"
description: "Deserializes a previously serialized graphics-pipeline state object to allow efficient loading of pipeline state objects at runtime."
kindex: ID3D12Device::DeserializeGraphicsPipelineStateX
ms.author: mattbron
ms.topic: reference
edited: '08/05/2019'
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::DeserializeGraphicsPipelineStateX (Xbox One family)  

Deserializes a previously serialized graphics-pipeline state object to allow efficient loading of pipeline state objects at runtime.  

## Syntax  
  
```cpp
HRESULT DeserializeGraphicsPipelineStateX(  
         const D3D12XBOX_DESERIALIZE_GRAPHICS_PIPELINE_STATE* pDeserializeState,  
         REFIID riid,  
         void** ppPipelineState  
)  
```  
  
### Parameters  
  
*pDeserializeState* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_DESERIALIZE_GRAPHICS_PIPELINE_STATE*](../../../structs/d3d12xbox_deserialize_graphics_pipeline_state.md)  
  
The deserialize state as a pointer to a D3D12XBOX_DESERIALIZE_GRAPHICS_PIPELINE_STATE structure.  

*riid* &nbsp;&nbsp;\_In\_  
Type: REFIID  

The globally unique identifier (GUID) for the pipeline state interface, [ID3D12PipelineState](../../id3d12pipelinestate/id3d12pipelinestate.md).
  
To retrieve the [REFIID](https://learn.microsoft.com/openspecs/windows_protocols/ms-oaut/bbde795f-5398-42d8-9f59-3613da03c318) (or GUID) of the interface to the pipeline state, use the [__uuidof()](https://learn.microsoft.com/cpp/cpp/uuidof-operator?view=vs-2019) macro. For example, to get the GUID of the interface to a command list, do the following:

```cpp
__uuidof(ID3D12PipelineState)  
```
  
*ppPipelineState* &nbsp;&nbsp;\_Outptr\_  
Type: void**  
  
The resulting deserialized pipeline state.  
  
### Return value

Type: HRESULT
  
One of the [Direct3D 12 return codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).
  
## Remarks  
  
For usage information, see [ID3D12Device::SerializeGraphicsPipelineStateX](./id3d12device_serializegraphicspipelinestatex.md).

**DeserializeGraphicsPipelineStateX** never invokes the compilation of shaders at runtime, even if the shaders were originally built by using a shader compiler older than the current Direct3D runtime. In other words, serialized pipeline state objects are not affected by the updates of shader compilers. However, when development is moved to a newer Xbox One Software Development Kit release, Direct3D 12.x might refuse to load a serialized pipeline state object built by using an older XDK; in that event, **DeserializeGraphicsPipelineStateX** would return an error, and this would necessitate the rebuilding and re-serialization of all such pipeline state objects. This said, we expect such breaking changes to be very rare&mdash;rarer, for example, than changes in the shader compiler's format.

## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** ****.lib
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)  
[SerializeGraphicsPipelineStateX](./id3d12device_serializegraphicspipelinestatex.md)
  


