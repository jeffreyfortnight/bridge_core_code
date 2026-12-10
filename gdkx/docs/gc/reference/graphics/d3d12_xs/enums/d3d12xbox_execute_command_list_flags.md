---
author: sdgmiller
title: "D3D12XBOX_EXECUTE_COMMAND_LIST_FLAGS (Xbox Series consoles)"
description: "Flags to be used with the ExecuteCommandLists2X API."
kindex: D3D12XBOX_EXECUTE_COMMAND_LIST_FLAGS
ms.author: jackell
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_EXECUTE_COMMAND_LIST_FLAGS (Xbox Series consoles)  

Flags to be used with the [ID3D12CommandQueue::ExecuteCommandLists2X](../interfaces/ID3D12CommandQueue/methods/id3d12commandqueue_executecommandlists2x.md) API.

## Syntax  
  
```cpp
typedef enum D3D12XBOX_EXECUTE_COMMAND_LIST_FLAGS  : UINT  
{  
    D3D12XBOX_EXECUTE_COMMAND_LIST_FLAGS_NONE = 0,  
    D3D12XBOX_EXECUTE_COMMAND_LIST_FLAGS_NO_SWITCH_BUFFER = 1,  
    D3D12XBOX_EXECUTE_COMMAND_LIST_FLAGS_CHAIN_SEGMENTS = 2,  
} D3D12XBOX_EXECUTE_COMMAND_LIST_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_EXECUTE_COMMAND_LIST_FLAGS_NONE | No flags.   |  
| D3D12XBOX_EXECUTE_COMMAND_LIST_FLAGS_NO_SWITCH_BUFFER | Do not insert SWITCH_BUFFER packets when kicking off.   |  
| D3D12XBOX_EXECUTE_COMMAND_LIST_FLAGS_CHAIN_SEGMENTS | Chain Command Lists and Segments together for kick off.   |  
  
## Remarks  
  
* D3D12XBOX_EXECUTE_COMMAND_LIST_FLAGS_NO_SWITCH_BUFFER:

    Indicates to the driver that it can avoid inserting SWITCH_BUFFER packets into the command stream when kicking off potentially avoiding a stall. It is valid to pass this flag when the application can guarantee that a given Command List isn't executed twice in a row.

* D3D12XBOX_EXECUTE_COMMAND_LIST_FLAGS_CHAIN_SEGMENTS:

    When this flag is provided the driver will chain all Command Lists and their segments together before kicking off. The allows the driver to perform one kick off from the Primary Ring Buffer (PRB) instead of once for each segment. When in this mode all Command Lists in the execute call must be created with the [D3D12XBOX_COMMAND_LIST_FLAG_ENABLE_IB_CHAINING](../../d3d12_x/enums/d3d12xbox_command_list_flags.md) flag.
  
## Requirements  
  
**Header:** d3d12_xs.h
**Supported Platforms**: Xbox Series consoles
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

