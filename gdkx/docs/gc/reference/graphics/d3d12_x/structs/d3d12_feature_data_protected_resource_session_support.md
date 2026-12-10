---
author: sdgmiller
title: "D3D12_FEATURE_DATA_PROTECTED_RESOURCE_SESSION_SUPPORT (Xbox One family)"
description: "Indicates the level of support for protected resource sessions."
kindex: D3D12_FEATURE_DATA_PROTECTED_RESOURCE_SESSION_SUPPORT
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_FEATURE_DATA_PROTECTED_RESOURCE_SESSION_SUPPORT (Xbox One family)  

Indicates the level of support for protected resource sessions.  

## Syntax  

```cpp
struct D3D12_FEATURE_DATA_PROTECTED_RESOURCE_SESSION_SUPPORT {
  UINT NodeIndex;
  D3D12_PROTECTED_RESOURCE_SESSION_SUPPORT_FLAGS Support;
}
```

## Members  

`NodeIndex`  
Type: UINT  

An input field, indicating the adapter index to query.  

`Support`  
Type: D3D12_PROTECTED_RESOURCE_SESSION_SUPPORT_FLAGS  

See [D3D12_PROTECTED_RESOURCE_SESSION_SUPPORT_FLAGS](https://learn.microsoft.com/windows/win32/api/d3d12/ne-d3d12-d3d12_protected_resource_session_support_flags)  

## Requirements  

Header: d3d12_x.h  

## See also  

[d3d12_x members](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  

