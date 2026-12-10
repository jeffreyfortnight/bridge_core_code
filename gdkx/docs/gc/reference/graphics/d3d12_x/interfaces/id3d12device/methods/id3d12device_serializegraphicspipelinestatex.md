---
author: sdgmiller
title: "SerializeGraphicsPipelineStateX (Xbox One family)"
description: "Serializes a pipeline state object to allow efficient loading at runtime. This method is called during the offline content-creation process, not at game runtime."
kindex:
- ID3D12Device::SerializeGraphicsPipelineStateX
- SerializeGraphicsPipelineStateX
ms.author: mattbron
ms.topic: reference
edited: '08/05/2019'
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::SerializeGraphicsPipelineStateX (Xbox One family)  

Serializes a pipeline state object (PSO) to allow efficient loading at runtime. This method is called during the offline creation of content, not at game runtime.

## Syntax  
  
```cpp
HRESULT SerializeGraphicsPipelineStateX(  
         ID3D12PipelineState* pPipelineState,  
         UINT Flags,  
         D3D12XBOX_SERIALIZE_GRAPHICS_PIPELINE_STATE* pSerializeState  
)  
```  
  
### Parameters  
  
*pPipelineState* &nbsp;&nbsp;\_In\_  
Type: ID3D12PipelineState*  
  
The graphics pipeline state to be serialized, as a pointer to ID3D12PipelineState.  

*Flags* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
Flags for controlling this operation, as a bitwise-OR'd combination of the D3D12XBOX_SERIALIZE_FLAGS enumeration constants. Currently, this parameter must be D3D12XBOX_SERIALIZE_FLAGS_NONE.  

*pSerializeState* &nbsp;&nbsp;\_Out\_  
Type: [D3D12XBOX_SERIALIZE_GRAPHICS_PIPELINE_STATE*](../../../structs/d3d12xbox_serialize_graphics_pipeline_state.md)  
  
The resulting serialized state as a pointer to a D3D12XBOX_SERIALIZE_GRAPHICS_PIPELINE_STATE structure.  
  
### Return value

Type: HRESULT
  
One of the [Direct3D 12 return codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).
  
## Remarks  
  
This method serializes a PSO to allow efficient loading at runtime. The method is to be called as part of an offline creation of content, never at runtime of a game. Typically, the method would be used by a PC-based tool that invokes the PC-based UMD12_PC.DLL/XGS12_PC_XS.DLL implementation of the Xbox One Direct3D 12.x API, driver, and shader compiler. The method can also be called on Xbox One devkits when the [D3D12XBOX_PROCESS_DEBUG_FLAG_INSTRUMENTED](../../../enums/d3d12xbox_process_debug_flags.md) and **D3D12_PROCESS_DEBUG_FLAG_DEBUG_LAYER_ENABLED** flags are used: the flags that are enumeration constants in the [D3D12XBOX_PROCESS_DEBUG_FLAGS](../../../enums/d3d12xbox_process_debug_flags.md) enumeration.  

Calling this method will serialize a PSO into its component pieces, in a form that [DeserializeGraphicsPipelineStateX](./id3d12device_deserializegraphicspipelinestatex.md) can efficiently load at runtime. To avoid wasting space on disk and in memory, callers are expected to de-duplicate the resulting components across their collection of PSOs. For example, multiple PSOs are likely to have exactly the same set of GPU instructions for a shader when only the rasterizer state is different between the objects. It's up to the developer to perform a hash or a memory comparison across such invocations and identify the component pieces that can be shared. Developers will manage the placement and lifetime of all serialized PSO components at runtime, and they will specify the locations of the serialized PSO components in the call to **DeserializeGraphicsPipelineStateX**, thus facilitating such sharing.  

For a typical title, most PSOs are created offline, by using this **SerializeGraphicsPipelineStateX/DeserializeGraphicsPipelineStateX** mechanism.  

To allow for efficient creation of PSO variations at runtime, use de-serialized shaders in conjunction with [CreateDerivedGraphicsPipelineStateX](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md). It's not necessary to create all possible state permutations of PSOs by using **SerializeGraphicsPipelineStateX**.  

**SerializeGraphicsPipelineStateX** returns [ID3DBlob](https://msdn.microsoft.com/library/windows/desktop/ff728743(v=vs.85).aspx) structures for each of the resulting component pieces. To query the resulting component buffers, the caller will call [ID3DBlob::GetBufferPointer](https://msdn.microsoft.com/library/windows/desktop/ff728744(v=vs.85).aspx) and [ID3DBlob::GetBufferSize](https://msdn.microsoft.com/library/windows/desktop/ff728745(v=vs.85).aspx); to free the memory after copying the results, the caller will call Release.

The blob pointers may be null for shaders that aren't active. Some shaders may have a **pGpuInstructions** blob but not a corresponding **pMetaData** blob. (**pGpuInstructions** and **pMetaData** are members of the [D3D12XBOX_SERIALIZE_SHADER](../../../structs/d3d12xbox_serialize_shader.md) structure). All component pieces must be persisted and supplied back to [DeserializeGraphicsPipelineStateX](./id3d12device_deserializegraphicspipelinestatex.md).  

D3D12.x uses a CRC to ensure that all component pieces supplied to **DeserializeGraphicsPipelineStateX** exactly match those generated by **SerializeGraphicsPipelineStateX**.  

Note that **SerializeGraphicsPipelineStateX** can not be used to serialize a pipeline state object that has previously been deserialized via **DeserializeGraphicsPipelineStateX**.
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)


