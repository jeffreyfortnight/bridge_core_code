---
author: sdgmiller
title: "D3D12XBOX_WAIT_FRAME_EVENT_FLAGS (Xbox One family)"
description: "Specifies event-wait options."
kindex: D3D12XBOX_WAIT_FRAME_EVENT_FLAGS
ms.author: mattbron
ms.topic: reference
edited: 07/31/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_WAIT_FRAME_EVENT_FLAGS (Xbox One family)  

Specifies event-wait options.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_WAIT_FRAME_EVENT_FLAGS
{
    D3D12XBOX_WAIT_FRAME_EVENT_FLAG_NONE                     = 0x0,
    D3D12XBOX_WAIT_FRAME_EVENT_FLAG_WAIT_ALL                 = 0x1,
    D3D12XBOX_WAIT_FRAME_EVENT_FLAG_PROCESS_TOKEN_ON_TIMEOUT = 0x2,
} D3D12XBOX_WAIT_FRAME_EVENT_FLAGS;
```
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_WAIT_FRAME_EVENT_FLAG_NONE | No options are specified. |  
| D3D12XBOX_WAIT_FRAME_EVENT_FLAG_WAIT_ALL | Specifies that the engine must wait for the principal event and all objects included in the list of ancillary objects to become signaled.|  
| D3D12XBOX_WAIT_FRAME_EVENT_FLAG_PROCESS_TOKEN_ON_TIMEOUT | Always process the wait event for the frame, even if the wait is not satisfied before the time-out period has elapsed. In the case of the origin event, (1) a pipeline token is generated for the frame and (2) its construction can commence even before the origin has been properly signaled. For other events, the wait operation is included in the reporting of statistics for the frame. |  
  
## Remarks

[WaitFrameEventX](../interfaces/id3d12device/methods/id3d12device_waitframeeventx.md) uses this enumeration. The wait options specify how the function responds when one or all of the specified objects are in the signaled state or when the time-out interval elapses.
  
**D3D12XBOX_WAIT_FRAME_EVENT_FLAG_WAIT_ALL** is equivalent to setting *bWaitAll* to **true** in a call to [WaitForMultipleObjects](https://learn.microsoft.com/windows/win32/api/synchapi/nf-synchapi-waitformultipleobjects).

## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  

