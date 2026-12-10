---
title: "XF22: Harnessing the power of the Xbox Series X&#124;S HDR and display hardware"
description: "Describes opportunities for enhancing a game's visual quality and GPU performance."
kindex:
- Xfest summaries
- Xfest 2022
- Harnessing the power of the Xbox Series X&#124;S HDR and display hardware
- Xbox Series X|S
- Xbox Series X
- Xbox Series S
- Xbox One
- display hardware
- high dynamic range
- HDR
- standard dynamic range
- SDR
- Dolby Vision
- Auto HDR
- 120 Hz display mode
- game calibration
- color space conversion
- Swap chain
- display planes
ms.topic: article
permissioned-type: private
ms.date: 02/05/2025
---

# Harnessing the power of the Xbox Series X&#124;S HDR and display hardware

This topic describes how the Xbox Series X&#124;S display hardware provides opportunities to enhance a game's visual quality and GPU performance. 
Learn how to save GPU processing time and memory by:

* Offloading some High Dynamic Range (HDR) processing to the display hardware. 
* Implementing frame-rate opportunities with 120 Hertz (Hz) displays. 
* Using features like Dolby Vision and Auto HDR. 

> [!NOTE]
> This information was current as of April 2022. Several features might have changed or been updated since then. 
<!---
## In this topic

