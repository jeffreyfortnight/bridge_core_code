---
author: sdgmiller
title: "SetFrameIntervalX (Xbox One family)"
description: "Establishes the interval duration and period for a frame."
kindex: SetFrameIntervalX
ms.author: mattbron
ms.topic: reference
edited: 07/15/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::SetFrameIntervalX (Xbox One family)  

Establishes the interval duration and period for a frame.  

## Syntax  
  
```cpp
HRESULT SetFrameIntervalX(
        IDXGIOutput* pOutputSyncTarget,
        UINT LengthInMicroseconds,
        UINT PeriodInIntervals,
        D3D12XBOX_FRAME_INTERVAL_FLAGS Flags)
```  
  
### Parameters  
  
*pOutputSyncTarget* &nbsp;&nbsp;\_In\_opt\_  
Type: [IDXGIOutput](https://learn.microsoft.com/windows/win32/api/dxgi/nn-dxgi-idxgioutput)*  

  
An adapter output interface that identifies the display whose refresh rate and timing are to be used as the synchronization basis for frame scheduling. To use the default adapter, pass null.    


*LengthInMicroseconds* &nbsp;&nbsp;\_In\_  
Type: UINT  

  
Length of the frame interval, in microseconds. The length defines the frequency at which frames will be presented for display.  


*PeriodInIntervals* &nbsp;&nbsp;\_In\_  
Type: UINT  

  
Period of the frame, in intervals. The period defines the number of intervals from the origin of a frame to the time it's presented for display. The period is based on the desired depth of the frame pipeline: that is, how far CPU rendering is permitted to get ahead of the frame display.


*Flags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_FRAME_INTERVAL_FLAGS](../../../enums/d3d12xbox_frame_interval_flags.md)  

  
Flags used to provide additional control over the established interval. For normal operation this flag should always be set to *D3D12XBOX_FRAME_INTERVAL_FLAG_NONE*.  For 60FPS+ support, the flag *D3D12XBOX_FRAME_INTERVAL_FLAG_60FPS_PLUS* may be used.


### Return value
Type: HRESULT
  
HRESULT success or error code.  

Returns S_FALSE to indicate that the call was successful but the new frame interval is not yet in effect. It will take effect on the next [ScheduleFrameEventX](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md) call, which must have *Type* of *D3D12XBOX_FRAME_EVENT_ORIGIN*.

Returns E_INVALIDARG on unsupported interval, period, or flag values.  

## Remarks

The length of the frame interval determines the frequency of presentation and specifies the rate at which frames will be rendered and sent to the display. The most common interval lengths include the following preprocessor defines:

```cpp
#define D3D12XBOX_FRAME_INTERVAL_120_HZ   8333
#define D3D12XBOX_FRAME_INTERVAL_60_HZ   16667
#define D3D12XBOX_FRAME_INTERVAL_40_HZ   25000
#define D3D12XBOX_FRAME_INTERVAL_30_HZ   33333
```  

Frame interval lengths which are a multiple of 16,666 microseconds, such as 60 Hz and 30 Hz, are always permitted for use with all displays and configurations.  However frame interval lengths which are a multiple of 8,333 microseconds, such as 120 Hz and 40 Hz, should only be used when the display and console support this configuration.  This can be checked for using the method [IDXGIOutput::GetDisplayModeList](https://learn.microsoft.com/windows/win32/api/dxgi/nf-dxgi-idxgioutput-getdisplaymodelist) when the application is launched.

Additionally, interval lengths that establish the refresh rates of 20 Hz and 15 Hz are also permitted.

Titles wishing to target a frame interval length between 60 Hz and 120 Hz may do so with `D3D12XBOX_FRAME_INTERVAL_FLAG_60FPS_PLUS` flag.  See the [D3D12XBOX_FRAME_INTERVAL_FLAGS](../../../enums/d3d12xbox_frame_interval_flags.md) for further details.

Frame interval lengths are established as integer multiples of the display refresh interval and are aligned to vblank boundaries. This is why the length in microseconds isn't a hard directive that establishes the exact time between intervals; rather, it's a value that communicates the desired interval duration. When within some threshold, it will be mapped to the nearest multiple of the display refresh rate. For example, a set frame-length of 33,333 microseconds might actually produce an interval duration of 33,367 microseconds if the refresh rate of the display is 29.97 Hz rather than 30 Hz. 

However, the interval set will be used as the basis for scheduling frame events (see [ScheduleFrameEventX](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)), where the offset in microseconds is expressed in terms of the length given to SetFrameIntervalX, not as the value to which that length has been mapped internally. For example, a scheduled origin-time offset of 16,666 microseconds used with a set interval length of 33,333 microseconds will be internally converted into an actual offset of 16,684 microseconds when the refresh rate of the display is 29.97 Hz; this will preserve the intent to schedule the origin halfway into the frame.

The period of the frame (in intervals) establishes the maximum duration of a frame from its origin to its display, and it may be set to a value between 1 and 4, inclusive. This period is based on the expected overlap of CPU and GPU rendering, and it controls when the CPU is to be throttled based on the number of frames in progress. A period of 1 indicates that a frame will be started as well as completed within the same interval; this will take no longer than *LengthInMicroseconds*. A period of *n* indicates a frame will be started on one frame interval and completed *n* - 1 intervals later. In terms of latency, a frame will usually be kept to less than *PeriodInIntervals* x *LengthInMicroseconds* microseconds of latency between its start and the time it reaches the display, assuming there are no missed vblanks.

The length of a frame interval and its period serve to establish a display deadline for a frame. If the frame is not completed and presented for display by the end of the interval falling *PeriodInIntervals* - 1 intervals after its origin, the subsequent frame will be throttled and not permitted to begin until the missed frame has been presented and flipped to the display. This is done to prevent introduction of additional intervals of latency in cases of missed vblanks; when a frame misses its deadline for presentation, it will typically be held for display until the next vblank at which it is ready (to prevent tearing). Delaying the CPU start of the next frame by the same amount prevents the sampling of input too early and preserves the latency guarantees established by the set frame interval and period.

The initial frame interval settings are applied when the frame origin event is first scheduled. Subsequent updates are pipelined with presentation such that changes made within an interval are applied when the next presented frame is flipped to the display.

## Requirements  
  
**Header:** d3d12_x.h  
  
**Library:** d3d12_x.lib  
  
**Supported platforms:** Xbox One family  
  
## See also

[IDXGIOutput](https://learn.microsoft.com/windows/win32/api/dxgi/nn-dxgi-idxgioutput)


