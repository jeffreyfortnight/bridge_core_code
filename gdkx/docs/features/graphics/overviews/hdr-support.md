---
author: sdgmiller
title: "High dynamic range (HDR) output"
description: "Describes the process of enabling high dynamic range (HDR) and Wide Color Gamut (WCG) output."
ms.assetid: 5f7e4267-7296-acc7-9039-e2e199e723cc
kindex:
- High Dynamic Range (HDR)
- HDR (High Dynamic Range)
- XDisplay
- HDR Calibration
- Auto HDR
- Auto Tone Mapping
- Dolby Vision
- 120Hz
ms.author: snene
ms.topic: article
edited: 06/28/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# High dynamic range (HDR) output

This topic describes the process of enabling high dynamic range (HDR) and Wide Color Gamut (WCG) output.  

* [Overview](#ID4EL)  
* [Initialization](#ID4E6)  
* [Swap buffers](#ID4ERB)  
* [Rendering](#ID4ERD)  
* [Automatic tone mapping](#ID4ETM)  
* [Preference between HDR and 120Hz](#ID4E120)  
* [HDR Game Calibration](#ID4ECAL)  
* [Dolby Vision for Xbox Gaming](#ID4EDV)
* [Auto HDR](#ID4EAH)  

<a id="ID4EL"></a>

## Overview  

High dynamic range (HDR) and Wide Color Gamut (WCG) provides the best visual quality through greater brightness and contrast, enabling not-seen-before details in both darks and whites to be visible at the same time and through more colors than previously available.  

For more details about HDR, see the Xfest 2016 presentation entitled An Introduction to HDR and Wide Color Gamut on UHD Displays [(Xbox Developer Downloads->Conference Material->Xfest 2016 GPU Track Videos)](https://aka.ms/gdkdl), and search for the supported HDR and WCG standards.  

* SMPTE ST.2084 High Dynamic Range Electro-Optical Transfer Function of Mastering Reference Displays  
* BT.2020 Parameter values for ultra-high definition television systems for production and international programme exchange  

A number of HDR samples are available, including SimpleHDR, HDRAutoToneMapping, HDRCalibration, HDRDisplayMapping, HDRReconstruction and Simple120Hz.  

<a id="ID4E6"></a>

## Initialization  

To output HDR and WCG, a title needs to call **[XDisplayTryEnableHdrMode](../../../reference/system/xdisplay/functions/xdisplaytryenablehdrmode.md)** during initialization (..\..\..\reference\system\xdisplay\xdisplay_members.md)). If the connected TV supports HDR and WCG and the console settings also have HDR enabled, the TV is switched into HDR mode by this call. This API also returns TV luminance values that can be used to optimize the title's HDR output for the attached display. This is referred to as display mapping.  

XDisplayTryEnableHdrMode is the only mechanism for a title to switch the TV from standard dynamic range (SDR) to HDR mode. There's no mechanism for a title to switch the TV in and out of HDR mode. We recommend that XDisplayTryEnableHdrMode be called once during initialization. Switching in and out of HDR mode might cause the TV to black out and mute anywhere from hundreds of milliseconds to a several seconds. The amount of time is dependent on the TV and any other HDMI devices between the console and the TV. The TV gets switched out and back into HDR mode if the user launches another app that takes up more screen space than the title; that is, if the other app is running full screen or in fill mode. Going Home doesn't cause a mode change. Terminating the title or launching a different title causes the TV to switch back to SDR mode.  

<a id="ID4ERB"></a>

## Swap buffers  

After initialization, a title should create D3D12 resources as swap buffers for two display planes. The first display plane is used for HDR, while the second display plane is used for SDR. To support GameDVR, broadcasting and streaming while in HDR, the title must provide a tone mapped SDR image. Having the title provide the SDR image enables the title to provide the highest quality SDR frames. Note that the system will automatically produce a tone mapped SDR image for screenshots.  

Here are details of the swap buffers.  

1. The D3D12 resource for the HDR swap buffer must be in the format **DXGI_FORMAT_R10G10B10A2_UNORM**. For Xbox Series X&#124;S, the format **DXGI_FORMAT_R9G9B9E5_SHAREDEXP** is also supported.  
2. The D3D12 resource for the SDR swap buffer can be **DXGI_FORMAT_R8G8B8A8_UNORM**, **DXGI_FORMAT_R8G8B8A8_UNORM_SRGB**, or **DXGI_FORMAT_R10G10B10A2_UNORM**. For Xbox Series X&#124;S, the format **DXGI_FORMAT_R9G9B9E5_SHAREDEXP** is also supported.  

The two swap buffers must then be presented with [ID3D12CommandQueue::PresentX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx) (no other Present call supports HDR).  

When calling PresentX, **D3D12XBOX_PRESENT_PLANE_PARAMETERS.ColorSpace** must be set to **DXGI_COLOR_SPACE_RGB_FULL_G2084_NONE_P2020** for the first display plane. For Xbox Series X&#124;S, ColorSpace can also be set to **DXGI_COLOR_SPACE_RGB_FULL_G10_NONE_P709**, **DXGI_COLOR_SPACE_RGB_FULL_G10_NONE_D65P3**, **DXGI_COLOR_SPACE_RGB_FULL_G10_NONE_P2020**, **DXGI_COLOR_SPACE_RGB_FULL_G2084_NONE_P709** and **DXGI_COLOR_SPACE_RGB_FULL_G2084_NONE_D65P3**. Refer to the [Rendering](#ID4ERD) section for more detail.

<a id="ID4ERD"></a>

## Rendering

A title should use a shader to render HDR10 values to the first display plane's swap buffers. That is, the color values must be in the Rec.2020 color space (and additionally for Xbox Series X&#124;S, Rec. 709 and P3), and encoded using the ST.2084 gamma curve. Color values for the second display plane's swap buffers must be in the Rec.709 color space and can use the same gamma curve encoding that it would normally use when rendering SDR for an SDR display. For Xbox Series X&#124;S, the second display plane is [optional](#ID4ETM).

For Xbox Series X&#124;S, a title has the option to render linear HDR values instead of non-linear values with the ST.2084 gamma curve applied. Color values can be in the Rec. 709, Rec.2020 or P3 color space and be normalized to between 0.0 and 1.0. A D65 10,000 nit white is always represented as (1.0, 1.0, 1.0), no matter what color space is used. For this option, the title is required to use the swap buffer format **DXGI_FORMAT_R9G9B9E5_SHAREDEXP** together with the present color space **DXGI_COLOR_SPACE_RGB_FULL_G10_NONE_P2020**, **DXGI_COLOR_SPACE_RGB_FULL_G10_NONE_D65P3** or **DXGI_COLOR_SPACE_RGB_FULL_G10_NONE_P709**. Refer to the [Present plane parameters](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_present_plane_parameters) section for more detail. If the title content does not utilize the full Rec. 2020 color gamut, it is advised to render to the smaller P3 and Rec. 709 gamuts because this improves color precision, especially when using swap buffer format **DXGI_FORMAT_R9G9B9E5_SHAREDEXP**. This also avoids the overhead of a gamut conversion to Rec. 2020, because the conversion will be performed by the display hardware at no cost.

<a id="ID4ETM"></a>

## Automatic tone mapping  

In some cases, a title might depend on the system to automatically generate a tone-mapped SDR image, a process known as automatic tone mapping. When this feature is activated, the titleâ€™s shader is instructed not to render color values to a secondary display plane.

Two key flags are involved in this process: D3D12XBOX_RESOURCE_FLAG_ALLOW_AUTOMATIC_GAMEDVR_TONE_MAP and D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET.

The system, on behalf of the title, will call upon a compute shader to perform the tone mapping. This compute shaderâ€™s operation can be observed in a GPU PIX capture, specifically within the event bracket labeled **Auto Tone Mapping**, which occurs just prior to the Present call.

Itâ€™s important to note that this feature utilizes a similar amount of memory, bandwidth, and GPU resources as if the title were to produce the SDR image itself. In other words, the graphics driver will allocate additional resources for the secondary display plane. Also refer to the Xbox One API [SetHDRToneMapperX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_sethdrtonemapperx).

For Xbox Series X&#124;S, auto tone mapping can be a performance benefit, since auto tone mapping is done in hardware. Therefore, the title doesn't have to spend GPU cycles or extra memory to produce the tone mapped SDR image. You can expect a savings of 0.12ms on Xbox Series X at 4K, as well as on Xbox Series S at 1440p. With regards to memory, when triple buffering at 4K, a title will save almost 100MB by not having to allocate extra swap chain buffers for SDR.

<a id="ID4E120"></a>

## Preference between HDR and 120Hz

A title may want to support both HDR and 120Hz. When enabling HDR via [XDisplayTryEnableHdrMode](../../../reference/system/xdisplay/functions/xdisplaytryenablehdrmode.md), a title can set a preference of HDR or 120Hz in the case that both cannot be supported by the user's console and TV setup. Refer to the Simple120Hz sample.

When calling the API to try enabling HDR, a title can set the preference to indicate if they prefer HDR or high refresh rate.
If we can, we give both, if not we give based on the title preference. A title can ask the user or make a decision for the user (e.g. based on game mode such as multiplayer), it's up to the game.

For more information, see the [XDisplayTryEnableHdrMode](../../../reference/system/xdisplay/functions/xdisplaytryenablehdrmode.md) API topic.

<a id="ID4ECAL"></a>

## HDR Game Calibration

The HDR Game Calibration app shows a series of test patterns to determine the characteristics of an HDR TV. The app can be found in the console Settings, under "TV & display options", "Calibrate HDR for games".  

![Image of "console Settings", under "TV & display options", "Calibrate HDR for games"](HDR_calibration.png)

Calibration values for the minimum and maximum TV tone map luminance are determined and are returned by the [XDisplayTryEnableHdrMode](../../../reference/system/xdisplay/functions/xdisplaytryenablehdrmode.md) API. These calibration values are stored in the system and Microsoft Game Development Kit (GDK) games on Xbox One and Xbox Series X&#124;S can choose to use this information to enhance their visual quality for the attached HDR TV. Refer to the shader source code in the HDRDisplayMapping and HDRCalibration samples for how to use these values.

Games can use the calibration values in two ways.  

1. Don't implement a game specific calibration screen and just use the calibration values from the API to implement display mapping.  
2. Implement a game specific calibration screen, but use the API's calibration values as default values, and starting values for the game's calibration screen. The benefit of this option is that even if the player does not use the game's calibration screen, the game still uses correct default values. Also, if the player does use the game's calibration screen, the calibration screen already starts with good values.  

 A game can include other fine-tuning calibration screens, such as contrast and paper white nits adjustments which are not part of the HDR Game Calibration app.  

 A game can also deep link to the HDR Game Calibration app if it chooses to do so.  

 ```cpp  
#include <XLauncher.h>
XLaunchUri(nullptr, "hdrgamecalibration://");
 ```  

<a id="ID4EDV"></a>

## Dolby Vision for Xbox Gaming

Dolby Vision is the name of a high dynamic range (HDR) video format, created by Dolby, which boasts richer color depths and visual appearance over HDR10. There are two options for support, a built-in Xbox platform solution which applies Dolby Vision to an HDR10 game, or a native Dolby Vision implementation using Dolby's SIDK.

For more information, refer to [Dolby Vision for Xbox Gaming](../features\graphics/dolby-vision-for-gaming.md)  

<a id="ID4EAH"></a>

## Auto HDR

Auto HDR is a feature that can automatically add HDR to an SDR title. It uses hardware features of the Xbox Series X and S, therefore it is not supported on Xbox One. There is no performance cost to the title or system. I.e. the feature doesn't use any CPU or GPU, no extra memory or bandwidth, and no extra latency is added.

When using Auto HDR instead of a native HDR implementation, the title should not create HDR specific swap buffers, for example it should not specify the flag DXGI_COLOR_SPACE_RGB_FULL_G10_NONE_P2020. It is however recommended to use a 10-bit swap buffer format instead of an 8-bit format, since this will allow for more precision in the final HDR image, reducing potential banding artifacts.  

For more information, refer to the Xbox developer forums article [Auto HDR on Xbox Series X&#124;S consoles](https://forums.xboxlive.com/articles/115015/auto-hdr-on-scarlett-consoles.html).  

The following code shows how to enable Auto HDR on an SDR title.

```cpp
// Try to switch the display into HDR mode
auto result = XDisplayTryEnableHdrMode(XDisplayHdrModePreference::PreferHdr, nullptr);

if (result == XDisplayHdrModeResult::Enabled)
{
   // Specify the Auto HDR flag during D3D device creation
   params.CreateDeviceFlags = D3D12XBOX_CREATE_DEVICE_FLAG_ENABLE_AUTO_HDR;
}

// Create the D3D device
HRESULT hr = D3D12XboxCreateDevice(...);
```  

For more information, see the description of the flag D3D12XBOX_CREATE_DEVICE_FLAG_ENABLE_AUTO_HDR in [D3D12XBOX_CREATE_DEVICE_FLAGS](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/enums/d3d12xbox_create_device_flags_xs), AutoHDRPaperWhiteLevelNits in [D3D12XBOX_CREATE_DEVICE_PARAMETERS](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_create_device_parameters), and the AutoHDR sample.

## See also  

 [Overview of graphics](graphics.md)


