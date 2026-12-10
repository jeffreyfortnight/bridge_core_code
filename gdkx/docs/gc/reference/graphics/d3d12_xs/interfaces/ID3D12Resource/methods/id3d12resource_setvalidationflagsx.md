---
author: sdgmiller
title: "SetValidationFlagsX (Xbox Series consoles)"
description: "Sets new validation flags for this resource."
kindex: ID3D12Resource::SetValidationFlagsX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Resource::SetValidationFlagsX (Xbox Series consoles)  

Sets new validation flags for this resource.  

## Syntax  
  
```cpp
void SetValidationFlagsX(  
         D3D12XBOX_RESOURCE_VALIDATION_FLAGS Flags  
)  
```  
  
### Parameters  
  
*Flags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_RESOURCE_VALIDATION_FLAGS](../../../enums/d3d12xbox_resource_validation_flags.md)  
  
A combination of validation flags from the D3D12XBOX_RESOURCE_VALIDATION_FLAGS enumeration.  
  
### Return value  

None
  
## Remarks  
  
This API is only functional with the validated graphics driver. With the retail and instrumented drivers, this API has no effect.

The validation behavior of this resource is immediately changed upon setting new flags with this API, without any thread synchronization.  If any validation is currently in progress due to executed command lists, validation may not be performed correctly. It is recommended to use this API to change validation flags right after the resource is created.
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12Resource](../gc\reference\graphics\d3d12_x\interfaces\id3d12resource/id3d12resource.md)

  
  


