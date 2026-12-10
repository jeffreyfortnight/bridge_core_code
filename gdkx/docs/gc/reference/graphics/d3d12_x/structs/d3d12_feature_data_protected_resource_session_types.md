---
author: sdgmiller
title: "D3D12_FEATURE_DATA_PROTECTED_RESOURCE_SESSION_TYPES (Xbox One family)"
description: "Indicates a list of protected resource session types."
kindex: D3D12_FEATURE_DATA_PROTECTED_RESOURCE_SESSION_TYPES
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_FEATURE_DATA_PROTECTED_RESOURCE_SESSION_TYPES (Xbox One family)  

Indicates a list of protected resource session types.  

## Syntax  

```cpp
struct D3D12_FEATURE_DATA_PROTECTED_RESOURCE_SESSION_TYPES {
  UINT NodeIndex;
  UINT Count;
  GUID * pTypes;
}
```

## Members  

`NodeIndex`  
Type: UINT  

An input parameter which, in multi-adapter operation, indicates which physical adapter of the device this operation applies to.  

`Count`  
Type: UINT  

An input parameter indicating the size of the pTypes array. This must match the count returned through the `D3D12_FEATURE_PROTECTED_RESOURCE_SESSION_TYPE_COUNT` query.  

`pTypes`  
Type: GUID *  

An output parameter containing an array populated with the supported protected resource session types.  

## Requirements  

Header: d3d12_x.h  

## See also  

[d3d12_x members](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  

