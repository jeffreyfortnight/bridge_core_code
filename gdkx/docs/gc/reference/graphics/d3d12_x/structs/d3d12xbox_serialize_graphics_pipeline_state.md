---
author: sdgmiller
title: "D3D12XBOX_SERIALIZE_GRAPHICS_PIPELINE_STATE (Xbox One family)"
description: "Information for serializing a graphics Pipeline State Object."
kindex: D3D12XBOX_SERIALIZE_GRAPHICS_PIPELINE_STATE
ms.author: mattbron
ms.topic: reference
edited: 07/03/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_SERIALIZE_GRAPHICS_PIPELINE_STATE (Xbox One family)  

Information for serializing a graphics Pipeline State Object.  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_SERIALIZE_GRAPHICS_PIPELINE_STATE {  
    ID3DBlob* pPacket;  
    ID3DBlob* pMetaData;  
    D3D12XBOX_SERIALIZE_SHADER PS;  
    D3D12XBOX_SERIALIZE_SHADER VS;  
    D3D12XBOX_SERIALIZE_SHADER GS;  
    D3D12XBOX_SERIALIZE_SHADER ES;  
    D3D12XBOX_SERIALIZE_SHADER HS;  
    D3D12XBOX_SERIALIZE_SHADER LS;  
} D3D12XBOX_SERIALIZE_GRAPHICS_PIPELINE_STATE  
```
  
### Members  
  
*pPacket*  
Type: ID3DBlob*  
  
The packet as a pointer to an **ID3DBlob**. It points to the component pieces supplied by [ID3D12Device::SerializeGraphicsPipelineStateX](../interfaces/id3d12device/methods/id3d12device_serializegraphicspipelinestatex.md). D3D12.x makes copies of this data to enable the caller to overwrite that memory as soon as the call is completed.  
  
*pMetaData*  
Type: ID3DBlob*  
  
The metadata as a pointer to an **ID3DBlob**. It points to the component pieces supplied by [ID3D12Device::SerializeGraphicsPipelineStateX](../interfaces/id3d12device/methods/id3d12device_serializegraphicspipelinestatex.md). D3D12.x makes copies of this data to enable the caller to overwrite that memory as soon as the call is completed.  
  
*PS*  
Type: [D3D12XBOX_SERIALIZE_SHADER](./d3d12xbox_serialize_shader.md)  
  
The serialized pixel shader as a **D3D12XBOX_SERIALIZE_SHADER** structure.  
  
*VS*  
Type: [D3D12XBOX_SERIALIZE_SHADER](./d3d12xbox_serialize_shader.md)  
  
The serialized vertex shader as a **D3D12XBOX_SERIALIZE_SHADER** structure.  
  
*GS*  
Type: [D3D12XBOX_SERIALIZE_SHADER](./d3d12xbox_serialize_shader.md)  
  
The serialized geometry shader as a **D3D12XBOX_SERIALIZE_SHADER** structure.  
  
*ES*  
Type: [D3D12XBOX_SERIALIZE_SHADER](./d3d12xbox_serialize_shader.md)  
  
The serialized export shader as a **D3D12XBOX_SERIALIZE_SHADER** structure.  
  
*HS*  
Type: [D3D12XBOX_SERIALIZE_SHADER](./d3d12xbox_serialize_shader.md)  
  
The serialized hull shader as a **D3D12XBOX_SERIALIZE_SHADER** structure.  
  
*LS*  
Type: [D3D12XBOX_SERIALIZE_SHADER](./d3d12xbox_serialize_shader.md)  
  
The serialized load shader as a **D3D12XBOX_SERIALIZE_SHADER** structure.  
  
## Remarks  
  
This structure is used by [ID3D12Device::SerializeGraphicsPipelineStateX](../interfaces/id3d12device/methods/id3d12device_serializegraphicspipelinestatex.md).  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  
  


