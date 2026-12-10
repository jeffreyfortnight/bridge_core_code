---
author: M-Stahl
title: "XDspDisconnect"
description: "Disconnect from the hardware server and release all resources allocated during XDspConnect."
kindex: XDspDisconnect
ms.author: zibrahim
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XDspDisconnect  

Disconnect from the hardware server and release all resources allocated during [XDspConnect](./xdspconnectwithmaximumstreamlimit.md).    

## Syntax  
  
```cpp
HRESULT XDspDisconnect(  
         XDspClientHandle handle  
)  
```  
  
### Parameters  
  
*handle* &nbsp;&nbsp;\_In\_  
Type: [XDspClientHandle](../handles/xdspclienthandle.md)  
  
Handle created by calling [XDspConnect](./xdspconnectwithmaximumstreamlimit.md).    
  
  
### Return value
Type: HRESULT
  
Returns S_OK if successful. If the method fails, it returns one of the following codes (partial list):  
  
| Return code | Description |  
| --- | --- |  
| XDSP_E_NOT_ALL_HANDLES_DEACTIVATED | Not all streams have been deactivated before calling this function. |    

## Remarks  
  
All XDSP streams must be deactivated successfully before calling this function. _baseBuffer_ memory that was passed to [XDspConnect](./xdspconnectwithmaximumstreamlimit.md) may be freed after calling [XDspDisconnect](./xdspdisconnect.md).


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
[XDspConnect](./xdspconnectwithmaximumstreamlimit.md)  
[XDSP Errors](../enums/xdsperrors.md)  
[Overview of a single stream Convolution using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-convolution-with-envelope.md)  
[Overview of a single stream FFT/IFFT using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-fft-ifft.md)  
[Overview of a single stream Convolution with Envelope using the XDSP API](../features\console\audio\overviews/xdsp-overview-single-stream-convolution-with-envelope.md) 


