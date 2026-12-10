---
author: sdgmiller
title: "D3D12XBOX_SERIALIZE_SHADER (Xbox One family)"
description: "Information for serializing a shader. This includes GPU instructions and metadata."
kindex: D3D12XBOX_SERIALIZE_SHADER
ms.author: mattbron
ms.topic: reference
edited: 07/03/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_SERIALIZE_SHADER (Xbox One family)  

Information for serializing a shader. This includes GPU instructions and metadata.  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_SERIALIZE_SHADER {  
    ID3DBlob* pGpuInstructions;  
    ID3DBlob* pMetaData;  
} D3D12XBOX_SERIALIZE_SHADER  
```
  
### Members  
  
*pGpuInstructions*  
Type: ID3DBlob*  
  
Outputs the serialized GPU instructions as a pointer to **ID3DBlob**. **pGpuInstructions** points to copies of the raw shader GPU instructions supplied by [ID3D12Device::SerializeGraphicsPipelineStateX](../interfaces/id3d12device/methods/id3d12device_serializegraphicspipelinestatex.md).  
  
*pMetaData*  
Type: ID3DBlob*  
  
Outputs the serialized metadata as a pointer to **ID3DBlob**. Some shaders might have a **pGpuInstructions** blob but not a corresponding **pMetaData** blob.
  
  
## Remarks  
  
This structure is used by the [D3D12XBOX_SERIALIZE_GRAPHICS_PIPELINE_STATE](./d3d12xbox_serialize_graphics_pipeline_state_xs.md) structure.  

For usage, see [SerializeGraphicsPipelineStateX](../interfaces/id3d12device/methods/id3d12device_serializegraphicspipelinestatex.md).  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  
  


