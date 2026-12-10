---
author: sdgmiller
title: "D3D12XBOX_COMMAND_LIST_RESET_FLAGS (Xbox One family)"
description: "Flags for use with the ID3D12GraphicsCommandList2::ResetX API."
kindex: D3D12XBOX_COMMAND_LIST_RESET_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_COMMAND_LIST_RESET_FLAGS (Xbox One family)  

Flags for use with the [ID3D12GraphicsCommandList2::ResetX](../interfaces/ID3D12GraphicsCommandList2/id3d12graphicscommandlist2.md) API.

## Syntax  
  
```cpp
typedef enum D3D12XBOX_COMMAND_LIST_RESET_FLAGS  : UINT  
{  
    D3D12XBOX_COMMAND_LIST_RESET_FLAGS_NONE = 0,  
    D3D12XBOX_COMMAND_LIST_RESET_FLAGS_MINIMAL_STATE = 1,  
} D3D12XBOX_COMMAND_LIST_RESET_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_COMMAND_LIST_RESET_FLAGS_NONE | Equivalent to a regular reset.   |  
| D3D12XBOX_COMMAND_LIST_RESET_FLAGS_MINIMAL_STATE | Don't record default state into the command list.   |  
  
## Remarks  
  
When executing Command List(s) the first Command List in the array must **not** have been reset with the D3D12XBOX_COMMAND_LIST_RESET_FLAGS_MINIMAL_STATE flag.
  
## Requirements  
  
**Header:** d3d12_x.h  
**Supported Platforms**: Xbox One family  
  
## See also  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  

  
  

