---
author: M-Stahl
title: "XApuProcessType"
description: "Defines the processing types that will be performed by XAPU client(s)."
kindex: XApuProcessType
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XApuProcessType  
  
Defines the processing types that will be performed by XAPU client(s).  
  
## Syntax  
  
```cpp
enum class XApuProcessType  : uint32_t  
{  
    None = 0,  
    DecodeOpus = 1,  
    DecodeConvertOpus = 2,  
    ConvertPCM = 3,  
}  
```  
  
## Constants  
  
| Constant | Description |  
| --- | --- |  
| None | Invalid process type. |  
| DecodeOpus |  Decode Opus stream(s). Input stream(s) can be CELT, SILK or Hybrid. Only Mono and Stereo streams of 2.5 (CELT only), 5 (CELT only), 10 or 20 milliseconds packet durations at 48000 sample rate are supported. |  
| DecodeConvertOpus | Decode and Sample rate Convert of Opus stream(s). The input stream can be CELT, SILK or Hybrid. Only Mono and Stereo streams of 2.5 (CELT only), 5 (CELT only), 10 or 20 milliseconds packet durations at 48000. |  
| ConvertPCM | Sample rate Convert of uncompressed PCM float (32-bit), mono and stereo stream(s) at 48000 hz sample rate. |  
  
## Remarks  
  
For more information about parameters passed to allocated resources, see [XApuConnectInputParameters](../structs/xapuconnectinputparameters.md). For more information about connecting and allocating resources for an Audio Processing Unit (XAPU), see [XApuConnect](../functions/xapuconnect.md). For more information about decode and convert processing parameters, see [XApuDecodeConvertCommand](../structs/xapudecodeconvertcommand.md).  
  
## Requirements  
  
**Header:** xapu.h
  
**Supported platforms:** Xbox Series X&#124;S  
  
## See also  
[XApuGetUtilization](../functions/xapugetutilization.md)  
[XApuStateOptions](./xapustateoptions.md)  
[XAPU](../reference\audio\xapu/xapu_members.md)  



