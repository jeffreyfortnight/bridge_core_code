---
author: sdgmiller
title: "D3D12XBOX_PIPELINE_STATE_INFORMATION_TYPE (Xbox Series consoles)"
description: "Specifies which type of data to retrieve for the PSO."
kindex: D3D12XBOX_PIPELINE_STATE_INFORMATION_TYPE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PIPELINE_STATE_INFORMATION_TYPE (Xbox Series consoles)  

Specifies which type of data to retrieve for the PSO.

## Syntax  
  
```cpp
enum D3D12XBOX_PIPELINE_STATE_INFORMATION_TYPE    
{  
    D3D12XBOX_PIPELINE_STATE_INFORMATION_TYPE_SCRATCH_SIZE_PER_WAVE_IN_UNITS_OF_256DW,  
    D3D12XBOX_PIPELINE_STATE_INFORMATION_TYPE_SYMBOL_TABLE,  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_PIPELINE_STATE_INFORMATION_TYPE_SCRATCH_SIZE_PER_WAVE_IN_UNITS_OF_256DW | How much scratch per wave is required in 1K increments  |  
| D3D12XBOX_PIPELINE_STATE_INFORMATION_TYPE_SYMBOL_TABLE | Get the symbol table   |  
  
## Remarks  
  
Compute shaders only, XDXR use.
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

