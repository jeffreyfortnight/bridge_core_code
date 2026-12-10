---
author: sdgmiller
title: "D3D12XBOX_RAYTRACING_INFORMATION_EXPORT_TABLE (Xbox Series consoles)"
description: "Used to enumerate the exports of an RTPSO."
kindex: D3D12XBOX_RAYTRACING_INFORMATION_EXPORT_TABLE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_RAYTRACING_INFORMATION_EXPORT_TABLE (Xbox Series consoles)  

Used to enumerate the exports of an RTPSO.    

## Syntax  
  
```cpp
typedef struct D3D12XBOX_RAYTRACING_INFORMATION_EXPORT_TABLE {  
    const D3D12XBOX_RAYTRACING_INFORMATION_EXPORT* pExports;  
    UINT NumExports;  
} D3D12XBOX_RAYTRACING_INFORMATION_EXPORT_TABLE  
```
  
### Members  
  
*pExports*  
Type: const [D3D12XBOX_RAYTRACING_INFORMATION_EXPORT*](./d3d12xbox_raytracing_information.md)  
  
A pointer to an array of [D3D12XBOX_RAYTRACING_INFORMATION_EXPORT](./d3d12xbox_raytracing_information.md) stuctures.
  
*NumExports*  
Type: UINT  
  
the number of [D3D12XBOX_RAYTRACING_INFORMATION_EXPORT](./d3d12xbox_raytracing_information.md) stuctures pointed to by pExports.
  
## Requirements  
  
**Header:** d3d12_xs.h
  
**Supported Platforms**: Xbox Series consoles
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  
  
  


