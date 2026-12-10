---
author: sdgmiller
title: "D3D12XBOX_COMMAND_QUEUE_DESC (Xbox One family)"
description: "Xbox-specific description of the command queue."
kindex: D3D12XBOX_COMMAND_QUEUE_DESC
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_COMMAND_QUEUE_DESC (Xbox One family)  

Xbox-specific description of the command queue.  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_COMMAND_QUEUE_DESC {  
    D3D12_COMMAND_LIST_TYPE Type;  
    D3D12_COMMAND_QUEUE_FLAGS Flags;  
    UINT EngineOrPipeIndex;  
    UINT QueueIndex;  
} D3D12XBOX_COMMAND_QUEUE_DESC  
```
  
### Members  
  
*Type*  
Type: [D3D12_COMMAND_LIST_TYPE](../enums/d3d12_command_list_type.md)  
  
Specifies the command queue type.
  
*Flags*  
Type: [D3D12_COMMAND_QUEUE_FLAGS](../enums/d3d12_command_queue_flags.md)  
  
Specifies flags that control the command queue operations.  
  
*EngineOrPipeIndex*  
Type: UINT  
  
For DMA engine command queues, specifies the hardware DMA engine index. Must be 1&ndash;3 for Xbox One family, and must be 1 for Xbox Series X&#124;S.  

For async compute queues, specifies the hardware pipe index. Must be 0&ndash;1 for Xbox One family, and must be 0&ndash;3 for Xbox Series X&#124;S. Pipes 0 and 2 are lower priority. Pipes 1 and 3 are higher priority.
  
*QueueIndex*  
Type: UINT  
  
For async compute, specifies the hardware queue index.  
For Pipe 0, must be 0&ndash;5.  
For Pipe 1, must be 0&ndash;2.  
For Pipe 2, must be 0&ndash;3.  
For Pipe 3, must be 0&ndash;3.  
For all other command queue types, must be 0.
  
## Remarks

**D3D12XBOX_COMMAND_QUEUE_DESC** extends the standard [D3D12_COMMAND_QUEUE_DESC](https://learn.microsoft.com/windows/win32/api/d3d12/ns-d3d12-d3d12_command_queue_desc) structure by adding the *QueueIndex* member.

[CreateCommandQueueX](../interfaces/id3d12device/methods/id3d12device_createcommandqueuex.md) uses this structure.  

## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)

