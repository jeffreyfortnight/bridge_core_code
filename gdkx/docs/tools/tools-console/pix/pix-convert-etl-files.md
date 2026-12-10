---
author: stevenjpr
title: "Converting an etl file to a Timing Capture"
description: "Describes the steps required to convert an etl file to a Timing Capture."
kindex: Convert etl file
ms.author: stevenpr
ms.topic: article
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# Converting an etl file to a Timing Capture

The **Convert** menu under the **Home** tab in PIX can be used to create a [Timing Capture](./new-timing-captures.md) by converting an etl file collected using [xbPerf](../commandlinetools/xbperf.md), [xperf](/windows-hardware/test/wpt/xperf-command-line-reference) or any other tool capable of generating etl files.

Creating a Timing Capture from an etl file allows you to use the [CPU sampling](./pix.md), [memory](./pix.md) and [file io](./pix.md) profiling features of Timing Captures to analyze your etl data.

To convert an etl file, enter it's file name in the  **Source File** field on the **Convert** menu, change the **Target File** field if desired, and select the process you'd like to analyze from the **Target Process** table. Select **Convert** or **Convert and Open** to create the Timing Capture.

![Screenshot of converting an etl file to a PIX Timing Capture](xbperf_pix_convert.png)

If needed, [configure the symbol path settings](./pix.md) so PIX can resolve the symbols for the process you are analyzing.

> [!NOTE]
> Timing Captures created by converting etl files do not contain data for PIX events and markers, GPU timings, counters, or controller input data.

## See also  

 [PIX](../tools\tools-console\pix\gpu/pix-gpu-resources.md)

 [Timing Captures](./new-timing-captures.md)

 [xbPerf](../commandlinetools/xbperf.md)  


