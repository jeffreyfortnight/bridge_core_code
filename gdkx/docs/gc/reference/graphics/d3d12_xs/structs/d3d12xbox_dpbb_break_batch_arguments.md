---
author: sdgmiller
title: "D3D12XBOX_DPBB_BREAK_BATCH_ARGUMENTS (Xbox Series consoles)"
description: "Xbox extension for Execute Indirect. "
kindex:
- D3D12XBOX_DPBB_BREAK_BATCH_ARGUMENTS
- DPBB, D3D12XBOX_DPBB_BREAK_BATCH_ARGUMENTS
- Deferred Primitive Batch Binning, D3D12XBOX_DPBB_BREAK_BATCH_ARGUMENTS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_DPBB_BREAK_BATCH_ARGUMENTS (Xbox Series consoles)  

Xbox extension for Execute Indirect.    

## Syntax  
  
```cpp
typedef struct D3D12XBOX_DPBB_BREAK_BATCH_ARGUMENTS {  
    UINT DoBreakBatch;  
} D3D12XBOX_DPBB_BREAK_BATCH_ARGUMENTS  
```
  
### Members  
  
*DoBreakBatch*  
Type: UINT  
  
Whether or not to perform the break batch (0 or 1).   
  
## Remarks  
  
Use to initiate Deferred Primitive Batch Binning (DPBB) break batch events during an Execute Indirect call.
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

