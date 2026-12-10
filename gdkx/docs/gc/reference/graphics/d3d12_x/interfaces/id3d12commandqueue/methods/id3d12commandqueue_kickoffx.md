---
author: sdgmiller
title: "ID3D12CommandQueue::KickoffX (Xbox One family)"
description: "Submits queued graphics or compute command list segments to the GPU, for processing."
kindex: ID3D12CommandQueue::KickoffX
ms.author: mattbron
ms.topic: reference
edited: 07/30/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12CommandQueue::KickoffX (Xbox One family)  

Submits queued graphics or compute command list segments to the GPU, for processing.  

## Syntax  
  
```cpp
void KickoffX(  
)  
```  
  
### Parameters  
  
### Return value

Type: void
  
## Remarks

This method is used in conjunction with the command lists that have been executed before being closed, which is called asynchronous command list execution. Call **KickoffX** to force the completion of a segment under construction and to submit it to the GPU, for processing. The  submission is guaranteed only if no other unclosed command list has been previously executed asynchronously, on the same queue.

## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12CommandQueue](./id3d12commandqueue_beginevent_public.md)  
[ExecuteCommandLists](./id3d12commandqueue_executecommandlists2x_x.md)  
[KickoffX](../../id3d12graphicscommandlist/methods/id3d12graphicscommandlist_kickoffx.md)  
[KickoffX](../../id3d12xboxdmacommandlist/methods/id3d12xboxdmacommandlist_kickoffx.md)
  

