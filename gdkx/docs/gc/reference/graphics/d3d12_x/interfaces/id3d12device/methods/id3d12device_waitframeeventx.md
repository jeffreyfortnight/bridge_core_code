---
author: sdgmiller
title: "WaitFrameEventX (Xbox One family)"
description: "Waits on a scheduled frame event to be signalled."
kindex: WaitFrameEventX
ms.author: mattbron
ms.topic: reference
edited: 07/13/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::WaitFrameEventX (Xbox One family)  

Waits on a scheduled frame event to be signalled.  

## Syntax  
  
```cpp
HRESULT WaitFrameEventX(
        D3D12XBOX_FRAME_EVENT_TYPE Type,
        UINT TimeOutInMs,
        D3D12XBOX_WAIT_FRAME_OBJECT_LIST* pAncillaryWaitList,
        D3D12XBOX_WAIT_FRAME_EVENT_FLAGS Flags,
        D3D12XBOX_FRAME_PIPELINE_TOKEN* pToken)
```  
  
### Parameters  
  
*Type* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_FRAME_EVENT_TYPE](../../../enums/d3d12xbox_frame_event_type.md)  
  
Type of the event to be waited upon.    

*TimeOutInMs* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
Amount of time, in milliseconds, to wait on the event to be signalled before returning. A value of *D3D12XBOX_WAIT_FRAME_EVENT_INFINITE* may be used to wait without the possibility of timing out.

*pAncillaryWaitList* &nbsp;&nbsp;\_In\_opt\_  
Type: [D3D12XBOX_WAIT_FRAME_OBJECT_LIST](../../../structs/d3d12xbox_wait_frame_object_list.md)*  
  
Optional list of up to 63 ancillary events to be included as conditions of the wait.

*Flags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_WAIT_FRAME_EVENT_FLAGS](../../../enums/d3d12xbox_wait_frame_event_flags.md)  
  
Flags used to provide additional control over the wait. For more details, see Remarks.

*pToken* &nbsp;&nbsp;\_Inout\_  
Type: [D3D12XBOX_FRAME_PIPELINE_TOKEN](../../../enums/d3d12xbox_frame_pipeline_token.md)*  

An identifier for the frame that triggered the event.

### Return value
Type: HRESULT
  
HRESULT success or error code.  

Returns S_OK if one or all specified events have been signalled, thus satisfying the wait. 

Returns S_FALSE if *TimeOutInMs* has elapsed without events being signalled according to the wait condition. 

Returns D3DERR_DEVICEREMOVED if a finite time-out is used and the GPU hangs, preventing the processing of a previous [PresentX](../../id3d12commandqueue/methods/id3d12commandqueue_presentx.md) upon which a new frame is dependent to satisfy a [D3D12XBOX_FRAME_EVENT_ORIGIN](../../../enums/d3d12xbox_frame_event_type.md) wait. D3DERR_DEVICEREMOVED will also be returned if another thread calls [SuspendX](../../id3d12commandqueue/methods/id3d12commandqueue_suspendx.md) to suspend the application during the wait period. 

Returns E_INVALIDARG on invalid event types, wait lists, and flag values, as well as if a frame event of the specified type has not yet been scheduled.

## Remarks

* The [ScheduleFrameEventX](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md) method must be used to schedule an event for the wait.

* *WaitFrameEventX* will wait until the event of the specified type or, optionally, one or all specified ancillary events have been signalled, or until the duration of *TimeOutInMs* has passed. This is how *WaitFrameEventX* may be used to block on-frame event signaling or to poll on it.

* If ancillary wait events are given, the wait will be satisfied by default if the principal frame event or any ancillary events become signalled. On return, the memory referenced by the *pSignaledObjectIndex* member of *pAncillaryWaitList* will be set to *D3D12XBOX_SIGNALED_OBJECT_INDEX_NONE* if the wait timed out, *D3D12XBOX_SIGNALED_OBJECT_INDEX_PRIMARY* if the frame event itself was signalled, or the index value of the first ancillary event appearing in the list to be signalled otherwise. 
  
  Manual-reset ancillary events should be employed to determine whether multiple events were signalled in satisfying the wait where, on return, calls to WaitForSingleObject on each ancillary event (with a timeout of 0) may be made to test for the signalled state. If desired, the wait condition for the method may be altered to be satisfied only when all objects have become signalled, by including the [D3D12XBOX_WAIT_FRAME_EVENT_FLAG_WAIT_ALL](../../../enums/d3d12xbox_wait_frame_event_flags.md) flag.

* The [D3D12XBOX_FRAME_PIPELINE_TOKEN](../../../enums/d3d12xbox_frame_pipeline_token.md) is used as a means of identifying a frame in the system. A new value of the frame pipeline token will be generated when the origin event is signalled and a wait on it returns without timing out. 
  
  The pointer should be set to *D3D12XBOX_FRAME_PIPELINE_TOKEN_NULL* when *WaitFrameEventX* is called with [D3D12XBOX_FRAME_EVENT_ORIGIN](../../../enums/d3d12xbox_frame_event_type.md), and it will contain the generated token on return. This token can then be used to associate the frame with relevant pipeline incidents and data, such as input samples, rendering markers, and statistics. Its use is even required by [PresentX](../../id3d12commandqueue/methods/id3d12commandqueue_presentx.md), to identify the resources provided for display with the frames that produced them. For event types other than origin, the caller must provide a previously generated frame token, to associate the wait executed with the frame performing it.

* The origin event wait serves as the primary throttling mechanism for preventing the recording of the CPU command list recording from advancing too far ahead of the GPU list's execution and, ultimately, frame display. In general, frame origins will be signalled (and new frame tokens will be produced on wait return) only if the past frames have completed and reached the display, or if their deadlines (established by [SetFrameIntervalX](./id3d12device_setframeintervalx.md)) have not yet been reached. 
  
  An exemption is provided to allow an application to begin work on a frame early, before the origin signal for the frame has been made, with its pipeline token generated and returned on the wait time-out. This may be achieved through the inclusion of the [D3D12XBOX_WAIT_FRAME_EVENT_FLAG_PROCESS_TOKEN_ON_TIMEOUT](../../../enums/d3d12xbox_wait_frame_event_flags.md) flag, while likely incurring additional pipeline latency equal to the difference between the wait return and the subsequent origin signal (should the input be queried after the wait). However, even though a frame may be begun before its origin time has been reached, it may not be processed for presentation. Attempts to use the prematurely generated pipeline token with an early call to [PresentX](../../id3d12commandqueue/methods/id3d12commandqueue_presentx.md) will cause the method to block until the origin signal for the frame has been issued.

## Requirements  
  
**Header:** d3d12_x.h  
  
**Library:** d3d12_x.lib  
  
**Supported platforms:** Xbox One family  
  


