---
title: "Testing With Custom Resolution"
description: "Recommendations for testing your game with custom resolution."
author: morganb
ms.author: morganb
ms.topic: article
kindex: Testing With Custom Resolution
edited: 00/00/0000
ms.date: '08/25/2022'
permissioned-type: private
---

# Testing With Custom Resolution

Rendering different resolutions and aspect ratios may affect your game's performance or visual layout. Microsoft recommends testing your game at different resolutions and aspect ratios to ensure it runs well on every device it streams to.

## What To Look For

The most likely categories of issues are:

1. Performance-related: Frame rate drops, crashes, or race conditions caused by performance differences rendering at a higher or lower resolution. These could also be impacted by changes in field-of-view (for example, because a wider screen shows more enemies at once, leading to a lower frame rate). The tools you normally use for performance testing, such as PIX, will work for custom resolution as well.
2. Visual/UI layout: Issues like the examples below may occur, especially with UI overlays.

### For a game intended to look like this:

![The Xbox logo, being displayed correctly](game-streaming-good-logo.png)

### Look for issues like:

Stretched or squashed images/text. If the whole screen looks stretched like the image below, there may be a mismatch between backbuffer resolution and the values passed to XGameStreamingSetResolution.

![The Xbox logo, stretched to the wrong aspect ratio](game-streaming-logo-stretched.png)

This may happen if rendering makes incorrect aspect ratio assumptions.

#### Cut-off images/text

![The Xbox logo, cut off on one side](game-streaming-logo-cutoff.png)

This may happen if UI layout makes incorrect resolution or aspect ratio assumptions.

#### UI Overlap

![The Xbox logo, with text overlapping the image incorrectly](game-streaming-logo-overlap.png)

This may happen if UI element sizes and placements do not scale appropriately for different resoultions or aspect ratios.

> [!NOTE]
> If your device's screen or window doesn't match the stream resolution, black letter or pillar bars will be added automatically, so cases like this may be expected:

![The Xbox logo, with black bars on the sides](game-streaming-logo-letterbox.png)

## Setting up Testing

To test custom resolution, you need to stream from an Xbox Series X Dev Kit. See [here](./game-streaming-web-content-test-application.md) for instructions to set up streaming. While it is possible to test with a variety of client devices, the easiest way to test custom resolution is by streaming to Edge on a PC. On that PC, you can resize the stream window to different resolutions to test them.

Using the Edge developer tools, you can set a window to the specific sizes of your choice to ensure consistent testing. To do that:

1. Open the Xbox Game Streaming Remote Connect page and connect to your devkit
2. Open the Edge Developer Tools from the â€¦>More Tools submenu
3. Click the Toggle Device Emulation button in the upper-left corner with the phone/tablet icon
4. Choose devices from the menu of presets next to the resolution at the top or add your own resolutions by choosing Edit from the menu and clicking Add Custom Device. If you add a custom device, set the Device Pixel Ratio to 1. Note that the "Responsive" setting that lets you change resolutions applies a multiplier to the pixel values you choose based on your PC's scaling settings, so it's more difficult to ensure the correct resolution using that setting.
5. Change emulated devices or click the Rotate button to trigger a DisplayDetails update event

## Ensuring Test Coverage

If your game supports a fixed set of resolutions, then ensuring each of those resolutions works should provide good coverage. However, if your game can scale to arbitrary resolutions, testing these four boundary cases should help expose most issues:

1. Maximum pixel count: Run your game at a resolution that hits the `maxPixelCount` value you pass to [XGameStreamingGetDisplayDetails](../../../reference/system/xgamestreaming/functions/xgamestreaminggetdisplaydetails.md). This should help expose any performance issues. Note that you may pass a larger value than Xbox Game Streaming currently supports (as of September 2022, the maximum streaming resolution is equivalent to 1080p: 2073600 pixels; this may increase in the future). To test with higher resolutions than streaming currently supports, you can render at a 16:9 aspect ratio and test your game without streaming. If you set `maxPixelCount` to the number of pixels your game would normally render on the current system device type, this may also be covered by your normal testing.
2. Minimum resolution: The minimum streaming resolution is 640x360. Test this resolution (or your game's minimum resolution, whichever is larger) to find race conditions from unusually fast rendering and find UI elements that get cut off at low resolutions.
3. Widest supported aspect ratio: Choose a resolution matching your `widestSupportedAspectRatio` value to find issues with UI layout or a wide camera field of view. As of September 2022, the maximum width for streaming is 2560 pixels (which may increase in the future); with the minimum height of 360 pixels, that is a 64:9 aspect ratio.
4. Tallest supported aspect ratio: Choose a resolution matching your `tallestSupportedAspectRatio` value to find issues with UI layout or a tall camera field of view. As of September 2022, the maximum height for streaming is 1440 pixels (which may increase in the future); with the minimum width of 640 pixels, that is a 4:9 aspect ratio.

## See also

[Custom Resolution Overview](game-streaming-custom-resolution-overview.md)

