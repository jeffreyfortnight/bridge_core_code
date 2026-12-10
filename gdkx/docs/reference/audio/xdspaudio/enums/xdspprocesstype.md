---
author: M-Stahl
title: "XDspProcessType"
description: "XDSP process type."
kindex: XDspProcessType
ms.author: zibrahim
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XDspProcessType  

XDSP process type.    

## Syntax  
  
```cpp
enum class XDspProcessType  : uint32_t  
{  
    None = 0,  
    Convolution = 1,  
    ForwardFourierTransform = 2,  
    InverseFourierTransform = 3,  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| None | Invalid processing type. |  
| Convolution | Convolution of a signal with an impulse response. |  
| ForwardFourierTransform | Forward Fast Fourier Transform. |  
| InverseFourierTransform | Inverse Fast Fourier Transform. |  
  
## Requirements  
  
**Header:** XDspAudio.h

**Supported platforms:** Xbox Series X&#124;S  

## See also  
[XDSP](../reference\audio\xdspaudio/xdspaudio_members.md)  
[XDspActivationParameters](../structs/xdspactivationparameters.md)  
[XDspActivationOptions](./xdspactivationoptions.md)  
[Overview of a single stream Convolution using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-convolution-with-envelope.md)  
[Overview of a single stream FFT/IFFT using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-fft-ifft.md)  
  
  


