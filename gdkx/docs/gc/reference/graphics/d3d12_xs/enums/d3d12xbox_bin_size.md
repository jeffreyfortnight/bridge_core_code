---
author: sdgmiller
title: "D3D12XBOX_BIN_SIZE (Xbox Series consoles)"
description: "Deferred Primitive Batch Binning (DPBB) bin size."
kindex:
- D3D12XBOX_BIN_SIZE
- DPBB, D3D12XBOX_BIN_SIZE
- Deferred Primitive Batch Binning, D3D12XBOX_BIN_SIZE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_BIN_SIZE (Xbox Series consoles)  

Deferred Primitive Batch Binning (DPBB) bin size.   

## Syntax  
  
```cpp
typedef enum D3D12XBOX_BIN_SIZE    
{  
    D3D12XBOX_BIN_SIZE_32_PIXELS = 0,  
    D3D12XBOX_BIN_SIZE_64_PIXELS = 1,  
    D3D12XBOX_BIN_SIZE_128_PIXELS = 2,  
    D3D12XBOX_BIN_SIZE_256_PIXELS = 3,  
    D3D12XBOX_BIN_SIZE_512_PIXELS = 4,  
} D3D12XBOX_BIN_SIZE  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_BIN_SIZE_32_PIXELS | 32 Pixels   |  
| D3D12XBOX_BIN_SIZE_64_PIXELS | 64 Pixels   |  
| D3D12XBOX_BIN_SIZE_128_PIXELS | 128 Pixels   |  
| D3D12XBOX_BIN_SIZE_256_PIXELS | 256 Pixels   |  
| D3D12XBOX_BIN_SIZE_512_PIXELS | 512 Pixels   |  
  
## Remarks  
  
Specifies the width or height in pixels for the DPBB bin size.
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

