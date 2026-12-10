---
author: sdgmiller
title: "D3D12XBOX_DCC_COMPRESSION_LEVEL (Xbox Series consoles)"
description: "Establishes the maximum unit size for Delta Color Compression (DCC)."
kindex: D3D12XBOX_DCC_COMPRESSION_LEVEL
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_DCC_COMPRESSION_LEVEL (Xbox Series consoles)  

Establishes the maximum unit size for Delta Color Compression (DCC) on Xbox Series consoles.

## Syntax  
  
```cpp
typedef enum D3D12XBOX_DCC_COMPRESSION_LEVEL    
{  
    D3D12XBOX_DCC_COMPRESSION_LEVEL_64B = 0,  
    D3D12XBOX_DCC_COMPRESSION_LEVEL_128B_TEXTURE_COMPATIBLE = 1,  
    D3D12XBOX_DCC_COMPRESSION_LEVEL_256B = 2,  
    D3D12XBOX_DCC_COMPRESSION_LEVEL_DEFAULT = 3,  
} D3D12XBOX_DCC_COMPRESSION_LEVEL  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_DCC_COMPRESSION_LEVEL_64B | Establishes the maximum DCC unit size as 64 of 256 bytes.  |  
| D3D12XBOX_DCC_COMPRESSION_LEVEL_128B_TEXTURE_COMPATIBLE | Establishes the maximum DCC unit size as 128 of 256 bytes. This is the only supported value for compatibility with texture caches on Xbox Series consoles. |  
| D3D12XBOX_DCC_COMPRESSION_LEVEL_256B | Establishes the maximum DCC unit size as 256 of 256 bytes; that is, the compression can span all four segments. |  
| D3D12XBOX_DCC_COMPRESSION_LEVEL_DEFAULT | Instructs the driver to apply the maximum amount of compression allowed by the surface format. |  
  
## Remarks  
  
`D3D12XBOX_DCC_COMPRESSION_LEVEL` is used in the `D3D12XBOX_DCC_OPTIONS` structure. 
This structure is passed to [CreateCommittedResourceX](../../d3d12_x/interfaces/id3d12device/methods/id3d12device_createcommittedresourcex.md) or [CreateComponentPlacedResourceX1](../../d3d12_x/interfaces/id3d12device/methods/id3d12device_createcomponentplacedresourcex1.md) to create texture resources. 
For more information about the `D3D12XBOX_DCC_OPTIONS` structure, see [D3D12XBOX_DCC_OPTIONS](../../d3d12_x/structs/d3d12xbox_dcc_options.md). 
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

