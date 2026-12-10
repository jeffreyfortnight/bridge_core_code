---
author: M-Stahl
title: "XDSP audio (contents)"
description: "XDSP API"
kindex: XDSP
ms.author: zibrahim
ms.topic: article
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XDSP audio

  
## Functions  
  
| Function | Description |  
| --- | --- |  
| [XDspActivate](./functions/xdspactivate.md) | Activate XDSP stream by acquiring a free processing resource from the pool. |  
| [XDspConnect](./functions/xdspconnect.md) | Establishes a connection with the hardware server, creates an XDSP client instance, and allocates the necessary resources for processing. |  
| [XDspConnectWithMaximumStreamLimit](./functions/xdspconnectwithmaximumstreamlimit.md) | Establishes a connection with the hardware server, creates an XDSP client instance, and allocates the necessary resources for processing. |  
| [XDspDeactivate](./functions/xdspdeactivate.md) | Deactivate a stream and return its processing resources that were acquired in [XDspActivate](./functions/xdspactivate.md) to the pool. |  
| [XDspDisconnect](./functions/xdspdisconnect.md) | Disconnect from the hardware server and release all resources allocated during [XDspConnect](./functions/xdspconnect.md). |  
| [XDspSubmitCommand](./functions/xdspsubmitcommand.md) | Submit one command to the hardware queue for a given stream. |  
| [XDspSubmitCommandWithEnvelope](./functions/xdspsubmitcommandwithenvelope.md) | Submit one command to the hardware queue for a given stream with envelope. |  
  
## Enumerations  
  
| Enumeration | Description |  
| --- | --- |  
| [XDspActivationOptions](./enums/xdspactivationoptions.md) | XDSP activation options. |  
| [XDspProcessType](./enums/xdspprocesstype.md) | XDSP process type. |  
| [XDSP Errors](./enums/xdsperrors.md) | This topic lists the errors that can be returned by any of the XDSP APIs. |  
  
## Structures  
  
| Structure | Description |  
| --- | --- |  
| [XDspActivationParameters](./structs/xdspactivationparameters.md) | XDSP activation parameters. |  
| [XDspCommand](./structs/xdspcommand.md) | XDSP command. |  
| [XDspStatus](./structs/xdspstatus.md) | XDSP status. |  
  
## Handles  
  
| Handle | Description |  
| --- | --- |  
| [XDspClientHandle](./handles/xdspclienthandle.md) | XDSP client handle. |  
| [XDspStreamHandle](./handles/xdspstreamhandle.md) | XDSP stream handle. |  

## Conceptual documentation

- [XDSP overview](../features\console\audio\overviews/xdsp-overview-single-stream-fft-ifft.md)
- [XDSP overview - Enveloping](../features\console\audio\overviews/xdsp-overview-enveloping.md)
- [XDSP overview - IR Reduction](../features\console\audio\overviews/xdsp-overview-ir-reduction.md)
- [XDSP overview - Single stream convolution](../features\console\audio\overviews/xdsp-overview-single-stream-convolution-with-envelope.md)
- [XDSP overview - Single stream convolution with envelope](../features\console\audio\overviews/xdsp-overview-single-stream-convolution-with-envelope.md)

## See also

[Audio API reference](../reference\audio/gc-reference-audio-toc.md)


