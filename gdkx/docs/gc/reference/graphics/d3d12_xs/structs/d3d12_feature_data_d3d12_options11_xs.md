---
author: sdgmiller
title: "D3D12_FEATURE_DATA_D3D12_OPTIONS11 (Xbox Series consoles)"
description: "Indicates the level of support that the adapter provides for atomic Int64 on descriptor resource."
kindex: D3D12_FEATURE_DATA_D3D12_OPTIONS11
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_FEATURE_DATA_D3D12_OPTIONS11 (Xbox Series consoles)  

Indicates the level of support that the adapter provides for atomic Int64 on descriptor resource.    

## Syntax  

```cpp
struct D3D12_FEATURE_DATA_D3D12_OPTIONS11 {
  _Out_ BOOL AtomicInt64OnDescriptorHeapResourceSupported;
}
```

## Members  

`AtomicInt64OnDescriptorHeapResourceSupported`  
Type: _Out_ BOOL  

Indicates whether or not 64-bit integer atomics on resources in descriptor heaps are supported. **true** if supported, otherwise **false**.  

## Requirements  

Header: d3d12_xs.h  

## See also  

[d3d12_xs members](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

