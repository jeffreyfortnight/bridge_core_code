---
author: sdgmiller
title: "GetPlacementDescX (Xbox One family)"
description: "Gets the placement description for this resource, as a D3D12_RESOURCE_DESC structure."
kindex:
- ID3D12Resource::GetPlacementDescX
- GetPlacementDescX
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Resource::GetPlacementDescX (Xbox One family)  

Gets the placement description for this resource.  

## Syntax  
  
```cpp
D3D12_RESOURCE_DESC GetPlacementDescX(  
)  
```  
  
### Parameters  
  
### Return value

Type: [D3D12_RESOURCE_DESC](https://learn.microsoft.com/windows/win32/api/d3d12/ns-d3d12-d3d12_resource_desc)
  
The placement description for this resource.  
  
## Remarks  
  
This method calls [GetDesc](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12resource-getdesc) and includes the alignment and layout.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12Resource](../gc\reference\graphics\d3d12_x\interfaces\id3d12resource/id3d12resource.md)

