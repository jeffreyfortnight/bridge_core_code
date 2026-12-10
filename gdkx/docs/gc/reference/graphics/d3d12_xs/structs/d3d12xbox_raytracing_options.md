---
author: sdgmiller
title: "D3D12XBOX_RAYTRACING_OPTIONS (Xbox Series consoles)"
description: "Decsribes extended options that can be set on an RTPSO.  "
kindex: D3D12XBOX_RAYTRACING_OPTIONS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_RAYTRACING_OPTIONS (Xbox Series consoles)  

Decsribes extended options that can be set on an RTPSO.

## Syntax  
  
```cpp
typedef struct D3D12XBOX_RAYTRACING_OPTIONS {  
    D3D12XBOX_RAYTRACING_OPTIONS_TRAVERSE_TYPE traverseType : 4;  
    BOOL shortStack : 1;  
} D3D12XBOX_RAYTRACING_OPTIONS  
```
  
### Members  
  
*traverseType*  
Type: [D3D12XBOX_RAYTRACING_OPTIONS_TRAVERSE_TYPE](../enums/d3d12xbox_raytracing_options_traverse_type.md)  
  
Type of the traversal override
  
*shortStack*  
Type: BOOL  
  
Whethre to use short-stack traversal (deprecated)
  
## Remarks  

In use by XDXR internally
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

