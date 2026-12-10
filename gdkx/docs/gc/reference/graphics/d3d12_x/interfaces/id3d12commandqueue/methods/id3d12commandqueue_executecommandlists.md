---
author: sdgmiller
title: "ExecuteCommandLists (Xbox One family)"
description: "Submits an array of command lists to be executed."
kindex: ID3D12CommandQueue::ExecuteCommandLists
ms.author: mattbron
ms.topic: reference
edited: 07/30/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12CommandQueue::ExecuteCommandLists (Xbox One family)  

Submits an array of command lists to be executed.  

## Syntax  
  
```cpp
void ExecuteCommandLists(  
         UINT Count,  
         ID3D12CommandList* ppCommandLists  
)  
```  
  
### Parameters  
  
*Count* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The number of command lists to execute.  

*ppCommandLists* &nbsp;&nbsp;\_In\_reads\_(Count)  
Type: ID3D12CommandList*  
  
The array of [ID3D12CommandList](https://msdn.microsoft.com/library/windows/desktop/dn770465%28v=vs.85%29.aspx) command lists to execute.  
  
### Return value

Type: void
  
## Remarks

The calling application must ensure that the graphics processing unit (GPU) is not currently reading any of the submitted command lists from a previous execution.  

To reduce the fixed costs associated with commands submitted to the GPU, application developers are encouraged to batch together the executions of command lists.  

### Asynchronous execution  

It's permitted (as an Xbox extension) to execute a command list before it has been closed, and to continue recording commands to the list. If a command list executed on a queue has not been closed yet, then all subsequent work issued to that queue will be backed up and won't be submitted to the GPU until **Close** is called on the command list. Support for asynchronous execution includes graphics (direct), compute, and DMA command lists.  

Asynchronous execution of command lists has the following restrictions:  

* An open command list executed asynchronously on a queue can't be executed on the same or any other queue before the list is closed. After it's closed, it may be executed repeatedly, in the traditional fashion.
* The thread responsible for completing an asynchronously executed command list must not use the queue on which that list has been executed, until the list is closed. Use of the queue by the thread might lead to deadlocks.
* No protection is provided against one thread executing a command list at the same time another thread is recording to the list. Thread safety is the title's responsibility.
* All asynchronously executed command lists must be closed before a **Suspend** call. Currently, support for PIX capture requires that all asynchronously executed command lists be closed before the **Present** call is made.
* When recording commands to the list after executing it, avoid failure conditions of any kind. Failure after execution will yield a partially executed list that can't be completed. It's not possible to pinpoint the locations of out-of-memory and validation failures; for this reason, what has actually been submitted to the GPU is uncertain, and referenced resources (barriers, for example) are effectively left in an indeterminate state.

After execution, commands recorded to a command list are submitted to the GPU automatically, after each segment is completed. The **D3D12XBOX_COMMAND_LIST_FLAG_DISABLE_AUTOMATIC_KICKOFFS** flag can be specified during the creation of the command list, to disable such automatic submission. For more information, see [D3D12XBOX_COMMAND_LIST_FLAGS](../../../enums/d3d12xbox_command_list_flags.md). 

To initiate an immediate submission of recorded commands (useful for intra-command list synchronization), call the command list method [KickoffX](../../id3d12graphicscommandlist/methods/id3d12graphicscommandlist_kickoffx.md) or [KickoffX](../../id3d12xboxdmacommandlist/methods/id3d12xboxdmacommandlist_kickoffx.md) to force the completion of the current segment and its submission to processing. **Close** will submit the final command list segment and any other work pending on the execution queue.
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12CommandQueue](./id3d12commandqueue_beginevent_public.md)

