---
author: M-Stahl
title: "XDspCommand"
description: "XDSP command."
kindex: XDspCommand
ms.author: zibrahim
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XDspCommand  

XDSP command.    

## Syntax  
  
```cpp
typedef struct XDspCommand {  
    float beginScale;  
    float endScale;  
    float* inputBlockBuffer;  
    float* outputBlockBuffer;  
    float* blockBufferMultiplier;  
} XDspCommand  
```
  
### Members  
  
*beginScale*  
Type: float  
  
Default value is 1.0. This parameter is only used for [XDspProcessType::Convolution](../enums/xdspprocesstype.md) processing.

*endScale*  
Type: float  
  
Default value is 1.0. This parameter is only used for [XDspProcessType::Convolution](../enums/xdspprocesstype.md) processing. If neither *beginScale* nor *endScale* are 1.0, then all the input or output frames will be scaled according to the following formula:<br/>
`outputBlockBuffer[i] = outputBlockBuffer[i] * (XDspCommand::beginScale + (i * step))`
where `step = (XDspCommand::endScale - XDspCommand::beginScale) / XDspActivationParameters::blockFrameCount`

Please see the samples in the GDK download portal [https://aka.ms/gdkdl](https://aka.ms/gdkdl) for an example of using these parameters to ramp up/down.

*inputBlockBuffer*  
Type: float*  
  
Input buffer to hold one input block of frames of [XDspActivationParameters::blockFrameCount](./xdspactivationparameters.md) that will be passed to [XDspSubmitCommand](../functions/xdspsubmitcommand.md). This buffer must be part of the memory registered by [XDspConnect](../functions/xdspconnect.md). It must also be 16-byte aligned.  
  
*outputBlockBuffer*  
Type: float*  
  
Output buffer to hold one output block of frames of [XDspActivationParameters::blockFrameCount](./xdspactivationparameters.md) that the processing engine will write to this buffer must be part of the memory registered by [XDspConnect](../functions/xdspconnect.md). It must also be 16-byte aligned.  
  
*blockBufferMultiplier*  
Type: float*  
  
A buffer to hold one block of [XDspActivationParameters::blockFrameCount](./xdspactivationparameters.md) frames that will be passed to [XDspSubmitCommand](../functions/xdspsubmitcommand.md). If this parameter is not NULL, then frame in this buffer will be multiplied by the corresponding frame in *inputBlockBuffer*. This parameter must be used with [XDspProcessType::ForwardFourierTransform](../enums/xdspprocesstype.md) only. This buffer must be part of the memory registered by [XDspConnect](../functions/xdspconnect.md). It must also be 16-byte aligned.  
  
## Requirements  
  
**Header:** XDspAudio.h

**Supported platforms:** Xbox Series X&#124;S  
  

## Conceptual documentation

- [Overview of a single stream Convolution with Envelope using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-convolution-with-envelope.md)
- [Overview of a single stream Convolution using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-convolution-with-envelope.md)

## See also  
[XDSP](../reference\audio\xdspaudio/xdspaudio_members.md)  
[XDspProcessType](../enums/xdspprocesstype.md)  
[XDspActivationParameters](./xdspactivationparameters.md)  
[XDspSubmitCommand](../functions/xdspsubmitcommand.md)  
[XDspConnect](../functions/xdspconnect.md)  
[Overview of a single stream Convolution using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-convolution-with-envelope.md)  
[Overview of a single stream FFT/IFFT using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-fft-ifft.md)  


