---
author: M-Stahl
title: "XDspStreamHandle"
description: "XDSP stream handle."
kindex: XDspStreamHandle
ms.author: zibrahim
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: private
---

# XDspStreamHandle  

XDSP stream handle.    

## Syntax  
  
```cpp
typedef struct XDSPStream * XDspStreamHandle;  
```  

## Remarks  

A *XDspStreamHandle* will be returned by [XDspActivate](../functions/xdspactivate.md) to be used with [XDspSubmitCommand](../functions/xdspsubmitcommand.md) and [XDspDeactivate](../functions/xdspdeactivate.md).

## Requirements  
  
**Header:** XDspAudio.h

**Supported platforms:** Xbox Series X&#124;S  
  
## See also  
[XDSP](../reference\audio\xdspaudio/xdspaudio_members.md)  
[XDspActivate](../functions/xdspactivate.md)  
[XDspDeactivate](../functions/xdspdeactivate.md)  
[XDspSubmitCommand](../functions/xdspsubmitcommand.md)  
[Overview of a single stream Convolution using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-convolution-with-envelope.md)  
[Overview of a single stream FFT/IFFT using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-fft-ifft.md)  


