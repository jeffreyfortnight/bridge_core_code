---
author: sdgmiller
title: "D3D12XBOX_DESERIALIZE_GRAPHICS_PIPELINE_STATE (Xbox Series consoles)"
description: "Contains information for deserializing a previously serialized graphics-pipeline state object."
kindex: D3D12XBOX_DESERIALIZE_GRAPHICS_PIPELINE_STATE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_DESERIALIZE_GRAPHICS_PIPELINE_STATE (Xbox Series consoles)  

Contains information for deserializing a previously serialized graphics-pipeline state object. 

## Syntax  
  
```cpp
typedef struct D3D12XBOX_DESERIALIZE_GRAPHICS_PIPELINE_STATE {  
    ID3D12RootSignature* pRootSignature;  
    void* pPacket;  
    SIZE_T PacketSize;  
    void* pMetaData;  
    SIZE_T MetaDataSize;  
    D3D12XBOX_DESERIALIZE_SHADER PS;  
    D3D12XBOX_DESERIALIZE_SHADER VS;  
    D3D12XBOX_DESERIALIZE_SHADER GS;  
    D3D12XBOX_DESERIALIZE_SHADER ES;  
    D3D12XBOX_DESERIALIZE_SHADER HS;  
    D3D12XBOX_DESERIALIZE_SHADER LS;  
    D3D12XBOX_DESERIALIZE_SHADER FS;  
} D3D12XBOX_DESERIALIZE_GRAPHICS_PIPELINE_STATE  
```
  
### Members  
  
*pRootSignature*  
Type: ID3D12RootSignature*  
  
A pointer to a **ID3D12RootSignature** object contains the root signature. **pRootSignature** must point to a root signature of the same form as the one with which the original serialized graphics-pipeline state object was created; if it doesn't, an error will result.
    
*pPacket*  
Type: void*  
  
A pointer to the component pieces supplied by [DeserializeGraphicsPipelineStateX](../../d3d12_x/interfaces/id3d12device/methods/id3d12device_deserializegraphicspipelinestatex.md). Direct3D 12.XS makes copies of this data to enable the caller to overwrite that memory as soon as the call is completed.  
  
*PacketSize*  
Type: SIZE_T  
  
The size of a packet.  
  
*pMetaData*  
Type: void*  
  
A pointer to the component pieces returned by a call to [DeserializeGraphicsPipelineStateX](../../d3d12_x/interfaces/id3d12device/methods/id3d12device_deserializegraphicspipelinestatex.md). Direct3D 12.XS makes copies of this data to enable the caller to overwrite that memory as soon as the call is completed.  
  
*MetaDataSize*  
Type: SIZE_T  
  
The size of the metadata.  
  
*PS*  
Type: [D3D12XBOX_DESERIALIZE_SHADER](../../d3d12_x/structs/d3d12xbox_deserialize_shader.md)  
  
 A **D3D12XBOX_DESERIALIZE_SHADER** structure that defines the pixel shader.  
  
*VS*  
Type: [D3D12XBOX_DESERIALIZE_SHADER](../../d3d12_x/structs/d3d12xbox_deserialize_shader.md)  
  
 A **D3D12XBOX_DESERIALIZE_SHADER** structure that defines the vertex shader.  
  
*GS*  
Type: [D3D12XBOX_DESERIALIZE_SHADER](../../d3d12_x/structs/d3d12xbox_deserialize_shader.md)  
  
 A **D3D12XBOX_DESERIALIZE_SHADER** structure that defines the geometry shader.  
  
*ES*  
Type: [D3D12XBOX_DESERIALIZE_SHADER](../../d3d12_x/structs/d3d12xbox_deserialize_shader.md)  
  
 A **D3D12XBOX_DESERIALIZE_SHADER** structure that defines the export shader.  
  
*HS*  
Type: [D3D12XBOX_DESERIALIZE_SHADER](../../d3d12_x/structs/d3d12xbox_deserialize_shader.md)  
  
 A **D3D12XBOX_DESERIALIZE_SHADER** structure that defines the hull shader.  
  
*LS*  
Type: [D3D12XBOX_DESERIALIZE_SHADER](../../d3d12_x/structs/d3d12xbox_deserialize_shader.md)  
  
a **D3D12XBOX_DESERIALIZE_SHADER** structure that defines the load shader.  
  
*FS*  
Type: [D3D12XBOX_DESERIALIZE_SHADER](../../d3d12_x/structs/d3d12xbox_deserialize_shader.md)  
  
a **D3D12XBOX_DESERIALIZE_SHADER** structure that defines the fetch shader.  
  
## Remarks  
  
[DeserializeGraphicsPipelineStateX](../../d3d12_x/interfaces/id3d12device/methods/id3d12device_deserializegraphicspipelinestatex.md) uses this structure.
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

