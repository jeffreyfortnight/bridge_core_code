---
author: sdgmiller
title: "ExecuteCommandLists2X (Xbox Series consoles)"
description: "Xbox extension API for executing Command Lists."
kindex: ID3D12CommandQueue::ExecuteCommandLists2X
ms.author: jackell
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12CommandQueue::ExecuteCommandLists2X (Xbox Series consoles)  

Xbox extension API for executing Command Lists.

## Syntax  
  
```cpp
void ExecuteCommandLists2X(  
        UINT Count,
        ID3D12CommandList* const* ppCommandLists,
        D3D12XBOX_FRAME_PIPELINE_TOKEN Token,
        D3D12XBOX_EXECUTE_COMMAND_LIST_FLAGS Flags)

)  
```  
  
### Parameters  
  
*Count* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The number of command lists to be executed.
  
*ppCommandLists* &nbsp;&nbsp;\_In\_reads\_(Count)  
Type: ID3D12CommandList*  
  
The array of ID3D12CommandList command lists to be executed.
  
*Token*
Type: D3D12XBOX_FRAME_PIPELINE_TOKEN  

The frame pipeline token associated with the frame that this Execute will contribute to.

*Flags*  
Type: D3D12XBOX_EXECUTE_COMMAND_LIST_FLAGS  

Flags used to alter kickoff behavior.
  
### Return value  
Type: void
  
## Remarks  
  
* Note: Currently only available for Graphics Command Queues.
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12CommandQueue](../gc\reference\graphics\d3d12_x\interfaces\id3d12commandqueue/id3d12commandqueue.md)

  
  

