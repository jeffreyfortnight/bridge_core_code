---
author: sdgmiller
title: "D3D12XBOX_COMMAND_LIST_FLAGS (Xbox One family)"
description: "Flags for specifying the options for creating command lists."
kindex: D3D12XBOX_COMMAND_LIST_FLAGS
ms.author: mattbron
ms.topic: reference
edited: 07/25/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_COMMAND_LIST_FLAGS (Xbox One family)  

Flags for specifying the options for creating command lists.  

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
  
The [D3D12XBOX_COMMAND_LIST_DESC](../structs/d3d12xbox_command_list_desc.md) structure uses this enumeration to define the *Flags* member.  

If automatic kickoffs are disabled, you can execute a manual kickoff by calling **KickoffX** on the command list or its execution queue.

For more information on execution of the command list, see [ExecuteCommandLists](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_executecommandlists.md).
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
[KickoffX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_kickoffx.md)  
[KickoffX](../interfaces/id3d12xboxdmacommandlist/methods/id3d12xboxdmacommandlist_kickoffx.md)

