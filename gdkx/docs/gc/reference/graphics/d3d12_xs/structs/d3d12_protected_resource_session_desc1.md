---
author: sdgmiller
title: "D3D12_PROTECTED_RESOURCE_SESSION_DESC1 (Xbox Series consoles)"
description: "Describes flags for a protected resource session, per adapter."
kindex: D3D12_PROTECTED_RESOURCE_SESSION_DESC1
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_PROTECTED_RESOURCE_SESSION_DESC1 (Xbox Series consoles)  

Describes flags for a protected resource session, per adapter.  This is not supported on Xbox Series consoles.

## Syntax  
  
```cpp
typedef struct D3D12_PROTECTED_RESOURCE_SESSION_DESC1 {  
    UINT NodeMask;  
    D3D12_PROTECTED_RESOURCE_SESSION_FLAGS Flags;  
    GUID ProtectionType;  
} D3D12_PROTECTED_RESOURCE_SESSION_DESC1  
```
  
### Members  
  
*NodeMask*  
Type: UINT  
  
The node mask.  
  
*Flags*  
Type: D3D12_PROTECTED_RESOURCE_SESSION_FLAGS  
  
Resource session flags.  
  
*ProtectionType*  
Type: GUID  
  
  
## Remarks  
  
This is not supported on Xbox Series consoles.

## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