* [Offload GPU work to the display hardware](#offload-gpu-work-to-display-hardware)
* [120 Hz and 60 FPS+](#120-hz-and-60-fps)
* [Suspend/resume](#suspendresume)
* [HDR game calibration](#hdr-game-calibration)
* [Dolby Vision for gaming](#dolby-vision-for-gaming)
* [Auto HDR](#auto-hdr)
* [Summary](#summary-the-display-hardware-is-very-capable)
* [Next steps](#next-steps)
* [See also](#see-also)
--->
Xbox has many hardware components, including the CPU and GPU. 
However, because the display hardware is new in Xbox Series X&#124;S, this hardware is often overlooked. 
It's a separate hardware block in the console.
The display driver controls and programs the display hardware. 
It's responsible for processing the game's final rendered image, transforming it into data that is transmitted over the HDMI cable to a display.

The Xbox Series X&#124;S display hardware has programmable parts.
For example, 1D and 3D lookup tables (LUTs) and math operations like scaling, matrix multiplications, and interpolations. 
This makes it much more capable of showing image details than the Xbox One display hardware does.
Use this programmability for advanced options like implementing Auto HDR in the display hardware. 

<a id="offload-gpu-work-to-display-hardware"></a>

## Offload GPU work to the display hardware

This section describes how to move some processing from the GPU to the display hardware.

### HDR scene rendering

Most games render HDR values in their intermediate back buffers by using high-precision render-target formats. 
Some PC games use 64 bits per pixel (bpp) or 128 bpp formats. 
On consoles, when rendering HDR scenes, we recommend that you minimize the use of 64 bpp and 128 bpp render targets.
Instead, we recommend that you use 32 bpp or less for the following reasons.

* You'll get double-rate color export with render backend plus (RB+) when alpha blending is disabled. 
* Lower memory, bandwidth, and cache pressure. 
* This is particularly important on Xbox Series S. 

Another optimization is to replace the popular R11G11B10 render-target format with R9G9B9E5_SHAREDEXP. 
It has the following advantages.

* Higher color precision, except for very bright blues 
* Full rate reads, writes, and blends 

â€‹For an example of R9G9B9E5_SHAREDEXP, see the HDRPrecision sample in the [Microsoft Game Development Kit (GDK) console samples](gdk-samples-list.md#graphics).
This sample switches various formats in either the render-target format or the swap chain format.
It shows the benefits of GPU performance and color precision when various render-target format combinations are used.

**Figure 1. Exaggerated banding visualization of linear values.**

![Exaggerated banding visualization of linear values](xf22-gr02-s05.png)

Figure 1 compares the color precision of R11G11B10 with the color precision of R9G9B9E5 as shown in a PIX capture.
The top R11G11B10 image shows banding artifacts.
The R9G9B9E5 image below it doesn't, indicating that the R9G9B9E5 format has better color precision than the R11G11B10 format does.

### Swap-chain buffers

One of the HDR standards that is supported on Xbox is HDR10.
It requires that consoles send images to HDR10 displays by using the Rec.2020 color space and the ST.2084 gamma curve.
The display hardware can do color conversions and apply gamma curves, improving performance. 

With color-space conversions, there are two options.

* Processing the conversion on the GPU
* Processing the conversion on the display hardware. 

#### Color-space conversions: Option 1

Titles can use GPU compute to do color-space conversions in a post-processing render pass.

**Figure 2. Color-space conversions by using GPU compute.**

![Color space conversions using GPU compute](xf22-gr02-s07.png)

Figure 2 shows the color-space conversion sequence by using GPU compute.

1. The title renders the scene in Rec.709.
1. The shader converts Rec.709 to Rec.2020 on the GPU. 
1. The swap chain color values are Rec.2020. 
1. The display hardware passes the values to the display.

In this sequence, you must use the `Present` flag DXGI_COLOR_SPACE_RGB_FULL_*_NONE_P2020. 
It indicates to the driver that your swap chain has Rec.2020 color-space values. 

#### Color-space conversions: Option 2

Color-space conversion can also be done by the display hardware. 

* Swap-chain values are either Rec.709 or P3-D65. 
* `Present` uses either of the following flags. 
  * DXGI_COLOR_SPACE_RGB_FULL_*_NONE_P709.
  * DXGI_COLOR_SPACE_RGB_FULL_*_NONE_D65P3.

**Figure 3. Color space conversions by using the display hardware.**

![Color space conversions using display hardware](xf22-gr02-s08.png)

Figure 3 shows the color-space conversion sequence by using the console's display hardware. 
It avoids using the GPU.

1. The title renders the scene in Rec.709 or P3-D65.
1. Processing isn't done on the GPU. The swap chain has values in the Rec.709 color space or the P3-D65 color space. 
1. The display hardware converts the color space to the Rec.2020 color space that is required for the display.
1. `Present` uses either of the following flags.
  * DXGI_COLOR_SPACE_RGB_FULL_*_NONE_P709
  * DXGI_COLOR_SPACE_RGB_FULL_*_NONE_D65P3

In addition to a performance benefit, this option also results in higher color precision than GPU conversions.
Bits are fully used and aren't wasted on values outside the working color space.

#### Example: Render red apple in Rec.709

**Figure 4. Example: Render red apple in Rec.709.**

![Example: Render red apple in Rec.709](xf22-gr02-s11.png) 

Figure 4 shows an example of a red apple that uses a swap buffer. 

In the Rec.709 color space, the reddest red is represented by the values (1.0, 0.0, 0.0).
The game never renders a red color that is redder than this red.
Figure 4 represents the 10 bits of the red channel in the swap buffer. 
All 10 bits are used for Rec.709.

The same red can also be represented in the larger Rec.2020 color space by using the values (0.63, 0.007, 0.016). 
Note that the numerical values are different than the Rec.709 values, but the color is the same. 
Only the color space is different. 

The top row of figure 4 shows a Rec.709 swap chain.
The bottom row shows a Rec.2020 swap chain.
Note that the game's reddest red is now in the Rec.2020 swap chain. 
In other words, not all of the 10 bits in the swap chain are used for the reddest red that the game renders. 
Some bits are used to represent red values that are redder than the reddest red that the game can render.
As a result, bits are wasted. 

Many combinations of swap-chain formats and color spaces are available.

**Figure 5. R9G9B9E5 swap chain with linear Rec.2020 and linear Rec.709.**

![R9G9B9E5 swap chain with linear Rec.2020 and linear Rec.709](xf22-gr02-s12.png)

Figure 5 shows two color combinations. 
The image on the left uses linear Rec.2020 and shows banding artifacts in the blue values.
The image on the right uses Rec.709. 
It shows no banding artifacts in blue when compared with the image on the left.
We recommend that you don't use an R9G9B9E5 swap chain with linear Rec.2020. 

### Gamma curve processing options

Two gamma curve processing options are available.

* Processing the gamma curve on the GPU 
* Processing the gamma curve on the display hardware 

#### Gamma curve processing: Option 1

**Figure 6. Gamma curve processing that uses GPU compute.**

![Gamma curve processing that uses GPU compute](xf22-gr02-s13.png)

Figure 6 shows the sequence of processing gamma curves by using the GPU. 

1. The title renders linear values. 
1. The title converts the linear values to ST.2084 gamma values by using the shader.
1. The swap-chain buffer now contains non-linear normalized values with the ST.2084 gamma curve. 
1. The display hardware does nothing because the display uses the ST.2084 values. 
1. Use either the R10G10B10A2_UNORM render-target format or the R9G9B9E5_SHAREDEXP render-target format to process gamma curves.
1. `Present` uses the `DXGI_COLOR_SPACE_RGB_FULL_G2084_NONE_*` flag. 

The `Present` flag includes G2084. 
This indicates to the hardware display driver that the swap chain contains values with the ST.2084 gamma curve already applied.

The title does the processing on the GPU.
The display hardware routes the data.

#### Gamma curve processing: Option 2

**Figure 7. Gamma curve processing that uses the display hardware.**

![Gamma curve processing that uses the display hardware](xf22-gr02-s14.png)

Figure 7 shows the sequence of processing gamma curves by using the display hardware. 

1. The title renders linear values. 
1. The swap-chain values are linear-normalized, with 1.0 representing 10,000 nits. 
1. You must use the R9G9B9E5_SHAREDEXP render-target format. 
1. `Present` uses the DXGI_COLOR_SPACE_RGB_FULL_G10_NONE_* flag. 

The processing is done on the display hardware, not by the title on the GPU. 

The `Present` flag includes the G10 value, an abbreviation for gamma 1.0. 
This indicates to the hardware display driver that the swap chain contains linear values and that the ST.2084 gamma curve must still be applied. 

### Recommended image solution

Many combinations of formats where color conversions occur are available.  
The following recommendation gives you high-precision bright and colorful images that have reduced GPU processing. 

**Figure 8. Title renders Rec.709.**

![Title renders Rec.709](xf22-gr02-s15.png) 

In Figure 8, the title renders its scene as Rec.709. 

**Figure 9. Color gamut expansion from Rec.709 to P3-D65.**

![Color gamut expansion from Rec.709 to P3-D65](xf22-gr02-s16.png) 

Figure 9 shows the color gamut expansion from Rec.709 to the larger P3-D65 color space. 
This ensures a more colorful image. 
Because the shader instructions are easy to implement, we recommend that you combine them in an existing shader rather than use a separate shader. 
A code example is provided at the end of this section.

**Figure 10. Swap-buffer values.**

![Swap-buffer values](xf22-gr02-s17.png)

Figure 10 shows that the swap chain now has linear color values in the P3-D65 color space. 
You must use the R9G9B9E5 format and specify G10 with the D65P3 `Present` flag.

**Figure 11. Display hardware color conversion and gamma curve.**

![Display hardware color conversion and gamma curve](xf22-gr02-s18.png)

Figure 11 shows the display hardware converting the color space from P3 to Rec.2020 and linear P3 to ST.2084.

Most HDR displays come close to displaying the full P3 color space. 
It's much larger than the Rec.709 color space.
However, many developers master their titles by using Rec.709, and the display's colors aren't fully utilized. 

#### Color gamut expansion

Color gamut expansion is a process that is often overlooked. 
However, it's inexpensive, easy to implement, and enhances your title's graphics. 

**Figure 12. Image examples.**

![Image examples](xf22-gr02-s19.png)

In figure 12, the image on the left shows a traffic light.
The red light is bright, but it's diffuse orange rather than red.

The next two images simulate the difference between Rec.709 and a wider color space. 
The Rec.709 image in the center shows a blue sky, but it's de-saturated. 
In the image on the right, the larger P3 color space still has a blue sky, but it maintains the blue color. 
This comparison illustrates how a larger color space can maintain better color saturation. 
This is because the Rec.709 color volume is small. 
The volume becomes smaller as colors become brighter. 
This leads to de-saturated bright colors. 

**Figure 13. Color volume and saturation.**

![Color volume and saturation](xf22-gr02-s19d.png)

Figure 13 shows that when the color volume is smaller, the bright color values become de-saturated. 

Using Rec.709, colors can't be both bright and colorful. 
In addition, colors can either be bright and de-saturated or colorful but dim. 

The code for converting Rec.709 into P3 is simple.
It's one matrix manipulation and one linear interpolation.

The following code is taken from the [SimpleHDR sample](gdk-samples-list.md#graphics). 

```cpp
// The following is a color rotation matrix from Rec.709 into P3-D65.
static const float3x3 from709toP3_D65 =
{
    {0.822461969f, 0.1775380f, 0.0000000f},
    {0.033194199f, 0.9668058f, 0.0000000f},
    {0.017082631f, 0.0723974f, 0.9105199f}
};

// The following code is the original Rec.709 color but rotated into the P3 color space.
float3 Rec709 = mul(from709toP3_D65, hdrSceneValue.rgb);

// Treat the color as if it were originally mastered in the P3 color space.
float3 P3 = hdrSceneValue.rgb;

// Interpolate between Rec.709 and P3, but do so only for bright HDR values. The overall look of the image must remain the same.
float lum = max(max(hdrSceneValue.r, hdrSceneValue.g), hdrSceneValue.b);
float start = 1.0f;     // This is an HDR scene value where Rec.709 is still used.
float stop = 5.0f;      // This is an HDR scene value where full P3 is used.
float lerp = saturate((lum - start) / (stop - start));
float3 expandedColorInP3 = ((1.0f - lerp) * Rec709) + (lerp * P3);
```

This code expands the color space. 
Most of the image remains in the Rec.709 color space, but bright colors get expanded.
This reduces color de-saturation. 
For example, natural colors like skin tone don't change. 

As colors get brighter, they use color values in the P3 color space. 
The scene retains its color saturation instead of de-saturating. 

### Standard Dynamic Range auto tone mapping 

Standard Dynamic Range (SDR) auto tone mapping is another technique that has benefits when you move GPU work to the display hardware. 
SDR auto tone mapping is a process where a title provides an HDR image, and then the Xbox system automatically creates an SDR image from it. 
SDR images are used in real-time situations like Game DVR, broadcasting, and streaming. 

SDR auto tone mapping has the following benefits. 

* Gains in GPU performance by moving the work to the display hardware 
* Reduces memory and bandwidth 
* Simplifies title code 

Use these performance gains when you work with 120 Hz displays or Xbox Series S.

For more information, see the [HDRAutoToneMapping sample](gdk-samples-list.md#graphics). 

The two options for producing real-time SDR images for Game DVR, broadcasting and streaming are as follows.

* The title renders the SDR image into a second swap chain, using GPU processing and extra memory. 
* The title doesn't render a second swap chain. 
Instead, the Xbox Series X&#124;S display hardware generates the image at no cost in GPU performance or memory usage. 

#### Save time and memory by using the display hardware

If your title renders at 4K and you use triple buffering, allocate 96 MB of extra memory for the second swap chain to render your tone-mapped SDR image. 
However, if the display hardware does the processing, no memory allocation is required. 

With the GPU, the savings depend on how the title processes its tone mapper and color grading. 
The cost of the tone mapper is saved if it's arithmetic logic unit (ALU)-bound. 

If the tone mapper is bandwidth-bound, you can use a 3D LUT.
This saves you:

* 120 microseconds on Xbox Series X at 4K. 
* 120 microseconds on Xbox Series S at 1440p. 

120 microseconds might not seem like much, but if you're rendering 120 FPS, it's a valuable time savings. 
Developers spend considerable time trying to optimize performance by saving tens of microseconds.
Display-hardware processing helps achieve performance optimization.

### Display planes 

Processing display planes on the display hardware, rather than the GPU, results in additional performance gains. 
Using the display hardware, you can use various refresh rates, various color spaces, and various resolutions for each display plane. 
For example, you can render the UI at 4K and update it at 30 Hz, while the scene renders at 1440p and updates at 60 Hz. 
The display hardware then scales and composites the UI elements onto the title's final image. 

**Figure 14. Display hardware compositing planes.**

![Display hardware compositing planes](xf22-gr02-s27.png) 

Figure 14 shows the hardware display compositing two different planes.

Adoption of compositing on Xbox One has been low because:

* It's done in non-linear gamma space. 
* It can't be used with HDR. 

On Xbox Series X&#124;S compositing:

* Is done in linear gamma space. 
* Can be used with HDR if you're using auto tone mapping. 

<a id="120-hz-and-60-fps"></a>

## 120 Hz and 60 FPS+ 

The biggest benefit of a 120 Hz display could be that players can play 120 FPS games. 
However, a 120 Hz display can also be used with other frame rates. 

### HDMI bandwidth

Higher resolutions, higher refresh rates, and HDR require higher HDMI bandwidth. 
Higher bandwidth imposes restrictions on what the console can send to the display. 
HDMI specifications define the maximum bandwidth that can be transmitted between HDMI devices. 

#### HDMI 2.1

* 48 Gbps is sufficient bandwidth to send 4K HDR and 120 Hz at the same time. 
* Some displays support HDMI 2.1 on only one port and HDMI 2.0 on other ports. 

#### HDMI 2.0

* 18 Gbps isn't enough bandwidth to send 4K HDR and 120 Hz at the same time. 
* Available console display settings are 1080p at 120 Hz or 1440p at 120 Hz. 

In cases where the display can't process 4K HDR and 120 Hz at the same time, specify a mode preference in the API. 
For example, preferring a 120 Hz refresh rate for multiplayer mode and HDR for single-player mode.
This is shown in the following code example.

```cpp
auto preference = (GameMode == MultiPlayer) ?
                      XDisplayHdrModePreference::PreferRefreshRate :
                      XDisplayHdrModePreference::PreferHdr;
auto result = XDisplayTryEnableHdrMode(preference, nullptr);
bIsDisplayInHDRMode = (result == XDisplayHdrModeResult::Enabled);
```

You can switch your preference mode while your game renders. 
When you switch modes at runtime, you must call the following APIs in the correct order. 

1. XDisplayTryEnableHdrMode
1. GetDisplayModeListX
1. SetFrameIntervalX 
1. ScheduleFrameEventX

For more information, see the [Simple120Hz sample](gdk-samples-list.md#graphics). 

We recommend that you develop or test your game for HDMI 2.0 complexity. 
If your display supports HDMI 2.1, use Xbox Manager or xbconfig to emulate HDMI 2.0 bandwidth limitations.

**Figure 15. Emulating HDMI 2.0 bandwidth limitation in Xbox Manager.**

![Emulating HDMI 2.0 bandwidth limitation in Xbox Manager](xf22-gr02-s32.png)

Figure 15 shows the display settings in Xbox Manager.
To test HDMI 2.0 complexity, change the **Display connection** setting from **Auto** to **HDMI2**. 
Ensure that you change the setting back to **Auto** when you're done testing. 

### 60FPS Plus mode 

A display with 120 Hz allows you to do more than render at 120 FPS. 
There is now a *60FPS Plus* (60FPS+) mode. 
In this mode, the title renders with VSync locked at 60 Hz. 
However, it can run lock-free for frame rates faster than 60 FPS (for example, at 90 FPS) without screen tearing or frame stuttering. 
 

This mode requires the display to support 120 Hz and variable rate refresh (VRR). 
If it doesn't, the title automatically syncs to 60 Hz. 
VRR is used to display frames smoothly. 

Don't use 60 FPS+ mode if the target is 120 FPS. 
Instead, use D3D12XBOX_FRAME_INTERVAL_120_HZ without the 60FPS+ mode flag. 
This is shown in the following code example.

```cpp
typedef enum D3D12XBOX_FRAME_INTERVAL_FLAGS
{
    D3D12XBOX_FRAME_INTERVAL_FLAG_NONE = 0x0,
    D3D12XBOX_FRAME_INTERVAL_FLAG_60FPS_PLUS = 0x1,
} D3D12XBOX_FRAME_INTERVAL_FLAGS;

```

For more information, see the [Simple120Hz and Responsiveness samples](gdk-samples-list.md#graphics).

### 24 Hz and 40 Hz render modes

The following describes 24 FPS and 40 FPS render modes with 120 Hz displays. 

**24 Hz**

* The system presents five 120 Hz frames.
* These frames are useful for real-time cinematics.
* 24 FPS provides 8.33 ms in extra GPU time compared with 30 FPS. 
This can be used to improve visual quality.

**40 Hz**

* The system presents three 120 Hz frames. 
* If the title can't get to 60 FPS, 40 FPS is a good option.
* 40 FPS provides an extra 8.33 ms in GPU time when compared with 60 FPS. 

Check the display's support by  using `DisplayModeList`. 

|Definition                                 |Microseconds                                                                |
|---------------------------------|----------------------------------------------------------------|
|#define D3D12XBOX_FRAME_INTERVAL_120_HZ|8,333|
|#define D3D12XBOX_FRAME_INTERVAL_60_HZ|16,667|
|#define D3D12XBOX_FRAME_INTERVAL_40_HZ|25,000|
|#define D3D12XBOX_FRAME_INTERVAL_30_HZ|33,333|
|#define D3D12XBOX_FRAME_INTERVAL_24_HZ|41,667|

<a id="suspendresume"></a>

## Suspend/resume

A player can suspend your title at any time to switch to another game, app, or do something on Xbox Home, such as configure Console settings. 
The following conditions can cause display modes to change while your game is in a suspended or constrained mode.

* Console settings are switched between 60 Hz and 120 Hz 
* HDR is turned on or off in Console settings 
* The display is changed
* An HDMI cable is changed
* An audio/video receiver is added or removed 

A game must process suspend/resume and constrained/unconstrained states by using the following:

* `RegisterAppStateChangeNotification` 
* `RegisterAppConstrainedChangeNotification` 

Process these cases where there could be display mode changes. 
To do so, implement the four APIs from the following code example in your unconstrained or resume code. 

The following code example is from [Simple120Hz sample](gdk-samples-list.md#graphics). 

```cpp
void Sample::OnUnConstrained()
{
    TryEnableHDR(); // XDisplayTryEnableHdrMode
    RefreshSupportedIntervals(); // GetDisplayModeListX
    UpdateFrameInterval(); // SetFrameIntervalX and ScheduleFrameEventX
}
```

These four display-related APIs must be called in the correct order when resuming or un-constraining the game. 

<a id="hdr-game-calibration"></a>

## HDR game calibration 

The HDR game calibration app shows test patterns for determining the minimum and maximum display tone-map luminance. 
This allows a player to calibrate the console once, not for each game. 
The calibration values are stored in the system, per console. 
These values are used in the title's display mapper shader. 
HDR game calibration is supported on Xbox One and Xbox Series X&#124;S. 

**Figure 16. HDR game calibration.** 

![HDR game calibration](xf22-gr02-s39.png) 

Figure 16 shows the setting for starting the HDR game calibration app. 

**Figure 17. Calibration test patterns.**

![Calibration test patterns](xf22-gr02-s40.png) 

Figure 17 shows the three calibration luminance test patterns. 
They're based on the HDR Gaming Interest Group (HGiG) recommendations. 
They determine the darkest and  brightest details that can be seen on the display. 
Figure 17 shows where the calibration test finds the value where bright details start to clip. 

To retrieve the calibration values, use the following code example. 

```cpp
XDisplayHdrModeInfo CalibrationDataFromSystem; // Try to switch the display into HDR mode, and then retrieve the calibration data.
auto hdrModeResult = XDisplayTryEnableHdrMode(XDisplayHdrModePreference::PreferHdr,
                            &CalibrationDataFromSystem);
// Games generally determine maximum tone-map luminance from their own calibration screen.
// This is the maximum brightness where details start to clip.
maxTVBrightness = CalibrationDataFromSystem.maxToneMapLuminance;
```
### Calibration values: Option 1

Don't implement your own calibration screens. 
Use the values from the API.

* Don't implement the title calibration screen. 
* Use the API calibration values in the title's display mapper shader. 
* We recommend adding a title menu option to the calibration app by using the following deep-link code. 

  `#include <XLauncher.h>` 

  `XLaunchUri(nullptr, "hdrgamecalibration://");`

### Calibration values: Option 2

To implement a title-calibration screen, do the following. 

1. Contrast: Make a simple adjustment like `pow(x, displayGamma)`.
1. Brightness: Make a paper-white brightness adjustment.
1. Maximum brightness: Determine the maximum brightness clipping point.

Use the API calibration values as the default values.

* If the player doesn't use title calibration, the game still uses correct default values.
* If the player uses title calibration, the starting values are already correct.

**Figure 18. Calibration values: Option 2 example.**

![Calibration values: Option 2 example](xf22-gr02-s43.png) 

Figure 18 shows a scene that uses option 2.

For more information, see the [HDRCalibration sample](gdk-samples-list.md#graphics).

**Figure 19. Gears 5 HDR calibration screen.**

![Gears 5 HDR calibration screen](xf22-gr02-s44.png) 

Figure 19 shows the HDR calibration screen from Gears 5.
It doesn't use an objective test pattern. 
The screen shows how the game image is affected when calibration values are changed. 
This way, a player can see the effect of HDR on dark details, mid-tones, and brightness details. 
The player can switch to the actual rendered game.

<a id="dolby-vision-for-gaming"></a>

## Dolby Vision for gaming 

Support for Dolby Vision for media apps, like Netflix, has been available since Xbox One S was released. 
Support for Dolby Vision for gaming was added in mid-2021, but only on Xbox Series X&#124;S. 

Dolby Vision benefits:

* Simplifies content creation. 
* Artistic intent is preserved across all Dolby Vision displays. 
* A player experiences the game as you mastered it during development. 
* HDR calibration isn't necessary, so the HDR game calibration app isn't relevant. 

### Dolby Vision: Option 1 (native Dolby Vision)

* The title implements native Dolby Vision as middleware by using the Software Implementation Development Kit (SIDK) from Dolby. 
* Static display mapping and dynamic display mapping are supported. 
* Native Dolby Display Vision includes tone mappers for HDR10 and SDR. 
* The GPU cost varies by the selected option. 

**Figure 20. Option 1: Native Dolby Vision.** 

![Option 1: Native Dolby Vision](xf22-gr02-s47.png) 

Figure 20 shows the native Dolby Vision process. 

### Dolby Vision: Option 2 (automatic Dolby Vision) 

* The Xbox system automatically converts HDR10 to Dolby Vision. 
* The system applies the static display mapper from Dolby. 
* The title output is HDR10. 
* The title doesn't detect Dolby Vision. 
* Titles can opt out of Dolby Vision. 
* There's no GPU cost. Everything is done by using the display hardware. 

Ensure that Dolby Vision is enabled in the console display settings.
You can use the **4K TV details** option to verify if the attached display supports Dolby Vision.

**Figure 21. Console display settings.**

![Option 2: Console display settings](xf22-gr02-s49a.png) 

**Figure 22. Option 2: 4K TV (display) details in the console display settings.**

![Option 2: 4K TV details in the console display settings](xf22-gr02-s49b.png) 

Figures 21 and 22 show the **General TV and display options** settings for playing games on Xbox.

<a id="auto-hdr"></a>

## Auto HDR

The Auto HDR feature automatically adds HDR to SDR titles at a system level. 
This feature is usually applied to backward-compatible titles.
However, it's also available for GDK titles. 
Because Auto HDR is processed by the display hardware, there is no additional cost for CPU, GPU, memory, bandwidth, or latency.
Auto HDR doesn't change the original artistic intent of the SDR image. 

Auto HDR has the following benefits.

* Adds up to 1,000 nits of extra range in brightness. 
* Adds extra range in colors up to the P3-D65 color space. 

We recommend that you implement native HDR.
If you can't, Auto HDR is great for getting an easy visual improvement over SDR. 
Auto HDR optimizes the HDR calibration values for the attached display. 

### Simulated HDR images example

HDR images can't be shown here, but figure 23 simulates the effect on an SDR display.

**Figure 23. Simulated HDR images example.** 

![Simulated HDR images example](xf22-gr02-s53.png) 

Figure 23 shows the SDR image on the left.
The simulated Auto HDR image is on the right. 
Note how the overall look of the image in both views stays the same.
The goal of using Auto HDR is to enhance the visual quality of the image, not change its artistic intent.

In the SDR image on the left, the brightest pixels are around the bright reflections on the water's surface. 
Because it's SDR, those pixels are white, not bright. 

In the image on the right that is enhanced by Auto HDR, the bright highlights from the light that is reflected on the water's surface go up to 1,000 nits in brightness.
The highlights aren't only brighter, but they're also more detailed.
The light-blue circular light under the raft is more colorful because it's in the P3 color space. 

**Figure 24. Heat map.** 

![Heat map](xf22-gr02-s53p.png) 

Figure 24 shows a heat map that indicates where the Auto HDR enhancements are in the scene .
Colors that are brighter than the SDR range are indicated by bright Auto HDR values in yellow and orange. 
The heat map provides a visualization of how the image is enhanced, not changed, where appropriate. 

### Auto HDR and GDK titles

To enable Auto HDR, do the following as shown in the code example. 

1. Switch the display into HDR mode. 
1. Add the enable Auto HDR flag during Direct3D device creation.

```cpp 
// Try to switch the display into HDR mode
auto result = XDisplayTryEnableHdrMode(XDisplayHdrModePreference::PreferHdr, nullptr);

if (result == XDisplayHdrModeResult::Enabled)
{â€‹
    // Specify the Auto HDR flag during Direct3D device creation.
    params.CreateDeviceFlags = D3D12XBOX_CREATE_DEVICE_FLAG_ENABLE_AUTO_HDR;
}â€‹

// Create the Direct3D device.
HRESULT hr = D3D12XboxCreateDevice(...);
```
This code produces the same visual results as backward-compatible Auto HDR does, but there are some minor differences for players. 

* The player isn't informed that the title uses Auto HDR. 
* An Auto HDR indicator isn't on the Xbox Dashboard. 
* Switching to Auto HDR in Console settings doesn't have an effect on a GDK title's Auto HDR. 

### Auto HDR recommendations

Use a high-precision swap buffer format.

* Use R9G9B9E5 or R10G10B10A2.
* R9G9B9E5 is best because it gives the highest color precision.
* Avoid using R8G8B8A8 because it can introduce banding.

Avoid using pure white heads up displays (HUDs) and UI elements. 

* Pure white pixels result in 1,000 nits. They're too bright for the HUD or UI.
* Use a linear brightness scale to dim the HUD or UI when in HDR.

Reduce bloom strength. 

* Details in bright areas look better than large bright blobs that have little detail.

For more information, see the [AutoHDR sample](gdk-samples-list.md#graphics).

### Auto HDR demo videos

[Gears of War Ultimate:](https://youtu.be/StYt-xGX76k)

[Prey:](https://youtu.be/N-MJPbCciho)

These side-by-side demo videos are of backward-compatible games that use Auto HDR. 
The demos are best viewed on an HDR display. 

<a id="summary-the-display-hardware-is-very-capable"></a>

## Summary

Offload GPU work.

* Color space conversations
* Gamma curves
* SDR auto tone mapping
* Display planes

Use advanced features.

* Dolby Vision
* Auto HDR

120 Hz allows 24/40/60 FPS+. 

Use HDR game calibration values.

### Samples related to this topic 

* AutoHDR
* HDRAutoToneMapping
* HDRCalibration
* HDRDisplayMapping
* HDRPrecision
* ResponsivenessSample
* Simple120Hz
* SimpleHDR

For more information, see these [samples on the GDK console samples page](gdk-samples-list.md#graphics). 

For download instructions, see [Download the Microsoft Game Development Kit console samples mentioned in this topic](#gdk-graphics-samples).

<a id="next-steps"></a>

## Next steps

If you'd like to review information from the presentation materials related to this overview, download the following files from [Xbox Developer Download Secure Data Storage (SDS)](https://www.microsoft.com/en-us/software-download/gdk).

* Slide deck: Harnessing the power of the Xbox Series X&#124;S HDR and display hardware.pptx in Xfest 2022 Graphics Track PowerPoints (Xfest2022GfxPPTs.ZIP)
* Video presentation: GR02.mp4 in Xfest 2022 Graphics Track Videos (Xfest2022GfxVids.ZIP)

### Download the Microsoft PowerPoint presentations and videos 

1. Go to [Game Development Kit (GDK) downloads](https://www.microsoft.com/en-us/software-download/gdk).

1. Under <b>Select file type</b>, select **Conference Materials**, and then select **Confirm**.

1. Under <b>Select build/version number</b>, choose one of the following graphics presentations.

   * Xfest 2022 Graphics Track PowerPoints

   * Xfest 2022 Graphics Track Videos

1. Select <b>Download Now</b>, and then wait for the .zip file to finish downloading.

1. Go to your local Downloads folder, and then unzip (extract) the files from the compressed folder.

<a id="gdk-graphics-samples"></a>

### Download the Microsoft Game Development Kit console samples mentioned in this topic

1. Go to [Game Development Kit (GDK) downloads](https://www.microsoft.com/en-us/software-download/gdk).

1. Under <b>Select file type</b>, select **GDK**, and then select **Confirm**.

1. Under <b>Select build/version number</b>, choose the most recent **Microsoft GDKX (Sample only)** option.

1. Select <b>Download Now</b>, and then wait for the .zip file to finish downloading.

1. Go to your local Downloads folder, and then unzip (extract) the files from the compressed folder.

1. Select **GDKSamples** > **Graphics**, and then search for the sample.

<a id="see-also"></a>

## See also

[High dynamic range (HDR) output](../features\graphics\overviews/hdr-support.md)

[XDisplayTryEnableHdrMode](../reference\system\xdisplay\functions/xdisplaytryenablehdrmode.md)

[120Hz Support](../features\graphics\overviews/one-twenty-hz-support.md)

[Dolby Vision for Gen9 Xbox Gaming](../features\graphics/dolby-vision-for-gaming.md)


