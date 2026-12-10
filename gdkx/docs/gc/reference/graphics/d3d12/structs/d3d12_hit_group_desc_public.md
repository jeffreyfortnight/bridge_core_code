---
author: sdgmiller
title: "D3D12_HIT_GROUP_DESC (Xbox Series consoles)"
description: "Describes a raytracing hit group state subobject that can be included in a state object."
kindex: D3D12_HIT_GROUP_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_hit_group_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_HIT_GROUP_DESC (Xbox Series consoles)  


Describes a raytracing hit group state subobject that can be included in a state object.



## Syntax

```cpp
typedef struct D3D12_HIT_GROUP_DESC
{
    LPCWSTR HitGroupExport;
    D3D12_HIT_GROUP_TYPE Type;
    LPCWSTR AnyHitShaderImport;
    LPCWSTR ClosestHitShaderImport;
    LPCWSTR IntersectionShaderImport;
} D3D12_HIT_GROUP_DESC
```

### Members
*HitGroupExport*  
Type: LPCWSTR

The name of the hit group.


*Type*  
Type: D3D12_HIT_GROUP_TYPE

A value from the [D3D12_HIT_GROUP_TYPE](../enums/d3d12_hit_group_type_public.md) enumeration specifying the type of the hit group.


*AnyHitShaderImport*  
Type: LPCWSTR

Optional name of the any-hit shader associated with the hit group. This field can be used with all hit group types.


*ClosestHitShaderImport*  
Type: LPCWSTR

Optional name of the closest-hit shader associated with the hit group. This field can be used with all hit group types.


*IntersectionShaderImport*  
Type: LPCWSTR

Optional name of the intersection shader associated with the hit group.  This field can only be used with hit groups of type procedural primitive.

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles
