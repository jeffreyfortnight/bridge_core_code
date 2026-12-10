---
author: sdgmiller
title: "D3D12XBOX_DCC_OPTIONS (Xbox One family)"
description: "Establishes the DCC configuration options for a resource description."
kindex: D3D12XBOX_DCC_OPTIONS
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_DCC_OPTIONS (Xbox One family)  

Establishes the DCC configuration options for a resource description.  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_DCC_OPTIONS {  
    D3D12XBOX_DCC_COMPRESSION_LEVEL CompressionLevel;  
    D3D12XBOX_DCC_COLOR_TRANSFORM ColorTransform;  
} D3D12XBOX_DCC_OPTIONS  
```
  
### Members  
  
*CompressionLevel*  
Type: [D3D12XBOX_DCC_COMPRESSION_LEVEL](../enums/d3d12xbox_dcc_compression_level.md)  
  
Specifies the maximum Delta Color Compression (DCC) unit size.  
  
*ColorTransform*  
Type: [D3D12XBOX_DCC_COLOR_TRANSFORM](../enums/d3d12xbox_dcc_color_transform.md)  
  
Specifies the color transformation performed before DCC.  
  
## Remarks  
  
The [D3D12XBOX_RESOURCE_DESC](./d3d12xbox_resource_desc.md) structure uses this structure.  

This structure allows for fine-grained control over the DCC options in Xbox One X hardware, when you create a texture resource by calling [CreateCommittedResourceX](../interfaces/id3d12device/methods/id3d12device_createcommittedresourcex.md) or [CreateComponentPlacedResourceX1](../interfaces/id3d12device/methods/id3d12device_createcomponentplacedresourcex1.md).  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  


