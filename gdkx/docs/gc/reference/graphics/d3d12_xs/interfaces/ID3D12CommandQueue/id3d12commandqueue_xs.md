---
author: sdgmiller
title: "ID3D12CommandQueue (Interface contents) (Xbox Series consoles)"
description: "Submits command lists and synchronizes their execution."
kindex: ID3D12CommandQueue
ms.author: mattbron
ms.topic: conceptual
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12CommandQueue (Xbox Series consoles)  

Submits command lists and synchronizes their execution.  

## Syntax  
  
```cpp  
class ID3D12CommandQueue : public ID3D12Pageable  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [ID3D12Commandqueue::EnableLiveDebuggingX](./methods/id3d12commandqueue_enablelivedebuggingx.md) | Programmatically enables live GPU debugging on Xbox Series consoles. |  
| [ExecuteCommandLists2X](./methods/id3d12commandqueue_executecommandlists2x.md) | Xbox extension API for executing Command Lists. |  
| [Signal2X](./methods/id3d12commandqueue_signal2x.md) | Updates a fence to a specified value. |  
| [WaitX](./methods/id3d12commandqueue_waitx.md) | Provides the same functionality as Wait() but with additional control over the wait and cache flushes. |  

  
## Remarks  
  
Use [ID3D12Device::CreateCommandQueue](https://learn.microsoft.com/windows/desktop/api/d3d12/nf-d3d12-id3d12device-createcommandqueue) to create a command queue object.  
  
## Requirements  
  
**Header:** d3d12_xs.h
  
**Supported platforms:** Xbox Series X&#124;S  
  
## See also  
[d3d12_x](../../../d3d12_x/d3d12_x_members.md)
  
  
  
