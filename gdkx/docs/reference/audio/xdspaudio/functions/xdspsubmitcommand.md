---
author: M-Stahl
title: "XDspSubmitCommand"
description: "Submit one command to the hardware queue for a given stream."
kindex: XDspSubmitCommand
ms.author: zibrahim
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XDspSubmitCommand  

Submit one command to the hardware queue for a given XDSP stream.    

## Syntax  
  
```cpp
HRESULT XDspSubmitCommand(  
         XDspStreamHandle handle,  
         XDspCommand* command,  
         uint32_t* commandSequence  
)  
```  
  
### Parameters  
  
*handle* &nbsp;&nbsp;\_In\_  
Type: [XDspStreamHandle](../handles/xdspstreamhandle.md)  
  
A valid XDSP stream handle.  
  
*command* &nbsp;&nbsp;\_In\_  
Type: [XDspCommand*](../structs/xdspcommand.md)  
  
Pointer to a [XDspCommand](../structs/xdspcommand.md) structure.
  
*commandSequence* &nbsp;&nbsp;\_Out\_  
Type: uint32_t*  
  
Pointer to `uint32_t` to return a command sequence value. See the **Remarks** section for additional details.  
  
### Return value
Type: HRESULT
  
If the method succeeds, it returns S_OK. If the method fails, it returns the following code (partial list):  
  
| Return code | Description |  
| --- | --- |  
| E_INVALIDARG | One or more of the arguments are invalid. |  
| XDSP_E_QUEUE_FULL | This call will return XDSP_E_QUEUE_FULL if the stream and hardware server reached max processing capacity. Wait for the hardware to process the commands before submitting more commands.|  
| XDSP_E_DEVICE_FATAL_ERROR | If the hardware server is in a bad state, **XDspSubmitCommand** will return XDSP_E_DEVICE_FATAL_ERROR error code. |  
  
## Remarks  
  
This call will be fast as it will not allocate resources or process data and just sends the command to the hardware server.  
  
This call will also take a pointer to `uint32_t` to return a command sequence value, *commandSequence*, to track when the command result is ready later. This number represents the total number of commands that have been submitted successfully since the session started and after [XDspActivate](./xdspactivate.md) was called. This number will be one for the first command and is incremented by one for each successful [XDspSubmitCommand](./xdspsubmitcommandwithenvelope.md) call after that.  
  
If the hardware server is in a bad state, **XDspSubmitCommand** will return XDSP_E_DEVICE_FATAL_ERROR error code. At this point, no more commands can be submitted for the XDSP stream that is in a failed state. [XDspStatus](../structs/xdspstatus.md) for the stream will also indicate the same error. The affected XDSP stream should wait for all submitted commands to be processed by the hardware by checking the [XDspStatus](../structs/xdspstatus.md) and it should be deactivated using [XDspDeactivate](./xdspdeactivate.md) once all the commands are processed. Other XDSP streams will not be affected and hardware will continue to process their commands.

## Requirements  
  
**Header:** XDspAudio.h
  
**Library:** Chad.lib

**Supported platforms:** Xbox Series X&#124;S  
  

## Conceptual documentation

- [Overview of XDSP Enveloping](../features\console\audio\overviews/xdsp-overview-enveloping.md)
- [Overview of a single stream Convolution with Envelope using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-convolution-with-envelope.md)
- [Overview of a single stream Convolution using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-convolution-with-envelope.md)
- [XDSP overview](../features\console\audio\overviews/xdsp-overview-single-stream-fft-ifft.md)

## See also  
[XDSP](../reference\audio\xdspaudio/xdspaudio_members.md)  
[XDspSubmitCommandWithEnvelope](./xdspsubmitcommandwithenvelope.md)   
[XDSP Errors](../enums/xdsperrors.md)  
[Overview of a single stream Convolution using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-convolution-with-envelope.md)  
[Overview of a single stream FFT/IFFT using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-fft-ifft.md)  
[Overview of a single stream Convolution with Envelope using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-convolution-with-envelope.md) 


