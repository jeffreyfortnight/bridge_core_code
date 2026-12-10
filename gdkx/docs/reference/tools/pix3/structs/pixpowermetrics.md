---
author: stevenjpr
title: "PIXPowerMetrics"
description: "Parameter for PIXGetPowerMetrics"
kindex:
- PIXPowerMetrics
ms.author: stevenpr
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# PIXPowerMetrics  

This structure is a parameter for the [PIXGetPowerMetrics](../functions/pixgetpowermetrics.md) API.

## Syntax  

```cpp
typedef struct _PIXPowerMetrics
{
    float GpuAvgPowerLoadPct;
    float reserved[3];
} PIXPowerMetrics;

typedef PIXPowerMetrics* PPIXPowerMetrics;
```

### Members  
  
*GpuAvgPowerLoadPct*
Type: float

The current power load value on the console.  On Xbox Series consoles the power load value is a percentage from 0 to 100.  On the Xbox One family of consoles, the power load value will always be 0.

*reserved*  
Type: float[3]  

Reserved for future use.  
  
## Requirements  

**Header:** pix3.h
  
**Supported platforms:** Xbox Series consoles   
  
## See also  
[PIX](../tools\tools-console\pix/pix.md)  
[pix3](../tools\tools-console\pix/pix.md)  
[PIXGetPowerMetrics](../functions/pixgetpowermetrics.md)  


