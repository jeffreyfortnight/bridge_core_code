---
author: sdgmiller
title: "D3D12XBOX_COMMAND_LIST_FLAGS (Xbox Series consoles)"
description: "Flags for use with the CreateCommandListX API."
kindex: D3D12XBOX_COMMAND_LIST_FLAGS
ms.author: jackell
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_COMMAND_LIST_FLAGS (Xbox Series consoles)  

Flags for use with the [ID3D12Device::CreateCommandListX](../../d3d12_x/interfaces/id3d12device/methods/id3d12device_createcommandlistx.md) API.

## Syntax  
  
```cpp
typedef enum D3D12XBOX_COMMAND_LIST_FLAGS    
{  
    D3D12XBOX_COMMAND_LIST_FLAG_NONE = 0,  
    D3D12XBOX_COMMAND_LIST_FLAG_DISABLE_AUTOMATIC_KICKOFFS = 0x2,  
    D3D12XBOX_COMMAND_LIST_FLAG_ENABLE_IB_CHAINING = 0x4  
} D3D12XBOX_COMMAND_LIST_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_COMMAND_LIST_FLAG_NONE | No flags are set. |  
| D3D12XBOX_COMMAND_LIST_FLAG_DISABLE_AUTOMATIC_KICKOFFS | Disable the automatic submission of segments to the GPU. This automatic submission occurs upon execution of the pre-Close command list and after subsequent segment completion.  |  
| D3D12XBOX_COMMAND_LIST_FLAG_ENABLE_IB_CHAINING | Enable Segment chaining for this Command List.   |  
  
## Remarks  
  
* D3D12XBOX_COMMAND_LIST_FLAG_ENABLE_IB_CHAINING:

    Required when using the [D3D12XBOX_EXECUTE_COMMAND_LIST_FLAGS_CHAIN_SEGMENTS](./d3d12xbox_execute_command_list_flags_x.md) flag during Command List execution. Ensures that segments have Command Buffer space to be chained together.
  
## Requirements  
  
**Header:** d3d12_xs.h
**Supported Platforms**: Xbox Series consoles
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  


