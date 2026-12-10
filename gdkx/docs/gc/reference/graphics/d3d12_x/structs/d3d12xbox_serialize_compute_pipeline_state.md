---
author: sdgmiller
title: "D3D12XBOX_SERIALIZE_COMPUTE_PIPELINE_STATE (Xbox One family)"
description: "Contains information for deserializing a previously serialized compute-pipeline state object."
kindex: D3D12XBOX_SERIALIZE_COMPUTE_PIPELINE_STATE
ms.author: mattbron
ms.topic: reference
edited: 07/17/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_SERIALIZE_COMPUTE_PIPELINE_STATE (Xbox One family)  

Contains information for deserializing a previously serialized compute-pipeline state object.  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_SERIALIZE_COMPUTE_PIPELINE_STATE {  
    ID3DBlob* pPacket;  
    ID3DBlob* pMetaData;  
    D3D12XBOX_SERIALIZE_SHADER CS;  
} D3D12XBOX_SERIALIZE_COMPUTE_PIPELINE_STATE  
```
  
### Members  
  
*pPacket*  
Type: ID3DBlob*  
  
Pointer to the packet.  
  
*pMetaData*  
Type: ID3DBlob*  
  
Points to the component pieces supplied by [ID3D12Device::SerializeGraphicsPipelineStateX](../interfaces/id3d12device/methods/id3d12device_serializegraphicspipelinestatex.md). Direct3D 12.x makes copies of this data to enable the caller to overwrite that memory as soon as the call is completed.  
  
*CS*  
Type: [D3D12XBOX_SERIALIZE_SHADER](./d3d12xbox_serialize_shader.md)  
  
A **D3D12XBOX_SERIALIZE_SHADER** structure that contains information for serializing a shader. This includes GPU instructions and metadata.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  
  


