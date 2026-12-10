---
author: sdgmiller
title: "D3D12XBOX_WAIT_FRAME_OBJECT_LIST (Xbox One family)"
description: "Defines an ancillary set of kernel synchronization objects to be included in a wait executed by ID3D12Device::WaitFrameEventX."
kindex: D3D12XBOX_WAIT_FRAME_OBJECT_LIST
ms.author: mattbron
ms.topic: reference
edited: 07/03/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_WAIT_FRAME_OBJECT_LIST (Xbox One family)  

Defines an ancillary set of kernel synchronization objects to be included in a wait executed by [ID3D12Device::WaitFrameEventX](../interfaces/id3d12device/methods/id3d12device_waitframeeventx.md).  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_WAIT_FRAME_OBJECT_LIST
{
    UINT Count;
    HANDLE* pObjects;
    UINT* pSignaledObjectIndex;
} D3D12XBOX_WAIT_FRAME_OBJECT_LIST;
```
  
### Members  
  
*Count*  
Type: UINT  
  
Count of objects provided in the *pObjects* list. The count must be less than or equal to 63.
  
*pObjects*  
Type: HANDLE*  
  
List of handles to ancillary kernel synchronization objects. The ancillary events will be included in the wait performed by [ID3D12Device::WaitFrameEventX](../interfaces/id3d12device/methods/id3d12device_waitframeeventx.md).
  
*pSignaledObjectIndex*  
Type: UINT*  
  
Optional pointer to a value that will be set to the index of the first object in the list to be signaled in satisfying the wait. If the principal scheduled event was signaled, a value of *D3D12XBOX_SIGNALED_OBJECT_INDEX_PRIMARY* will be written to the pointer destination. If no event or objects were signaled (that is, the wait timed-out), a value of *D3D12XBOX_SIGNALED_OBJECT_INDEX_NONE* will be written to the pointer destination.
  

## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also  
[ID3D12Device::WaitFrameEventX](../interfaces/id3d12device/methods/id3d12device_waitframeeventx.md)
  
  
