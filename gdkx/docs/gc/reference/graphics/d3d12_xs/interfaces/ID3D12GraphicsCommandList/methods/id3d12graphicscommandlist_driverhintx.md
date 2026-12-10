---
author: sdgmiller
title: "DriverHintX (Xbox Series consoles)"
description: "Sets a driver hint"
kindex: ID3D12GraphicsCommandList::DriverHintX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::DriverHintX (Xbox Series consoles)  

Sets a driver hint.    

## Syntax  
  
```cpp
UINT64 DriverHintX(  
         UINT64 feature,  
         UINT64 value  
)  
```  
  
### Parameters  
  
*feature* &nbsp;&nbsp;\_In\_  
Type: UINT64  
  
A feature to set a hint for, such as tracking of memory statistics, as a bitwise-OR'd combination of [D3D12_FEATURE](https://learn.microsoft.com/windows/desktop/api/d3d12/ne-d3d12-d3d12_feature) enumeration constants.    
  
*value* &nbsp;&nbsp;\_In\_  
Type: UINT64  
  
The value of the hint for the feature. 1 indicates that the driver is to enable the feature, and 0 indicates that the driver is not to enable the feature.    
  
  
### Return value  
Type: UINT64
  
One of the [Direct3D 12 return codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).  
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12GraphicsCommandList](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)

  
  


