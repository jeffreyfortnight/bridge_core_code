---
author: sdgmiller
title: "D3D12ZeroMemoryX (Xbox Series consoles)"
description: "Zeroes the specified memory ranges."
kindex: D3D12ZeroMemoryX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12ZeroMemoryX (Xbox Series consoles)  

Zeroes the specified memory ranges.  

## Syntax  
  
```cpp
HRESULT D3D12ZeroMemoryX(  
         UINT RangeCount,  
         const D3D12XBOX_ZERO_MEMORY_RANGE* pRanges,  
         const D3D12XBOX_ZERO_MEMORY_BUFFERS* pTitleProvidedMemory,  
         D3D12XBOX_ZERO_MEMORY_FLAGS Flags  
)  
```  
  
### Parameters  
  
*RangeCount* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The number of memory ranges to be zeroed.    
  
*pRanges* &nbsp;&nbsp;\_In\_reads\_(RangeCount)  
Type: [D3D12XBOX_ZERO_MEMORY_RANGE*](../structs/d3d12xbox_zero_memory_range.md)  
  
The memory ranges to be zeroed.    
  
*pTitleProvidedMemory* &nbsp;&nbsp;\_In\_opt\_  
Type: [D3D12XBOX_ZERO_MEMORY_BUFFERS*](../structs/d3d12xbox_zero_memory_buffers.md)  
  
If specified, use title-provided memory buffers; otherwise, allocate memory buffers to be zeroed.    
  
*Flags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_ZERO_MEMORY_FLAGS](../enums/d3d12xbox_zero_memory_flags.md)  
  
The flags used to zero memory.     
  
  
### Return value
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  
  
  

