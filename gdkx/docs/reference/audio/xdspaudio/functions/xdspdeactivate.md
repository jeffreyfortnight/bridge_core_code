---
author: M-Stahl
title: "XDspDeactivate"
description: "Deactivate a stream and return its processing resources that were acquired in XDspActivate to the pool."
kindex: XDspDeactivate
ms.author: zibrahim
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XDspDeactivate  

Deactivate a stream and return its processing resources that were acquired in [XDspActivate](./xdspactivate.md) to the pool.    

## Syntax  
  
```cpp
HRESULT XDspDeactivate(  
         XDspStreamHandle handle  
)  
```  
  
### Parameters  
  
*handle* &nbsp;&nbsp;\_In\_  
Type: [XDspStreamHandle](../handles/xdspstreamhandle.md)  
  
Handle created by calling [XDspActivate](./xdspactivate.md).    
  
  
### Return value
Type: HRESULT
  
Returns S_OK if successful. If the method fails, it returns one of the following codes (partial list):  
  
| Return code | Description |  
| --- | --- |  
| XDSP_E_PENDING_RESULTS | The XDspStream was deactivated before all results from submitted commands were received. Please wait a sufficient amount of time for the hardware to finish processing the submitted commands of the stream before deactivating the stream. |    
  
## Remarks  
  
This call will fail if not all submitted commands are processed.
  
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
[XDspActivate](./xdspactivate.md)  
[XDSP Errors](../enums/xdsperrors.md)  
[Overview of a single stream Convolution using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-convolution-with-envelope.md)  
[Overview of a single stream FFT/IFFT using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-fft-ifft.md)  
[Overview of a single stream Convolution with Envelope using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-convolution-with-envelope.md)  


