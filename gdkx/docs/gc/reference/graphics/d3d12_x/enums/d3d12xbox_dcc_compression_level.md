---
author: sdgmiller
title: "D3D12XBOX_DCC_COMPRESSION_LEVEL (Xbox One family)"
description: "Establishes the maximum unit size for Delta Color Compression (DCC)."
kindex: D3D12XBOX_DCC_COMPRESSION_LEVEL
ms.author: mattbron
ms.topic: reference
edited: 07/25/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_DCC_COMPRESSION_LEVEL (Xbox One family)  
  
Establishes the maximum unit size for Delta Color Compression (DCC).  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_DCC_COMPRESSION_LEVEL
{  
    D3D12XBOX_DCC_COMPRESSION_LEVEL_64B_TEXTURE_COMPATIBLE = 0,  
    D3D12XBOX_DCC_COMPRESSION_LEVEL_128B = 1,  
    D3D12XBOX_DCC_COMPRESSION_LEVEL_256B = 2,  
    D3D12XBOX_DCC_COMPRESSION_LEVEL_DEFAULT = 3,  
} D3D12XBOX_DCC_COMPRESSION_LEVEL  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_DCC_COMPRESSION_LEVEL_64B_TEXTURE_COMPATIBLE | Establishes the maximum DCC unit size as 64 of 256 bytes. This is the only supported value for compatibility with texture caches. |  
| D3D12XBOX_DCC_COMPRESSION_LEVEL_128B | Establishes the maximum DCC unit size as 128 of 256 bytes; that is, the compression can span two segments. |  
| D3D12XBOX_DCC_COMPRESSION_LEVEL_256B | Establishes the maximum DCC unit size as 256 of 256 bytes; that is, the compression can span all four segments. |  
| D3D12XBOX_DCC_COMPRESSION_LEVEL_DEFAULT | Instructs the driver to apply the maximum amount of compression allowed by the surface format. |  
  
## Remarks  
  
`D3D12XBOX_DCC_COMPRESSION_LEVEL` is used in the `D3D12XBOX_DCC_OPTIONS` structure. 
This structure is passed to [CreateCommittedResourceX](../interfaces/id3d12device/methods/id3d12device_createcommittedresourcex.md) or [CreateComponentPlacedResourceX1](../interfaces/id3d12device/methods/id3d12device_createcomponentplacedresourcex1.md) to create texture resources. 
For more information about the `D3D12XBOX_DCC_OPTIONS` structure, see [D3D12XBOX_DCC_OPTIONS](../structs/d3d12xbox_dcc_options.md). 
  
## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also  
  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  

