---
author: sdgmiller
title: "GetValidationFlagsX (Xbox Series consoles)"
description: "Retrieves the current set of validation flags for this resource."
kindex: ID3D12Resource::GetValidationFlagsX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Resource::GetValidationFlagsX (Xbox Series consoles)  

Retrieves the current set of validation flags for this resource.    

## Syntax  
  
```cpp
D3D12XBOX_RESOURCE_VALIDATION_FLAGS GetValidationFlagsX(  
)  
```  
  
### Parameters  
  
  
### Return value  
Type: D3D12XBOX_RESOURCE_VALIDATION_FLAGS
  
The currently set validation flags for this resource.
  
## Remarks  
  
This API is only functional with the validated graphics driver. Using the retail or instrumented driver, this API will always return D3D12XBOX_RESOURCE_VALIDATION_FLAG_NONE.
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12Resource](../gc\reference\graphics\d3d12_x\interfaces\id3d12resource/id3d12resource.md)

  
  


