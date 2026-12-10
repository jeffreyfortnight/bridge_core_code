---
author: sdgmiller
title: "D3D12_COMMAND_LIST_TYPE (Xbox One family)"
description: "Specifies the type of a command list."
kindex: D3D12_COMMAND_LIST_TYPE
ms.author: mattbron
ms.topic: reference
edited: 07/25/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_COMMAND_LIST_TYPE (Xbox One family)  

Specifies the type of a command list.  

## Syntax  
  
```cpp
typedef enum D3D12_COMMAND_LIST_TYPE
{  
    D3D12_COMMAND_LIST_TYPE_DIRECT = 0,  
    D3D12_COMMAND_LIST_TYPE_BUNDLE = 1,  
    D3D12_COMMAND_LIST_TYPE_COMPUTE = 2,  
    D3D12_COMMAND_LIST_TYPE_COPY = 3,  
    D3D12_COMMAND_LIST_TYPE_VIDEO_DECODE = 4,  
    D3D12_COMMAND_LIST_TYPE_VIDEO_PROCESS = 5,  
    D3D12XBOX_COMMAND_LIST_TYPE_DMA = 16  
} D3D12_COMMAND_LIST_TYPE  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_COMMAND_LIST_TYPE_DIRECT | A command buffer that can be executed. A direct command list doesn't inherit any state. |  
| D3D12_COMMAND_LIST_TYPE_BUNDLE | A command buffer that can be executed only directly, via a direct command list. A bundle command list inherits all states except those for the currently set pipeline state object and primitive topology. |  
| D3D12_COMMAND_LIST_TYPE_COMPUTE | A command buffer for computing. |  
| D3D12_COMMAND_LIST_TYPE_COPY | A command buffer for copying (drawing). |  
| D3D12_COMMAND_LIST_TYPE_VIDEO_DECODE | A command buffer for video decoding. |  
| D3D12_COMMAND_LIST_TYPE_VIDEO_PROCESS | A command buffer for video processing. |  
| D3D12XBOX_COMMAND_LIST_TYPE_DMA | A command buffer for direct memory access. |  
  
## Remarks  
  
The following functions and structures use this enumeration:

* [D3D12_COMMAND_QUEUE_DESC](https://msdn.microsoft.com/library/windows/desktop/dn903796(v=vs.85).aspx) structure  
* [D3D12XBOX_COMMAND_QUEUE_DESC](../structs/d3d12xbox_command_queue_desc.md) structure 
* [CreateCommandAllocator](https://msdn.microsoft.com/library/windows/desktop/dn788655(v=vs.85).aspx): the method into which this enumeration is passed  
* [CreateCommandList](https://msdn.microsoft.com/library/windows/desktop/dn788656(v=vs.85).aspx): the method into which this enumeration is passed   
* [GetType](https://msdn.microsoft.com/library/windows/desktop/dn903824(v=vs.85).aspx): the method that returns this enumeration   

The Microsoft Game Development Kit (GDK) for Xbox One defines the extension members in this enumeration, starting with **D3D12XBOX_COMMAND_LIST_TYPE_DMA**. For the non-Xbox&ndash;specific version of this enumeration, see [D3D12_COMMAND_LIST_TYPE](https://learn.microsoft.com/windows/desktop/api/d3d12/ne-d3d12-d3d12_command_list_type).

## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  

