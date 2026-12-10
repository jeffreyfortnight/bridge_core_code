---
author: sdgmiller
title: "D3D12XBOX_DESERIALIZE_COMPUTE_PIPELINE_STATE (Xbox One family)"
description: "Defines how to deserialize compute-pipeline state objects."
kindex: D3D12XBOX_DESERIALIZE_COMPUTE_PIPELINE_STATE
ms.author: mattbron
ms.topic: reference
edited: 07/06/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_DESERIALIZE_COMPUTE_PIPELINE_STATE (Xbox One family)  

Defines how to deserialize compute-pipeline state objects.

## Syntax  
  
```cpp
typedef struct D3D12XBOX_DESERIALIZE_COMPUTE_PIPELINE_STATE {  
    ID3D12RootSignature* pRootSignature;  
    void* pPacket;  
    SIZE_T PacketSize;  
    void* pMetaData;  
    SIZE_T MetaDataSize;  
    D3D12XBOX_DESERIALIZE_SHADER CS;  
} D3D12XBOX_DESERIALIZE_COMPUTE_PIPELINE_STATE  
```
  
### Members  
  
*pRootSignature*  
Type: ID3D12RootSignature*  
  
A pointer to the root signature object.  
  
*pPacket*  
Type: void*  
  
A pointer to the packet.  
  
*PacketSize*  
Type: SIZE_T  
  
The size of the packet.  
  
*pMetaData*  
Type: void*  
  
A pointer to the component pieces returned by a call to [SerializeGraphicsPipelineStateX](../interfaces/id3d12device/methods/id3d12device_serializegraphicspipelinestatex.md).  
  
*MetaDataSize*  
Type: SIZE_T  
  
The size of the metadata.  
  
*CS*  
Type: [D3D12XBOX_DESERIALIZE_SHADER](./d3d12xbox_deserialize_shader.md)  
  
A pointer to a **D3D12XBOX_DESERIALIZE_SHADER** structure that contains information on a previously serialized shader.

## Remarks

[DeserializeComputePipelineStateX](../interfaces/id3d12device/methods/id3d12device_deserializecomputepipelinestatex.md) uses this structure.
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  


