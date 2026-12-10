---
author: sdgmiller
title: "ID3D12StateObjectProperties::GetInformationX (Xbox Series consoles)"
description: "XDXR specific extension that allows querying some post-link parameters of the DXR RTPSO."
kindex: ID3D12StateObjectProperties::GetInformationX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12StateObjectProperties::GetInformationX (Xbox Series consoles)  

XDXR specific extension that allows querying some post-link parameters of the DXR RTPSO.

## Syntax  
  
```cpp
void GetInformationX(  
         UINT64 Flags,  
         D3D12XBOX_RAYTRACING_INFORMATION* pOutputinfo  
)  
```  
  
### Parameters  
  
*Flags* &nbsp;&nbsp;  
Type: UINT64  
  
Use a 0
  
*pOutputinfo* &nbsp;&nbsp;\_Out\_  
Type: [D3D12XBOX_RAYTRACING_INFORMATION*](../../../structs/d3d12xbox_raytracing_information.md)  
  
Returned parameters
  
### Return value  
Type: void
  
  
## Remarks  
  
Used by XDXR for internal reporting
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12StateObjectProperties](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12StateObject/id3d12stateobject.md)

  
  


