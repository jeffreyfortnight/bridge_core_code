---
author: sdgmiller
title: "D3D12XBOX_RAYTRACING_OPTIONS_TRAVERSE_TYPE (Xbox Series consoles)"
description: "Debug overrides during RTPSO create."
kindex: D3D12XBOX_RAYTRACING_OPTIONS_TRAVERSE_TYPE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_RAYTRACING_OPTIONS_TRAVERSE_TYPE (Xbox Series consoles)  

Debug overrides during RTPSO create.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_RAYTRACING_OPTIONS_TRAVERSE_TYPE    
{  
    D3D12XBOX_RAYTRACING_OPTIONS_TRAVERSE_TYPE_TRAVERSE_DEFAULT = 0,  
    D3D12XBOX_RAYTRACING_OPTIONS_TRAVERSE_TYPE_TRAVERSE_ALWAYS_HIT = 1,  
    D3D12XBOX_RAYTRACING_OPTIONS_TRAVERSE_TYPE_TRAVERSE_FORCE_ANYHIT = 2  
} D3D12XBOX_RAYTRACING_OPTIONS_TRAVERSE_TYPE  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_RAYTRACING_OPTIONS_TRAVERSE_TYPE_TRAVERSE_DEFAULT | No change from the defult traversal type  |  
| D3D12XBOX_RAYTRACING_OPTIONS_TRAVERSE_TYPE_TRAVERSE_ALWAYS_HIT | Make RTPSO always assume a hit |  
| D3D12XBOX_RAYTRACING_OPTIONS_TRAVERSE_TYPE_TRAVERSE_FORCE_ANYHIT | Make RTPSO force anyhit support on |  
  
## Remarks  
  
  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

