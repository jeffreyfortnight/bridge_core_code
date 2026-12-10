---
author: M-Stahl
title: "XApuDecodeConvertActivateCommand"
description: "Defines decode or decode-convert activation parameters"
kindex: XApuDecodeConvertActivateCommand
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XApuDecodeConvertActivateCommand  

Defines decode or decode-convert activation parameters 

## Syntax  
  
```cpp
typedef struct XApuDecodeConvertActivateCommand {  
    XApuCommandId id;  
    uint32_t channelCount;  
    uint32_t initializeDataLength;  
    void* initializeData;  
    float startPitch;  
    uint32_t processingBufferLength;  
    void* processingBuffer;  
} XApuDecodeConvertActivateCommand  
```
  
### Members  
  
*id*  
Type: [XApuCommandId](./xapucommandid.md)  
  
Specifies the base command parameters to be sent to the hardware for processing. The same XApuCommandId will be set to [XApuResult::id](./xapuresult.md).
  
*channelCount*  
Type: uint32_t  
  
Specifies the stream channel count. Only 1 and 2 are supported for mono and stereo respectively.
  
*initializeDataLength*  
Type: uint32_t  
  
Not used and should be set to zero.
  
*initializeData*  
Type: void*  
  
Not used and should be set to NULL.
  
*startPitch*  
Type: float  
  
Start pitch if converter is active. In the decode only case, this value is ignored.  
  
*processingBufferLength*  
Type: uint32_t  
  
Length of [XApuDecodeConvertActivateCommand::processingBuffer](./xapudecodeconvertactivatecommand.md) in bytes. Must be a multiple of 16 in length.
  
*processingBuffer*  
Type: void*  
  
Intermediate buffer to store uncompressed PCM float (32-bit) data for [XApuProcessType::DecodeConvertOpus](../enums/xapuprocesstype.md) and [XApuProcessType::ConvertPCM](../enums/xapuprocesstype.md) types
The processing buffer is carved out of [XApuConnectOutputParameters::baseData](./xapuconnectoutputparameters.md) and passed to XAPU through the [XApuCommandType::Activate](../enums/xapucommandtype.md) command using [XApuDecodeConvertActivateCommand::processingBuffer](./xapudecodeconvertactivatecommand.md) and [XApuDecodeConvertActivateCommand::processingBufferLength](./xapudecodeconvertactivatecommand.md) arguments

The processing buffer is necessary to store the intermediate PCM float (32-bit) data from the decoder that is not converted yet for the [XApuProcessType::DecodeConvertOpus](../enums/xapuprocesstype.md) case. For the [XApuProcessType::ConvertPCM](../enums/xapuprocesstype.md) case, it will store the PCM float data from the caller that is not converted yet. This buffer must be 16-byte aligned.
Also it stores converted data that is not ready to be out yet for both [XApuProcessType::DecodeConvertOpus](../enums/xapuprocesstype.md) and [XApuProcessType::ConvertPCM](../enums/xapuprocesstype.md) types.

XAPU internally divides the processing buffer into two segments; an input segment for unconverted input PCM data,
and an output segement for the converted output PCM data.

The length of the input segment should always be twice the length of the Opus packet duration i.e. (2 x 960 x ChannelCount x sizeof(float))

The output segment is used to store the converted data when it is less than 512 [XApuConnectInputParameters::maxFrameCountPerOutput](../functions/xapuconnect.md)

The output segment will not be used when [XApuCommandOptions::Flush](../enums/xapucommandoptions.md) is set since XAPU will output the data even if it is less than [XApuConnectInputParameters::maxFrameCountPerOutput](../functions/xapuconnect.md) frames.

The length of the output segment is [XApuConnectInputParameters::maxFrameCountPerOutput](../functions/xapuconnect.md) x ChannelCount x sizeof(float)

[XApuDecodeConvertActivateCommand::processingBufferLength](./xapudecodeconvertactivatecommand.md) is a constant number per stream and works for all pitch values from 1/8 to 8/1 and should be set as follows:

ProcessingBufferLength = (2 x 960 x ChannelCount x sizeof(float)) + ([XApuConnectInputParameters::maxFrameCountPerOutput](../functions/xapuconnect.md) x ChannelCount x sizeof(float))  
ChannelCount = 1 or 2  

[XApuConnectInputParameters::maxFrameCountPerOutput](../functions/xapuconnect.md) = 256, 480, 512, 960 or 1024.  
  
## Remarks

Used by `XApuDecodeConvertActivateCommand` to decode and convert activation parameters. For information about the `XApuCommandId` members, see [XApuCommandId](./xapucommandid.md). For information about the `XApuProcessType` constants, see [XApuProcessType](../enums/xapuprocesstype.md).  

## Requirements  
  
**Header:** xapu.h
  
**Supported platforms:** Xbox Series X&#124;S  
  
## See also  

[XApuEnqueueCommand](../functions/xapuenqueuecommand.md)  
[XAPU](../reference\audio\xapu/xapu_members.md)  



