---
author: sdgmiller
title: "120Hz Support"
description: "This topic describes the process of checking for 120Hz support and enabling 120Hz for a title."
kindex:
- XDisplay
- 120Hz
- 120fps
- 40fps
- High Dynamic Range (HDR)
- HDR (High Dynamic Range)
- Latency
ms.topic: article
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# 120Hz Support  

This topic describes the process of checking for 120Hz support and enabling 120Hz for a title.  

* [Overview](#overview)  
* [How to enable](#how-to-enable)  
* [Recommended displays for 120Hz development](#recommended-displays)  
* [How to find out if your display supports 120 Hz](#display-supports)  
* [Calling pattern](#calling-pattern)
* [HDR vs 120Hz on older displays](#older-displays)
* [40fps](#fourty-fps)
* [Suspend and Resume](#suspend-and-resume)
* [Relevant samples](#relevant-samples)

<a id="overview"></a>

## Overview  

120Hz provides ultra low-latency gaming and is new display tech for Xbox. Note that Gen9 Xbox consoles support the following 120Hz formats.  

* 1920x1080p 120Hz
* 2560x1440p 120Hz
* 3840x2160p 120Hz  

<a id="how-to-enable"></a>

## How to enable  

To enable, go to Settings -> General -> TV & display options. In that menu you can change Refresh Rate (select: 120Hz). Make sure you have the correct settings enabled on your TV, please check your TV manual to identify the setting. Be sure to use an HDMI 2.1 Ultra-High-Speed cable (required for 4k 120Hz) which is provided with your Xbox Series X Dev Kit. Also be sure to update to the latest firmware of your TV and have the kit be directly connected to the TV.  

<a id="recommended-displays"></a>

## Recommended displays for 120Hz development  

The following recommended televisions support 4K120Hz:  

* LG C9 or CX OLED TVs (2019 or 2020 model years)
* Samsung Q900R(2019) or Q80T/Q90T(2020)  

We strongly recommend using one of the above televisions instead of a monitor.  

<a id="display-supports"></a>

## How to find out if your display supports 120Hz  

To check if your TV supports 4K120Hz, go to Settings -> General -> TV & display options -> 4k TV Details. Your TV supports 4K120Hz if there are green checkmarks next to:  

* Under Resolution: "Your TV setup support 4K UHD at 120Hz"
* Under Playing Games: "Your TV setup supports up to 4k native at 120fps" 
    * For Xbox Series X: "Your TV setup supports up to 4k native at 120fps"
    * For Xbox Series S: ""Your TV setup supports up to 1440p native at 120fps"   

To verify you have 120Hz correctly set up, please run the [relevant samples](#relevant-samples).  

<a id="calling-pattern"></a>

## Calling Pattern   

The following code needs to be in this order:  

* [XDisplayTryEnableHdrMode](../../../reference/system/xdisplay/functions/xdisplaytryenablehdrmode.md) [Omit this step for SDR only titles]  
* [GetDisplayModeListX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/idxgioutput/methods/idxgioutput_getdisplaymodelist)  
* [SetFrameIntervalX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_setframeintervalx)  
* [ScheduleFrameEventX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_scheduleframeeventx)  

First call [IDXGIOutput:XDisplayTryEnableHdrMode](../../../reference/system/xdisplay/functions/xdisplaytryenablehdrmode.md) which tries to enable the display's HDR mode. It allows the title to specify a preference over HDR or 120Hz refresh rate if the display does not support them simultaneously. The title can change the preference at any point by calling the function again. Note that this can change the results of [IDXGIOutput:GetDisplayModeListX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/idxgioutput/methods/idxgioutput_getdisplaymodelist), which entails a refresh of the supported frame intervals.  

Second call [IDXGIOutput:GetDisplayModeListX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/idxgioutput/methods/idxgioutput_getdisplaymodelist). This API is designed for usage by titles wishing to check for display support for 120Hz. It's meant to be called twice, once to get the number of modes available and second to get descriptions of the modes.  

Third call [ID3D12Device:SetFrameIntervalX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_setframeintervalx), which sets the frame interval in microseconds and the frame period in number of intervals, together dictating the duration from frame start to frame presentation. The selected frame interval must be supported by the display, which is queried using [IDXGIOutput:GetDisplayModeListX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/idxgioutput/methods/idxgioutput_getdisplaymodelist).  

> [!NOTE]
> Switching between modes is a disruptive experience since the display will blank out for several seconds as it synchronizes to the new video format. Because of this, the title must be mindful of when and where the mode change is invoked.  

<a id="older-displays"></a>

## HDR vs 120Hz on older displays  

Some older displays support HDR and 120Hz but not at the same time because of HDMI 2.0 restrictions. [IDXGIOutput:XDisplayTryEnableHdrMode](../../../reference/system/xdisplay/functions/xdisplaytryenablehdrmode.md) has a parameter preference called [XDisplayHdrModePreference](../../../reference/system/xdisplay/enums/xdisplayhdrmodepreference.md) used to favor either HDR or an improved framerate up to 120Hz for TVs that don't support both simultaneously. Please see [XDisplayTryEnableHdrMode](../../../reference/system/xdisplay/functions/xdisplaytryenablehdrmode.md) to understand when to use PreferHdr or PreferRefreshRate.  

Example: Let's say the user's display can support 4k60 and 120Hz at a lower resolution. It can also support HDR but not simultaneously with 120Hz. When the user enters a 120Hz experience call  [IDXGIOutput:XDisplayTryEnableHdrMode](../../../reference/system/xdisplay/functions/xdisplaytryenablehdrmode.md) with preference parameter PreferRefreshRate to display at 1440p 120Hz without HDR. When the user exits the experience, call  [IDXGIOutput:XDisplayTryEnableHdrMode](../../../reference/system/xdisplay/functions/xdisplaytryenablehdrmode.md) with preference parameter PreferHdr which will turn on HDR and revert the display back to 4k60.

A common consumer scenario will be that console settings are in something like 4K 60Hz HDR, game launches, consumer realizes title can offer 120Hz, press the Xbox button on the controller to go to settings, change console settings to 120Hz, go back to title. It might be useful for a title to offer a quick way for the player to get to the console TV settings. The following code will take you directly to the console TV settings.  

```cpp
#include <XLauncher.h>

XLaunchUri(nullptr, "settings://videooutput");
```

<a id="fourty-fps"></a>

## 40fps  

If a display supports 120Hz, a title can also render at 40fps. In this scenario, the system transmits the same frame three times at 120Hz intervals. This is a good option for games that cannot quite maintain 60fps, but is confidently rendering far above 30fps. 40fps will obviously display faster than 30fps, but there's also a 8.3ms improvement in latency. If the title wants to support 40fps, it is recommended to use [PreferRefreshRate](../../../reference/system/xdisplay/enums/xdisplayhdrmodepreference.md) when calling [IDXGIOutput:XDisplayTryEnableHdrMode](../../../reference/system/xdisplay/functions/xdisplaytryenablehdrmode.md). 

<a id="suspend-and-resume"></a>

## Suspend and Resume  

In the above common consumer scenario, it is highly likely that video modes will change while the title is suspended or constrained, so the title needs to handle that video mode change correctly.  

Suspend/Resume API: RegisterAppStateChangeNotification  
Constrained/Unconstrained API: RegisterAppConstrainedChangeNotification  

The code detailed out in the [Calling Pattern](#calling-pattern) needs to be in the title's Resume and Unconstrain functions, and specifically in that order.  

<a id="relevant-samples"></a>

## Relevant Samples  

Follow the directions in [Microsoft Game Development Kit samples](../../../gdk-dev/development-downloads/gdk-samples-home.md) to download the GDK NDA samples. 
The Simple120Hz sample demonstrates the basics of rendering at several refresh rates and the ResponsivenessSample shows how to do low latency rendering.  


## See also  

[ID3D12Device::SetFrameIntervalX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_setframeintervalx)  
[IDXGIOutput:XDisplayTryEnableHdrMode](../../../reference/system/xdisplay/functions/xdisplaytryenablehdrmode.md)  
[GetDisplayModeListX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/idxgioutput/methods/idxgioutput_getdisplaymodelist)  
[HDR support](./hdr-support.md)  
[Overview of graphics](graphics.md)  


