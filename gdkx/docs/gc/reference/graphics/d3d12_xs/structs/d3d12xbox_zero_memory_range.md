---
author: sdgmiller
title: "D3D12XBOX_ZERO_MEMORY_RANGE (Xbox Series consoles)"
description: "Represents a region of GPU virtual memory to be cleared with the D3D12ZeroMemoryX API"
kindex: D3D12XBOX_ZERO_MEMORY_RANGE
ms.author: jackell
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_ZERO_MEMORY_RANGE (Xbox Series consoles)  

Represents a region of GPU virtual memory to be cleared with the [D3D12ZeroMemoryX](../functions/d3d12zeromemoryx.md) API

## Syntax  
  
```cpp
typedef struct D3D12XBOX_ZERO_MEMORY_RANGE {  
    void* pBaseAddress;  
    SIZE_T SizeBytes;  
} D3D12XBOX_ZERO_MEMORY_RANGE  
```
  
### Members  
  
*pBaseAddress*  
Type: void*  
  
A pointer to the base of GPU virtual memory to be cleared
  
*SizeBytes*  
Type: SIZE_T  
  
How many bytes of memory to clear.
  
## Requirements  
  
**Header:** d3d12_xs.h
  
**Supported Platforms**: Xbox Series consoles
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  
  
  

