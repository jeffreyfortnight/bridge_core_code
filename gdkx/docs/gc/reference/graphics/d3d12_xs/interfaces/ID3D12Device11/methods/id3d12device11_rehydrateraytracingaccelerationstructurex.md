---
author: stanard
title: "RehydrateRaytracingAccelerationStructureX (Xbox Series consoles)"
description: "Use the CPU to rehydrate a raytracing acceleration structure."
kindex:
- ID3D12Device11::RehydrateRaytracingAccelerationStructureX
- RehydrateRaytracingAccelerationStructureX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: 02/07/2023
permissioned-type: secret
---

# RehydrateRaytracingAccelerationStructureX (Xbox Series consoles)  

Use the CPU to rehydrate a raytracing acceleration structure.  

## Syntax  
  
```cpp
HRESULT RehydrateRaytracingAccelerationStructureX(  
    _In_ const D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC* pDesc  
)  
```  
  
### Parameters  
  
*pDesc* &nbsp;&nbsp;\_In\_  
Type: [const D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC*](../gc\reference\graphics\d3d12\interfaces\id3d12graphicscommandlist4\methods/id3d12graphicscommandlist4_buildraytracingaccelerationstructure_public.md)  
  
The full build description as was originally used to create the acceleration structure.  
  
### Return value

Type: HRESULT

Successful rehydration will be indicated by S_OK. An incorrectly formatted build descriptor or an invalid acceleration structure will return E_INVALIDARG.

## Remarks

This API requires having opted into the raytracing driver at device creation. Once rehydrated, the operation cannot be repeated.  
  
To dehydrate an acceleration structure at creation time, specify the build flag, D3D12XBOX_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_DEHYDRATE. This flag is only respected by the offline device driver.  
  
## Requirements  
  
**Header:** d3d12_xs.h
  
**Library:** d3d12_xs.lib
  
**Supported platforms:** Xbox Series consoles
  
## See also

[ID3D12Device11](./id3d12device11_rehydrateraytracingaccelerationstructurex.md)



