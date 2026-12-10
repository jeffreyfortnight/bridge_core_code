---
author: sdgmiller
title: "D3D12_FEATURE_DATA_PROTECTED_RESOURCE_SESSION_TYPE_COUNT (Xbox Series consoles)"
description: "Indicates a count of protected resource session types."
kindex: D3D12_FEATURE_DATA_PROTECTED_RESOURCE_SESSION_TYPE_COUNT
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_FEATURE_DATA_PROTECTED_RESOURCE_SESSION_TYPE_COUNT (Xbox Series consoles)  

Indicates a count of protected resource session types.  

## Syntax  

```cpp
struct D3D12_FEATURE_DATA_PROTECTED_RESOURCE_SESSION_TYPE_COUNT {
  UINT NodeIndex;
  UINT Count;
}
```

## Members  

`NodeIndex`  
Type: UINT  

An input parameter which, in multi-adapter operation, indicates which physical adapter of the device this operation applies to.  

`Count`  
Type: UINT  

An output parameter containing the number of protected resource session types supported by the driver.  

## Requirements  

Header: d3d12_xs.h  

## See also  

[d3d12_xs members](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

