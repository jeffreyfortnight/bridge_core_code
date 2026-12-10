---
author: sdgmiller
title: "D3D12XBOX_DESERIALIZE_SHADER (Xbox One family)"
description: "Contains information about deserializing a previously serialized shader, including GPU instructions and metadata."
kindex: D3D12XBOX_DESERIALIZE_SHADER
ms.author: mattbron
ms.topic: reference
edited: 07/06/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_DESERIALIZE_SHADER (Xbox One family)  

Contains information about deserializing a previously serialized shader, including GPU instructions and metadata.  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_DESERIALIZE_SHADER {  
    const void* pGpuInstructions;  
    SIZE_T GpuInstructionsSize;  
    const void* pMetaData;  
    SIZE_T MetaDataSize;  
} D3D12XBOX_DESERIALIZE_SHADER  
```
  
### Members  
  
*pGpuInstructions*  
Type: const void*  
  
A pointer to copies of the raw shader GPU instructions returned by a call to [ID3D12Device::SerializeGraphicsPipelineStateX](../interfaces/id3d12device/methods/id3d12device_serializegraphicspipelinestatex.md). To prevent GPU hangs, the caller must persist that memory for the lifetime of the pipeline state object. The caller is expected to manage the placement and lifetimes of the GPU instructions.

Because Direct3D 12.x makes no copy of the GPU instructions, the GPU executes the shader directly in place. **pGpuInstructions** must be allocated by using graphics memory and aligned to **D3D12XBOX_GPU_INSTRUCTIONS_ALIGNMENT** (256) bytes.  
  
*GpuInstructionsSize*  
Type: SIZE_T  
  
The total size of the raw shader GPU instructions.  
  
*pMetaData*  
Type: const void*  
  
A pointer to the component pieces returned by a call to[ID3D12Device::SerializeGraphicsPipelineStateX](../interfaces/id3d12device/methods/id3d12device_serializegraphicspipelinestatex.md). Direct3D 12.x makes copies of this data to enable the caller to overwrite that memory as soon as the call is completed.  
  
*MetaDataSize*  
Type: SIZE_T  
  
The size of the metadata.  
  
## Remarks  

This structure contains pointers to the raw deserialized shader GPU instructions and deserialized metadata.

The [D3D12XBOX_DESERIALIZE_GRAPHICS_PIPELINE_STATE](./d3d12xbox_deserialize_graphics_pipeline_state.md) and [D3D12XBOX_DESERIALIZE_COMPUTE_PIPELINE_STATE](./d3d12xbox_deserialize_compute_pipeline_state.md) structures use this structure.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)


