---
author: M-Stahl
title: "XDspActivate"
description: "Activate XDSP stream by acquiring a free processing resource from the pool."
kindex: XDspActivate
ms.author: zibrahim
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XDspActivate  

Activate XDSP stream by acquiring a free processing resource from the pool. Each XDSP client is limited to 256 stream activations.   

## Syntax  
  
```cpp
HRESULT XDspActivate(  
         XDspClientHandle clientHandle,  
         XDspActivationParameters* params,  
         XDspStatus** status,  
         XDspStreamHandle* streamHandle  
)  
```  
  
### Parameters  
  
*clientHandle* &nbsp;&nbsp;\_In\_  
Type: [XDspClientHandle](../handles/xdspclienthandle.md)  
  
A valid XDSP client handle obtained from the call to XDspConnect.
  
*params* &nbsp;&nbsp;\_In\_  
Type: [XDspActivationParameters*](../structs/xdspactivationparameters.md)  
  
Pointer to an [XDspActivationParameters](../structs/xdspactivationparameters.md) structure.  
  
*status* &nbsp;&nbsp;\_Outptr\_  
Type: [XDspStatus**](../structs/xdspstatus.md)  
  
Pointer to an [XDspStatus](../structs/xdspstatus.md) structure. See the **Remarks** section for additional details.
  
*streamHandle* &nbsp;&nbsp;\_Outptr\_  
Type: [XDspStreamHandle*](../handles/xdspstreamhandle.md)  
  
Valid [XDspStreamHandle](../handles/xdspstreamhandle.md), if the call succeeds.  See the **Remarks** section for additional details.  
  
### Return value
Type: HRESULT
  
If the method succeeds, it returns S_OK. If the method fails, it returns one of the following codes (partial list):  
  
| Return code | Description |  
| --- | --- |  
| E_POINTER | Pointer that is not valid. |  
| E_INVALIDARG | One or more of the arguments are invalid. |
| XDSP_E_NO_DEVICE_RESOURCES | No XDSP device resources are available to service your request. |  
| XDSP_E_INVALID_IMPULSE_RESPONSE_LENGTH | The impulse response length provided is invalid. This error may occur if an [impulseResponseLengthInFloats](../structs/xdspactivationparameters.md) of less than  (`9 * blockSize * 2`) or more than 16 seconds (`16 * 48000 * 2`) is provided. |  
  
## Remarks  
  
This call is quick as it acquires resources from the pool instead of allocating them.  

The caller must specify an [XDspProcessType](../enums/xdspprocesstype.md) for the XDSP stream to perform. An instance of XDSP stream can work with one processing type only during its lifetime. To perform two or more different processing types, two or more XDSP stream instances must be instantiated.  

Inside the [XDspActivationParameters](../structs/xdspactivationparameters.md) structure, the caller must specify the following:
* Activation options.
* Number of frames that will be processed in each command, i.e. the input and output number of frames.
* Number of channels of the stream. Only mono and stereo input streams are supported.
* For [XDspProcessType::Convolution](../enums/xdspprocesstype.md) processing type, the length of the impulse response in floats.
* For [XDspProcessType::Convolution](../enums/xdspprocesstype.md) processing type, the impulse response as frequency domain values.

If the call succeeds, a valid [XDspStreamHandle](../handles/xdspstreamhandle.md) will be returned to be used with other calls ([XDspSubmitCommand](./xdspsubmitcommandwithenvelope.md), [XDspSubmitCommandWithEnvelope](./xdspsubmitcommandwithenvelope.md), [XDspDeactivate](./xdspdeactivate.md)) for this stream. Also, if this call succeeds it will return a pointer to [XDspStatus](../structs/xdspstatus.md) that can be used to check the status of the submitted commands.

This should be used to determine the latest command that has been processed and whether the results from the submitted commands are ready to be consumed.
[XDspStatus](../structs/xdspstatus.md) also has the sequence number of the last command that was submitted to the hardware and the sequence number of the first failed command for the XDSP stream that it represents. In case of convolution processing, the caller may free the impulse response memory after this call returns.


## Requirements  
  
**Header:** XDspAudio.h

**Library:** Chad.lib

**Supported platforms:** Xbox Series X&#124;S  
  

## Conceptual documentation

- [Overview of a single stream Convolution with Envelope using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-convolution-with-envelope.md)
- [Overview of a single stream Convolution using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-convolution-with-envelope.md)
- [XDSP overview](../features\console\audio\overviews/xdsp-overview-single-stream-fft-ifft.md)

## See also  
[XDSP](../reference\audio\xdspaudio/xdspaudio_members.md)  
[XDSP Errors](../enums/xdsperrors.md)  
[Overview of a single stream Convolution using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-convolution-with-envelope.md)  
[Overview of a single stream FFT/IFFT using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-fft-ifft.md)  
[Overview of a single stream Convolution with Envelope using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-convolution-with-envelope.md) 


