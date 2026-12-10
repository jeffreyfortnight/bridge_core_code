---
author: stevenjpr
title: "PIXGetPowerMetrics"
description: "Returns the current power load on Xbox Series consoles"
kindex:
- PIXGetPowerMetrics
ms.author: stevenpr
ms.topic: reference
edited: 06/13/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: private
---

# PIXGetPowerMetrics  
  
Returns the current power load on Xbox Series consoles.

> [!NOTE]
> The power load value is not supported on the Xbox One family of consoles.  On those consoles, the [PIXPowerMetrics](../structs/pixpowermetrics.md) structure that is populated by PIXGetPowerMetrics will always contain a power load value of 0.
  
PIXGetPowerMetrics helps developers track their title's overall power draw. This API was designed to allow developers to make targeted changes, that are not visible to the player, but help reduce the overall power usage of their title running on the console.

## Syntax  
  
```cpp
HRESULT PIXGetPowerMetrics(PPIXPowerMetrics metrics)
```  
  
### Parameters  
  
*metrics* &nbsp;&nbsp;  
Type: PPIXPowerMetrics  

A pointer to a [PIXPowerMetrics](../structs/pixpowermetrics.md) structure.  Upon return, the `GpuAvgPowerLoadPct` field of the PIXPowerMetrics structure is populated with the current power load value on the console.  On Xbox Series consoles the power load value is a percentage from 0 to 100.  On the Xbox One family of consoles, the power load value will always be 0.

### Return value  
  
Type: HRESULT  
  
## Remarks

The power load value returned by PIXGetPowerMetrics is the same value reported by the `Load %` counter under the `Power Monitor` node of PIX's [System Monitor](../tools\tools-console\pix/pix-system-monitor.md).  This value is also displayed on the [front panel](../gdk-dev\console-dev\dev-kits\concepts/scorpio-frontpanel.md) of Xbox Development Kits.

When determining the power load for an Xbox Series S console,  the value returned from PIXGetPowerMetrics while running in `Lockhart profiling mode` on a Xbox Series X Dev Kit can be used to tune a title, but to get accurate readings (for carbon emission calculations, for example), PIXGetPowerMetrics should be called directly on a Xbox Series S Test Kit.


## Requirements  
  
**Header:** pix3.h
  
**Library:** pixevt.lib
  
**Supported platforms:** Xbox Series consoles 
  
## See also  
  
[PIX3](../tools\tools-console\pix/pix.md)  
[PIX](../tools\tools-console\pix/pix.md)  
[PIXPowerMetrics](../structs/pixpowermetrics.md)  


