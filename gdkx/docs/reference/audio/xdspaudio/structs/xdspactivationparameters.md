---
author: M-Stahl
title: "XDspActivationParameters"
description: "XDSP activation parameters."
kindex: XDspActivationParameters
ms.author: zibrahim
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XDspActivationParameters  

XDSP activation parameters.    

## Syntax  
  
```cpp
typedef struct XDspActivationParameters {  
    XDspProcessType type;  
    XDspActivationOptions options;  
    uint32_t blockFrameCount;  
    uint32_t channelCount;  
    uint32_t impulseResponseLengthInFloats;  
    float* impulseResponse;  
} XDspActivationParameters  
```
  
### Members  
  
*type*  
Type: [XDspProcessType](../enums/xdspprocesstype.md)  
  
For each activation, there is only one valid processing type. For example, if forward and inverse FFT are required, two XDSP streams must be activated one for each type.  
  
*options*  
Type: [XDspActivationOptions](../enums/xdspactivationoptions.md)  
  
Activation options.  
  
*blockFrameCount*  
Type: uint32_t  
  
Number of frames per input and output block of data that would be passed to XDSP via [XDspSubmitCommand](../functions/xdspsubmitcommand.md). This value must be a power of two. 512, 1024 are the supported values for [XDspProcessType::Convolution](../enums/xdspprocesstype.md). 512, 1024, 2048 are the supported values for [XDspProcessType::ForwardFourierTransform](../enums/xdspprocesstype.md) and [XDspProcessType::InverseFourierTransform](../enums/xdspprocesstype.md).  
  
*channelCount*  
Type: uint32_t  
  
1 for mono input stream, or 2 for stereo input stream for [XDspProcessType::Convolution](../enums/xdspprocesstype.md). This should always be set to 1 for [XDspProcessType::ForwardFourierTransform](../enums/xdspprocesstype.md) and [XDspProcessType::InverseFourierTransform](../enums/xdspprocesstype.md).  
  
*impulseResponseLengthInFloats*  
Type: uint32_t  
  
Impulse Response length that will be used during [XDspProcessType::Convolution](../enums/xdspprocesstype.md) processing, in units of floats. As an example, if the impulse response contains `N` number of complex float value pair samples, then this value should be set to `N * 2`, as each complex float value pair is represented using two floats. For [XDspProcessType::ForwardFourierTransform](../enums/xdspprocesstype.md) and [XDspProcessType::InverseFourierTransform](../enums/xdspprocesstype.md) this parameter must be zero.  
  
*impulseResponse*  
Type: float*  
  
Buffer of length (`impulseResponseLengthInFloats * sizeof(float)`) bytes that hold the impulse response as a series of complex float values (pair of real and imaginary values). This means that the buffer will have (`impulseResponseLengthInFloats / 2`) number of complex float value pairs. The buffer length must be (`impulseResponseLengthInFloats * sizeof(float) * channelCount`) bytes, if [XDspActivationOptions::StereoImpulseResponse](../enums/xdspactivationoptions.md) is set and [XDspActivationParameters::channelCount](./xdspactivationparameters.md) is equal to 2. For [XDspProcessType::ForwardFourierTransform](../enums/xdspprocesstype.md) and [XDspProcessType::InverseFourierTransform](../enums/xdspprocesstype.md) this parameter must be set to nullptr. This buffer need not be from the *baseBuffer* registered by [XDspConnect](../functions/xdspconnect.md).

## Requirements  
  
**Header:** XDspAudio.h

**Supported platforms:** Xbox Series X&#124;S  
  

## Conceptual documentation

- [Overview of XDSP Impulse Response Reduction](../features\console\audio\overviews/xdsp-overview-ir-reduction.md)
- [Overview of a single stream Convolution with Envelope using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-convolution-with-envelope.md)
- [Overview of a single stream Convolution using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-convolution-with-envelope.md)

## See also  
[XDSP](../reference\audio\xdspaudio/xdspaudio_members.md)  
[XDspProcessType](../enums/xdspprocesstype.md)  
[XDspActivationOptions](../enums/xdspactivationoptions.md)  
[XDspSubmitCommand](../functions/xdspsubmitcommand.md)  
[XDspActivationParameters](./xdspactivationparameters.md)  
[XDspConnect](../functions/xdspconnect.md)  
[Overview of a single stream Convolution using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-convolution-with-envelope.md)  
[Overview of a single stream FFT/IFFT using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-fft-ifft.md)  


