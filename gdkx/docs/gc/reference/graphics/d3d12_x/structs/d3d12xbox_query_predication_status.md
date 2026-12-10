---
author: sdgmiller
title: "D3D12XBOX_QUERY_PREDICATION_STATUS (Xbox One family)"
description: "Do not use. Predication status queries are not supported."
kindex: D3D12XBOX_QUERY_PREDICATION_STATUS
ms.author: mattbron
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_QUERY_PREDICATION_STATUS (Xbox One family)  

Do not use. Predication status queries are not supported.  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_QUERY_PREDICATION_STATUS {  
    D3D12_GPU_VIRTUAL_ADDRESS BufferLocation;  
    UINT Offset;  
    UINT State;  
} D3D12XBOX_QUERY_PREDICATION_STATUS  
```
  
### Members  
  
*BufferLocation*  
Type: D3D12_GPU_VIRTUAL_ADDRESS  

Not supported.

*Offset*  
Type: UINT  
  
Not supported.

*State*  
Type: UINT  
  
Not supported.

## Remarks  
  
Do not use. Predication status queries are not supported.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)

