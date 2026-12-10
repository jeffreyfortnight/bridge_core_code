---
author: sdgmiller
title: "D3D12XBOX_BIN_MAPPING_MODE (Xbox Series consoles)"
description: "Deferred Primitive Batch Binning mapping mode."
kindex: D3D12XBOX_BIN_MAPPING_MODE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_BIN_MAPPING_MODE (Xbox Series consoles)  

Deferred Primitive Batch Binning mapping mode.    

## Syntax  
  
```cpp
typedef enum D3D12XBOX_BIN_MAPPING_MODE    
{  
    D3D12XBOX_BIN_MAPPING_MODE_NONE = 0,  
    D3D12XBOX_BIN_MAPPING_MODE_RENDER_TARGET_ARRAY_INDEX = 1,  
    D3D12XBOX_BIN_MAPPING_MODE_POPS = 2,  
} D3D12XBOX_BIN_MAPPING_MODE  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_BIN_MAPPING_MODE_NONE | None   |  
| D3D12XBOX_BIN_MAPPING_MODE_RENDER_TARGET_ARRAY_INDEX | Render Target Array Index   |  
| D3D12XBOX_BIN_MAPPING_MODE_POPS | Primitive Order Pixel Shading   |  
  
## Remarks  
  
Defines the Bin sorter remapping mode.
- Primitive Order Pixel Shading (POPS) mode used to maximize non overlap.
- Render Target Array Index mode indicates to use as many bits as possible.
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

