---
author: sdgmiller
title: "D3D12XBOX_BINNING_MODE (Xbox Series consoles)"
description: "Defines the Deferred Primitive Batch Binning (DPBB) mode."
kindex:
- D3D12XBOX_BINNING_MODE
- DPBB, D3D12XBOX_BINNING_MODE
- Deferred Primitive Batch Binning, D3D12XBOX_BINNING_MODE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_BINNING_MODE (Xbox Series consoles)  

Defines the Deferred Primitive Batch Binning (DPBB) mode.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_BINNING_MODE    
{  
    D3D12XBOX_BINNING_MODE_BINNING_ALLOWED = 0,  
    D3D12XBOX_BINNING_MODE_FORCE_BINNING_ON = 1,  
    D3D12XBOX_BINNING_MODE_DISABLE_BINNING_USE_NEW_SC = 2,  
    D3D12XBOX_BINNING_MODE_DISABLE_BINNING_USE_LEGACY_SC = 3,  
} D3D12XBOX_BINNING_MODE  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_BINNING_MODE_BINNING_ALLOWED | Binning allowed (automatic).   |  
| D3D12XBOX_BINNING_MODE_FORCE_BINNING_ON | Binning is forced on.   |  
| D3D12XBOX_BINNING_MODE_DISABLE_BINNING_USE_NEW_SC | Disable DPBB and use the new Scan Converter.   |  
| D3D12XBOX_BINNING_MODE_DISABLE_BINNING_USE_LEGACY_SC | Disable DPBB and use the legacy Scan Converter.   |  
  
## Remarks  
  
Default value is D3D12XBOX_BINNING_MODE_DISABLE_BINNING_USE_NEW_SC.

The choice of DPBB disabled mode will affect the ordering of how Pixels are processed.

- The new Scan Converter will walk pixels from right to left in rows from the top of the target to the bottom.
- The legacy Scan Converter will walk pixels in columns from top to bottom with the columns processed from left to right across the target.
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

