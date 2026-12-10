---
author: sdgmiller
title: "CreateCommandQueueX (Xbox One family)"
description: "Creates a command queue on Xbox One."
kindex: ID3D12Device::CreateCommandQueueX
ms.author: mattbron
ms.topic: reference
edited: 07/30/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::CreateCommandQueueX (Xbox One family)  

Creates a command queue on Xbox One.  

## Syntax  
  
```cpp
HRESULT CreateCommandQueueX(  
         const D3D12XBOX_COMMAND_QUEUE_DESC* pDesc,  
         REFIID riid,  
         void** ppCommandQueue  
)  
```  
  
### Parameters  
  
*pDesc* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_COMMAND_QUEUE_DESC*](../../../structs/d3d12xbox_command_queue_desc.md)  
  
The description of the command queue.  

*riid* &nbsp;&nbsp;  
Type: REFIID  
  
The globally unique identifier (GUID) for the command queue interface. To retrieve the [REFIID](https://learn.microsoft.com/openspecs/windows_protocols/ms-oaut/bbde795f-5398-42d8-9f59-3613da03c318) (or GUID) of the interface to the command queue, use the [__uuidof()](https://learn.microsoft.com/cpp/cpp/uuidof-operator?view=vs-2019) macro. For example, to get the GUID of the interface to a command queue:

```cpp
__uuidof(ID3D12CommandQueue)  
```

*ppCommandQueue* &nbsp;&nbsp;\_Outptr\_  
Type: void**  
  
A pointer to a memory block that receives a pointer to the interface for the command queue.  
  
### Return value

Type: HRESULT
  
One of the [Direct3D 12 return codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues). This method returns E_OUTOFMEMORY if there's not enough memory to create the command queue.  

## Remarks

**CreateCommandQueueX** extends the [CreateCommandQueue](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12device-createcommandqueue) function. 

Only one command queue of each type can be created on Xbox, unless the **CreateCommandQueueX** extension is used to explicitly select a pipe/engine and (for compute) a queue index for the command queue. Only a single graphics command queue can be created, regardless of which API is used. One compute or copy/DMA queue can be created per available GPU pipe/engine and queue index.

> **Note:**    
> Command queues on the Microsoft Game Development Kit (GDK) are not thread-safe. It's the responsibility of the title to explicitly synchronize threaded access to graphics, compute, and copy/DMA command queues. Failure to do so might lead to corruption of the commands issued on the queue and to subsequent GPU hangs or crashes.

## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)  
[ID3D12CommandQueue](../../id3d12commandqueue/id3d12commandqueue.md)


