---
author: M-Stahl
title: "XDspActivationOptions"
description: "XDSP activation options."
kindex: XDspActivationOptions
ms.author: zibrahim
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: private
---

# XDspActivationOptions  

XDSP activation options.    

## Syntax  
  
```cpp
enum class XDspActivationOptions  : uint32_t  
{  
    None = 0,  
    Deinterleaved = 2,  
    EnablePolarFormat = 4,  
    StereoImpulseResponse = 8,  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| None | No options are set. |  
| Deinterleaved | When set, the input data provided must be deinterleaved. Output data will be deinterleaved. This should only be used if [XDspActivationParameters::channelCount](../structs/xdspactivationparameters.md) is equal to 2. |  
| EnablePolarFormat | Enable frequency domain polar format for [XDspProcessType::ForwardFourierTransform](./xdspprocesstype.md) output or [XDspProcessType::InverseFourierTransform](./xdspprocesstype.md) input. Default is **Cartesian** format. This flag should not be used with [XDspProcessType::Convolution](./xdspprocesstype.md). |  
| StereoImpulseResponse | Treat the impulse response as stereo deinterleaved data. This should be only used if [XDspActivationParameters::channelCount](../structs/xdspactivationparameters.md) is equal to 2, otherwise the impulse response will be treated as mono. If this is not set and the channel count is 2, the mono impulse response will be applied to both the channels. |  
  
## Requirements  
  
**Header:** XDspAudio.h

**Supported platforms:** Xbox Series X&#124;S  

## See also  
[XDSP](../reference\audio\xdspaudio/xdspaudio_members.md)  
[XDspProcessType](./xdspprocesstype.md)  
[XDspActivationParameters](../structs/xdspactivationparameters.md)  
[XDspCommand](../structs/xdspcommand.md)  
[Overview of a single stream Convolution using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-convolution-with-envelope.md)  
[Overview of a single stream FFT/IFFT using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-fft-ifft.md)  


