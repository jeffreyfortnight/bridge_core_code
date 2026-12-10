---
author: sdgmiller
title: "D3D12XBOX_COMMAND_LIST_RESET_FLAGS (Xbox Series consoles)"
description: "Flags for use with the ID3D12GraphicsCommandList6::ResetX API."
kindex: D3D12XBOX_COMMAND_LIST_RESET_FLAGS
ms.author: jackell
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_COMMAND_LIST_RESET_FLAGS (Xbox Series consoles)  

Flags for use with the [ID3D12GraphicsCommandList6::ResetX](../interfaces/ID3D12GraphicsCommandList6/id3d12graphicscommandlist6.md) API.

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
  
**Header:** d3d12_xs.h
**Supported Platforms**: Xbox Series consoles
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

