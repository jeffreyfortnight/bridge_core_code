---
author: sdgmiller
title: "D3D12XBOX_FRAME_INTERVAL_FLAGS (Xbox One family)"
description: "Specifies the options for providing additional control over the established frame interval."
kindex:
- D3D12XBOX_FRAME_INTERVAL_FLAGS
- VRR, Frame Interval Flags
- 60FPS Plus, Frame Interval Flags
ms.author: mattbron
ms.topic: reference
edited: 07/12/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_FRAME_INTERVAL_FLAGS (Xbox One family)  

Specifies the options for providing additional control over the established frame interval.

## Syntax  
  
```cpp
typedef enum D3D12XBOX_FRAME_INTERVAL_FLAGS
{
    D3D12XBOX_FRAME_INTERVAL_FLAG_NONE = 0x0,
    D3D12XBOX_FRAME_INTERVAL_FLAG_60FPS_PLUS = 0x1,
} D3D12XBOX_FRAME_INTERVAL_FLAGS;
```
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_FRAME_INTERVAL_FLAG_NONE | No options are specified. |
| D3D12XBOX_FRAME_INTERVAL_FLAG_60FPS_PLUS | The title supports 60FPS+ and is targetting a frame rate > 60FPS.  See remarks for details. |

## Remarks  
  
`D3D12XBOX_FRAME_INTERVAL_FLAGS` specifies the options for providing additional control over the established frame interval.  
This enumeration specifies frame interval options for `ID3D12Device::SetFrameIntervalX`.

`D3D12XBOX_FRAME_INTERVAL_FLAG_60FPS_PLUS` specifies that the title wishes to support 60FPS+.  60FPS+ is designed for titles to run at frame rates in excess of 60FPS without requiring a steady 120FPS.  For example, titles may intentionally target a frame rate in the 70s, 80s, 90s.  
For 60FPS+ functionality, the user will need their Xbox Series X&#124;S connected to a compatible display that supports both 120 Hz and Variable Refresh Rate (VRR) over the range 60 Hz-120 Hz. 
If the user is not connected to a compatible display, the title will just run in 60FPS mode and thus it is not necessary to check for display support prior to using this flag.  This flag is designed to be safely used with both compatible and incompabile displays and automatically provides 60FPS+ or regular 60FPS behavior depending upon the display's capabilties.  
This flag is **not** indended for titles who wish to target 120FPS.  For 120FPS titles, please use D3D12XBOX_FRAME_INTERVAL_120_HZ without this flag.  
This flag is specifically intended for titles who can run faster than 60FPS but do not wish to target a steady 120FPS.

The following structure and function use this enumeration:

* [D3D12XBOX_FRAME_INTERVAL_STATISTICS](../structs/d3d12xbox_frame_interval_statistics.md)
* [ID3D12Device::SetFrameIntervalX](../interfaces/id3d12device/methods/id3d12device_setframeintervalx.md)

## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  

