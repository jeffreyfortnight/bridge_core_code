---
author: M-Stahl
title: "XDspConnectWithMaximumStreamLimit"
description: "Establishes a connection with the hardware server, creates an XDSP client instance, and allocates the necessary resources for processing."
kindex: XDspConnectWithMaximumStreamLimit
ms.author: prasadk
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XDspConnectWithMaximumStreamLimit  

Establishes a connection with the hardware server, creates an XDSP client instance, and allocates the necessary resources for processing. This is similar to XDspConnect API except that it takes two additional parameters maximumStreamCount and maximumChannelCount to help reduce the overall memory used by the API. There is a global limit of 8 active XDSP clients simultaneously.

## Syntax  
  
```cpp
HRESULT XDspConnectWithMaximumStreamLimit(  
         float* baseBuffer,  
         uint32_t baseBufferLength,  
         uint32_t aggregateImpulseResponseInSeconds,
         uint32_t maximumStreamCount,
         uint32_t maximumChannelCount,  
         XDspClientHandle* handle  
)  
```  
  
### Parameters  
  
*baseBuffer* &nbsp;&nbsp;\_In\_  
Type: float*  
  
Contiguous buffer that is allocated by an XDSP caller to be used to pass input data and retrieve the output data. For additional details, see the **Remarks** section below.
  
*baseBufferLength* &nbsp;&nbsp;\_In\_  
Type: uint32_t  
  
Length of the *baseBuffer*, in bytes. This length must be at least 64 KB and no more than 500 MB.   
  
*aggregateImpulseResponseInSeconds* &nbsp;&nbsp;\_In\_  
Type: uint32_t  
  
Represents the overall duration of all the individual impulse responses duration that will be activated simultaneously on this client. *aggregateImpulseResponseInSeconds*, must be set to a value larger than zero for [XDspProcessType::Convolution](../enums/xdspprocesstype.md), otherwise it must be zero. There is a global limit of 128 seconds of aggregate impulse response across all XDSP clients.  

*maximumStreamCount* &nbsp;&nbsp;\_In\_  
Type: uint32_t 

Maximum number of streams that can be active at any given point in time for this XDspClientHandle. This count may not exceed 256. XDspActivate returns XDSP_E_NO_DEVICE_RESOURCES if this count is exceeded.

*maximumChannelCount* &nbsp;&nbsp;\_In\_  
Type: uint32_t 

This can be either 1 (for mono streams) or 2 (for stereo streams). This API returns E_INVALIDARG if anything else is used.

*handle* &nbsp;&nbsp;\_Outptr\_  
Type: [XDspClientHandle*](../handles/xdspclienthandle.md)  
  
Handle to an XDSP client that should be used to activate streams via [XDspActivate](./xdspactivate.md) and disconnect the client from the hardware sever via [XDspDisconnect](./xdspdisconnect.md).
  
### Return value
Type: HRESULT
  
If the method succeeds, it returns S_OK. If the method fails, it returns one of the following codes (partial list):  
  
| Return code | Description |  
| --- | --- |  
| E_INVALIDARG | One or more of the arguments are invalid. |  
| E_OUTOFMEMORY | Memory allocation failed. |  
| XDSP_E_MAX_CLIENTS_EXCEEDED | The maximum number of XDspClients have already been created.|  
| XDSP_E_MAX_AGGREGATE_IMPULSE_RESPONSE_EXCEEDED | The current [XDspConnect](./xdspconnectwithmaximumstreamlimit.md) call will cause XDSP to exceed the maximum supported aggregate impulse response length, and is therefore invalid.| 
  
## Remarks  
  
If the call succeeds, the _baseBuffer_ can be used by the caller to pass input data and retrieve the output data of the stream via [XDspCommand](../structs/xdspcommand.md) parameters. If enveloping is used, this buffer should also account for the buffers for storing envelope parameters. Please see [Overview of Enveloping using XDSP API](../features\console\audio\overviews/xdsp-overview-enveloping.md) for more information on enveloping.

This function must be called before activating XDSP streams to register one large memory chunk enough to hold multiple complete audio streams for use as input, multiple output buffers for all the XDSP streams that will be activated via [XDspActivate](./xdspactivate.md), and multiple block multiplier buffers that may be used as part of the [XDspCommand](../structs/xdspcommand.md) for the [XDspProcessType::ForwardFourierTransform](../enums/xdspprocesstype.md) processing type. Please be aware of the minimum and maximum size requirements for this buffer, as noted above. If this call succeeds, all XDSP streams can access any part of this memory chunk.

This memory should be allocated via XMemAlloc() with these attributes: **XALLOC_MEMTYPE_PHYSICAL_CACHEABLE**, **XALLOC_PAGESIZE_64KB**, **XALLOC_ALIGNMENT_64K**

These attributes should be set using **MAKE_XALLOC_ATTRIBUTES()**.

An example of this is as follows:

```cpp
static const ULONGLONG XMemAllocAttributes = MAKE_XALLOC_ATTRIBUTES(allocatorId,
   0,
   XALLOC_MEMTYPE_PHYSICAL_CACHEABLE,
   XALLOC_PAGESIZE_64KB,
   XALLOC_ALIGNMENT_64K,
   FALSE);
```
_allocatorId_ in the above example should be replaced with the correct allocator id used by the title.

It is up to the caller to partition and recycle _baseBuffer_ to hold different input streams and output buffers for multiple streams. The _impulseResponse_ need not be from this _baseBuffer_ and it can be from any memory allocated by the caller.

The memory pointed to by _baseBuffer_ should not be freed until [XDspConnect](./xdspconnectwithmaximumstreamlimit.md) is called.

All memory pointers that are passed to [XDSP API](../reference\audio\xdspaudio/xdspaudio_members.md) must be 16-byte aligned.

If the call succeeds, a valid [XDspClientHandle](../handles/xdspclienthandle.md) will be returned to be used with [XDspActivate](./xdspactivate.md) and [XDspDisconnect](./xdspdisconnect.md) calls. 
  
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
[XDspConnect](./xdspconnectwithmaximumstreamlimit.md)  
[XDspDisconnect](./xdspdisconnect.md)  
[XDSP Errors](../enums/xdsperrors.md)  
[Overview of a single stream Convolution using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-convolution-with-envelope.md)  
[Overview of a single stream FFT/IFFT using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-fft-ifft.md)  
[Overview of a single stream Convolution with Envelope using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-convolution-with-envelope.md) 


