---
author: aablackm
title: "PIX3 (API contents)"
description: "PIX3 API reference material for the Microsoft Game Development Kit (GDK)."
kindex:
- Pix3
- PIX, Pix3
ms.author: mattployhar
ms.topic: article
edited: 06/13/2019
ms.date: '08/01/2022'
permissioned-type: public
---

# PIX3  

PIX3 API reference material for the Microsoft Game Development Kit (GDK).  

  
## Functions  
  
| Function | Description |  
| --- | --- |  
| [ConfigureL2IPMCs](./functions/configurel2ipmcs.md) | Configures performance counters inside the L2 caches. |  
| [ConfigureNBPMCs](./functions/configurenbpmcs.md) | Configures the four hardware Performance Monitor Counters (PMCs) inside the north bridge to enable a title to read the counters directly for the title code. |  
| [ConfigurePMCs](./functions/configurepmcs.md) | Configures the four hardware Performance Monitor Counters (PMCs) to enable a title to read the counters directly for the title code. |  
| [GetPMCValue](./functions/getpmcvalue.md) | Gets the value of a hardware Performance Monitor Counter (PMC). |  
| [PIX_COLOR](./functions/pix_color.md) | Specifies a particular color for an event. |  
| [PIX_COLOR_INDEX](./functions/pix_color_index.md) | Specifies a set of unique event categories and lets PIX choose the colors to represent each category. |  
| [PIXBeginCapture](./functions/pixbegincapture.md) | Starts a programmatically controlled PIX capture. |  
| [PIXBeginEvent](./functions/pixbeginevent-overloads.md) | Starts a user-defined event for a timing capture of CPU activity, to be displayed in the System Timing Capture feature of PIX. |  
| [PIXEndCapture](./functions/pixendcapture.md) | Stops a programmatically controlled capture that was started with `PIXBeginCapture`. |  
| [PIXEndEvent](./functions/pixendevent-overloads.md) | Defines the end of a user-defined event. |  
| [PIXGetCaptureState](./functions/pixgetcapturestate.md) | Retrieves the type of captures in progress, as a set of flags. |  
| [PIXGetPowerMetrics (NDA topic)](./functions/pixgetpowermetrics.md) | Returns the current power load on Xbox Series consoles |  
| [PIXRecordMemoryAllocationEvent](./functions/pixrecordmemoryallocationevent.md) | Records a memory allocation event. |  
| [PIXRecordMemoryFreeEvent](./functions/pixrecordmemoryfreeevent.md) | Records a memory freeing event. |  
| [PIXReportCounter](./functions/pixreportcounter.md) | Displays a user-defined counter in the PIX UI. |  
| [PIXScopedEvent](./functions/pixscopedevent-overloads.md) | Creates a user-defined event for a timing capture of CPU activity, to be displayed in the **Timing Capture** feature of Performance Investigator for Xbox (PIX). |  
| [PIXSetMarker](./functions/pixsetmarker-overloads.md) | Inserts a marker into the CPU timeline in the PIX System Timing Capture window, when a particular user-defined event occurs. |  
  
## Structures  
  
| Structure | Description |  
| --- | --- |  
| [PIXCaptureParameters](./structs/pixcaptureparameters.md) | Parameters for PIXBeginCapture. |  
| [PIXPowerMetrics (NDA topic)](./structs/pixpowermetrics.md) | Parameter for PIXGetPowerMetrics |  
  

<a id="pixgpucaptureapis"></a>

## PIX GPU capture APIs

For more information, see [PIX GPU capture APIs (NDA topic)](../tools\tools-console\pix/pix.md).

## Conceptual documentation

- [ATG Systems Engagement Checklist](../../../gdk-dev/atg-engagement/atg-systems-engagement.md)
- [Tool and automation APIs](../../../gdk-dev/console-dev/debug/atoc-api-tools-dev-env.md)
- [Analyzing CPU performance (contents)](../../../tools/tools-console/pix/cpu-performance.md)
- [PIX API reference](../../../tools/tools-console/pix/pix-api-reference.md)
- [Xbox Hang Investigation Tool (XHIT)](../../../tools/tools-console/xhit/xhit-tool.md)

## See also
[PIX overview (NDA topic)](../tools\tools-console\pix\gpu/pix-gpu-resources.md)  
[Tools API reference](../reference\tools/gc-reference-tools-toc.md)  


