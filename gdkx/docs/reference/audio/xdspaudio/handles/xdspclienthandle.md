---
author: M-Stahl
title: "XDspClientHandle"
description: "XDSP client handle."
kindex: XDspClientHandle
ms.author: zibrahim
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: private
---

# XDspClientHandle  

XDSP client handle.    

## Syntax  
  
```cpp
typedef struct XDSPClient * XDspClientHandle;  
```  

## Remarks  

Returned by [XDspConnect](../functions/xdspconnect.md) to be used with [XDspActivate](../functions/xdspactivate.md) and [XDspDisconnect](../functions/xdspdisconnect.md) calls.

## Requirements  
  
**Header:** XDspAudio.h

**Supported platforms:** Xbox Series X&#124;S  
  
## See also  
[XDSP](../reference\audio\xdspaudio/xdspaudio_members.md)  
[XDspActivate](../functions/xdspactivate.md)  
[XDspConnect](../functions/xdspconnect.md)  
[XDspDisconnect](../functions/xdspdisconnect.md)  
[Overview of a single stream Convolution using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-convolution-with-envelope.md)  
[Overview of a single stream FFT/IFFT using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-fft-ifft.md)  


