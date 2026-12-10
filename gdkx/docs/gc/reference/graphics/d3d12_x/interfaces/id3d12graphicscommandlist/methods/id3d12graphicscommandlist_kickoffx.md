---
author: sdgmiller
title: "ID3D12GraphicsCommandList::KickoffX (Xbox One family)"
description: "Submits queued graphics or compute command list segments to the GPU, for processing."
kindex:
- ID3D12GraphicsCommandList::KickoffX
- KickoffX
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::KickoffX (Xbox One family)  

Submits queued graphics command list or compute command list segments to the GPU, for processing.  

## Syntax  
  
```cpp
void KickoffX(  
)  
```  
  
### Parameters  

None.
  
### Return value

Type: void
  
## Remarks  
  
This method is used in conjunction with command lists that have been executed before being closed (asynchronous command list execution). It is a means of immediately forcing completion of a segment under construction and submitting it to the GPU, for processing. Note, however, that such submission is guaranteed only if no other command list has been executed asynchronously on the same queue, and not yet closed.
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)  
[ID3D12CommandQueue::KickoffX](../../id3d12commandqueue/methods/id3d12commandqueue_kickoffx.md)  
[ID3D12XboxDmaCommandList::KickoffX](../../id3d12xboxdmacommandlist/methods/id3d12xboxdmacommandlist_kickoffx.md)

