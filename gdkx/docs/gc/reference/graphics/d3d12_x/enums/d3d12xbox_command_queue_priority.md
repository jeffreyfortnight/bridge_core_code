---
author: sdgmiller
title: "D3D12XBOX_COMMAND_QUEUE_PRIORITY (Xbox One family)"
description: "Specifies the values of the command queue priority."
kindex: D3D12XBOX_COMMAND_QUEUE_PRIORITY
ms.author: mattbron
ms.topic: reference
edited: 07/25/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_COMMAND_QUEUE_PRIORITY (Xbox One family)  
  
Specifies the values of the command queue priority.  

## Syntax
  
```cpp
typedef enum D3D12XBOX_COMMAND_QUEUE_PRIORITY
{  
    D3D12XBOX_COMMAND_QUEUE_PRIORITY_LOWEST = 0x8,  
    D3D12XBOX_COMMAND_QUEUE_PRIORITY_LOWER = 0xa,  
    D3D12XBOX_COMMAND_QUEUE_PRIORITY_LOW = 0xd,  
    D3D12XBOX_COMMAND_QUEUE_PRIORITY_MEDIUM = 0x0,  
    D3D12XBOX_COMMAND_QUEUE_PRIORITY_HIGH = 0x3,  
    D3D12XBOX_COMMAND_QUEUE_PRIORITY_HIGHER = 0x5,  
    D3D12XBOX_COMMAND_QUEUE_PRIORITY_HIGHEST = 0x7,  
    D3D12XBOX_COMMAND_QUEUE_PRIORITY_DEFAULT = D3D12XBOX_COMMAND_QUEUE_PRIORITY_MEDIUM,  
} D3D12XBOX_COMMAND_QUEUE_PRIORITY  
```  
  
## Constants
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_COMMAND_QUEUE_PRIORITY_LOWEST | The lowest relative priority |  
| D3D12XBOX_COMMAND_QUEUE_PRIORITY_LOWER | The next-to-lowest relative priority |  
| D3D12XBOX_COMMAND_QUEUE_PRIORITY_LOW | A low relative priority |  
| D3D12XBOX_COMMAND_QUEUE_PRIORITY_MEDIUM | The default priority |  
| D3D12XBOX_COMMAND_QUEUE_PRIORITY_HIGH | A high relative priority |  
| D3D12XBOX_COMMAND_QUEUE_PRIORITY_HIGHER | The next-to-highest relative priority |  
| D3D12XBOX_COMMAND_QUEUE_PRIORITY_HIGHEST | The highest relative priority |  
| D3D12XBOX_COMMAND_QUEUE_PRIORITY_DEFAULT | D3D12XBOX_COMMAND_QUEUE_PRIORITY_MEDIUM is the default priority |  

## Remarks
  
The Xbox-specific version of the `D3D12_COMMAND_QUEUE_FLAGS` enumeration uses this enumeration to define the priority for the command queue flag.
The priority is defined relative to other queues in the same pipe.
For more information about command queue flags, see [D3D12_COMMAND_QUEUE_FLAGS](./d3d12_command_queue_flags.md).
  
## Requirements
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also
  
[D3D12XBOX_COMMAND_QUEUE_DESC](../structs/d3d12xbox_command_queue_desc.md)  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
  


