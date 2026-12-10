---
author: aablackm
title: "Opening programmatic Timing Captures"
description: "Describes the steps required to open a programmatic Timing Capture in PIX."
kindex: Opening Programmatic Timing Captures
ms.author: stevenpr
ms.topic: article
edited: 10/22/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# Opening programmatic Timing Captures

Captures taken with the [PIXBeginCapture](../../../reference/tools/pix3/functions/pixbegincapture.md) API must go through a conversion process before they can be viewed in PIX. When captures are taken programmatically, only the raw profiling data is stored. This data must go through an analysis pass before it can be viewed in PIX.

After taking a programmatic capture, use [xbcp](../commandlinetools/xbcp.md) to copy the programmatic capture back to your development PC.

```cpp
xbcp /x/title xd:\timingcapture.pevt timingcapture.pevt
```

Pevt files are registered with the system during setup. As such, the capture, once copied to the PC, can be converted and opened with a double click from explorer. The new capture is untitled and needs to be saved to skip the conversion step in the future.

Alternatively, use the **Convert Trace** menu items in PIX to convert your .pevt file to an .xpix file as shown in the following figure.

![Convert an offline capture to a Timing Capture](pix_convert_offline_timing_capture.png)

The resulting file can now be viewed in PIX.

## See also  

 [PIX](../tools\tools-console\pix\gpu/pix-gpu-resources.md)

 [Timing Captures](./new-timing-captures.md)


