---
author: sdgmiller
title: "D3D12XBOX_SERIALIZE_FLAGS (Xbox One family)"
description: "Flags to control serializing Pipeline State objects."
kindex: D3D12XBOX_SERIALIZE_FLAGS
ms.author: mattbron
ms.topic: reference
edited: 07/12/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_SERIALIZE_FLAGS (Xbox One family)  

Flags to control serializing Pipeline State objects.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_SERIALIZE_FLAGS
{  
    D3D12XBOX_SERIALIZE_FLAGS_NONE = 0x0L,  
} D3D12XBOX_SERIALIZE_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_SERIALIZE_FLAGS_NONE | No flags. |  
  
## Remarks  
  
This enumeration is defined for the purposes of future expansion.

[SerializeGraphicsPipelineStateX](../interfaces/id3d12device/methods/id3d12device_serializegraphicspipelinestatex.md) and [SerializeComputePipelineStateX](../interfaces/id3d12device/methods/id3d12device_serializecomputepipelinestatex.md) use this enumeration.
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  

