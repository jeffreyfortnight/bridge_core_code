---
author: sdgmiller
title: "SignalX (Xbox One family)"
description: "Updates a fence to a specified value."
kindex: ID3D12CommandQueue::SignalX
ms.author: mattbron
ms.topic: reference
edited: 07/30/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12CommandQueue::SignalX (Xbox One family)  

Updates a fence to a specified value.  

## Syntax  
  
```cpp
HRESULT SignalX(  
         ID3D12Fence* pFence,  
         UINT64 Value,  
         D3D12XBOX_FLUSH FlushFlags  
)  
```  
  
### Parameters  
  
*pFence* &nbsp;&nbsp;  
Type: ID3D12Fence*  
  
A pointer to the ID3D12Fence object.  

*Value* &nbsp;&nbsp;  
Type: UINT64  
  
The value to set the fence to.  

*FlushFlags* &nbsp;&nbsp;  
Type: [D3D12XBOX_FLUSH](../../../enums/d3d12xbox_flush.md)  
  
A bitwise-OR combination of **D3D12XBOX_FLUSH** enumeration constants. Specifies how to flush the pipe when the fence is being updated.  
  
### Return value

Type: HRESULT
  
One of the [Direct3D 12 return codes](https://msdn.microsoft.com/library/windows/desktop/dn706075(v=vs.85).aspx). 

## Remarks

Call **SignalX**, not **Signal**. **SignalX** gives full control over pipeline flushes (including none) when a signal is being executed.

For information about fences, see **CPU/GPU Synchronization** in [Porting from Direct3D 11 to Direct3D 12](https://learn.microsoft.com/windows/win32/direct3d12/porting-from-direct3d-11-to-direct3d-12#cpugpu-synchronization).

## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12CommandQueue](./id3d12commandqueue_beginevent_public.md)  
[ID3D12Fence interface](https://learn.microsoft.com/windows/win32/api/d3d12/nn-d3d12-id3d12fence)

