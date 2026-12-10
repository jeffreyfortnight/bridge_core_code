---
author: sdgmiller
title: "SetDriverHintX (Xbox One family)"
description: "Sets a driver hint for Xbox One."
kindex:
- ID3D12Device::SetDriverHintX
- SetDriverHintX
ms.author: mattbron
ms.topic: reference
edited: 07/13/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::SetDriverHintX (Xbox One family)  

Sets a driver hint for Xbox One.

## Syntax  
  
```cpp
HRESULT SetDriverHintX(  
         UINT Feature,  
         UINT Value  
)  
```  
  
### Parameters  
  
*Feature* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
A feature to set a hint for, such as tracking of memory statistics, as a bitwise-OR'd combination of [D3D12_FEATURE](https://learn.microsoft.com/windows/desktop/api/d3d12/ne-d3d12-d3d12_feature) enumeration constants.  

*Value* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The value of the hint for the feature. 1 indicates that the driver is to enable the feature, and 0 indicates that the driver is not to enable the feature.  
  
### Return value

Type: HRESULT
  
One of the [Direct3D 12 return codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)


