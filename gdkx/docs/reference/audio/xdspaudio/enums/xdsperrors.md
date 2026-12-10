---
author: M-Stahl
title: "XDSP Errors"
description: "This topic lists the errors that can be returned by any of the XDSP APIs."
kindex:
- XDSP Errors
- Error Codes, XDSP
- '0x8AC810A0'
- '0x8AC810A1'
- '0x8AC810A2'
- '0x8AC810A3'
- '0x8AC810A4'
- '0x8AC810A5'
- '0x8AC810A6'
- '0x8AC810A7'
- '0x80070057'
- '0x80004003'
- '0x8007000E'
- '0x8000FFFF'
- XDSP_E_QUEUE_FULL
- XDSP_E_PENDING_RESULTS
- XDSP_E_NO_DEVICE_RESOURCES
- XDSP_E_DEVICE_FATAL_ERROR
- XDSP_E_NOT_ALL_HANDLES_DEACTIVATED
- XDSP_E_MAX_CLIENTS_EXCEEDED
- XDSP_E_MAX_AGGREGATE_IMPULSE_RESPONSE_EXCEEDED
- XDSP_E_INVALID_IMPULSE_RESPONSE_LENGTH
- E_INVALIDARG
- E_POINTER
- E_OUTOFMEMORY
- E_UNEXPECTED
ms.author: algren
ms.topic: article
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XDSP Errors
   
This topic lists the errors that can be returned by any of the [XDSP APIs](../reference\audio\xdspaudio/xdspaudio_members.md).

| HRESULT| Message ID| Error Text| 
| --- | --- | --- | 
| 0x8AC810A0 | XDSP_E_QUEUE_FULL | The command queue is full. Please wait a sufficient amount of time for the hardware to finish processing the current submitted commands before submitting more.| 
| 0x8AC810A1 | XDSP_E_PENDING_RESULTS | The XDspStream was deactivated before all results from submitted commands were received. Please wait a sufficient amount of time for the hardware to finish processing the submitted commands of the stream before deactivating the stream.| 
| 0x8AC810A2 | XDSP_E_NO_DEVICE_RESOURCES | No XDSP device resources are available to service your request.| 
| 0x8AC810A3 | XDSP_E_DEVICE_FATAL_ERROR | A fatal error has occurred (eg. crash/hang) for the currently processed command. Please check the [XDspStatus](../structs/xdspstatus.md) structure to understand which command sequence has failed. The hardware has an auto-recovery mechanism that will allow subsequent commands to continue being processed.| 
| 0x8AC810A4 | XDSP_E_NOT_ALL_HANDLES_DEACTIVATED | [XDspDisconnect](../functions/xdspdisconnect.md) was called on an XDspClient before all XDspStream objects associated with the client have been deactivated.|  
| 0x8AC810A5 | XDSP_E_MAX_CLIENTS_EXCEEDED | The maximum number of XDspClients have already been created.| 
| 0x8AC810A6 | XDSP_E_MAX_AGGREGATE_IMPULSE_RESPONSE_EXCEEDED | The current [XDspConnect](../functions/xdspconnect.md) call will cause XDSP to exceed the maximum supported aggregate impulse response length, and is therefore invalid.| 
| 0x8AC810A7 | XDSP_E_INVALID_IMPULSE_RESPONSE_LENGTH | [XDspActivate](../functions/xdspactivate.md) was called with an impulse response length that is either too large or too small.|   
| 0x80070057 | E_INVALIDARG | An invalid argument was supplied.| 
| 0x80004003 | E_POINTER | An invalid pointer was supplied.| 
| 0x8007000E | E_OUTOFMEMORY | There is no memory remaining to service your request.| 
| 0x8000FFFF | E_UNEXPECTED | An unexpected error has occurred.| 

