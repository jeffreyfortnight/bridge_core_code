---
author: M-Stahl
title: "Overview of a single stream Convolution using the XDSP API"
description: "Provides an overview of a single stream Convolution using the XDSP API"
kindex:
- XDSP sample
- XDSP single stream convolution
ms.author: algren
ms.topic: article
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# Overview of a single stream Convolution using the XDSP API
  
In this topic, we will walk through the expected code flow about how to use hardware Convolution reverb on Xbox Series X devices by using one of the samples included with the Microsoft Game Development Kit (GDK).  

## Hardware connection and startup

A connection has to be established with the hardware acceleration unit via [XDspConnect](../reference\audio\xdspaudio\functions/xdspconnect.md) or [XDspConnectWithMaximumStreamLimit](../reference\audio\xdspaudio\functions/xdspconnectwithmaximumstreamlimit.md). The caller sets the requirements for the connection by using the following parameters:  

1. _baseBuffer_ - A pointer to the user allocated memory enough to hold input, output, envelope buffer and/or block multiplier buffers that will be passed to the hardware. This memory should be allocated via XMemAlloc with these attributes: *XALLOC_MEMTYPE_PHYSICAL_CACHEABLE*, *XALLOC_PAGESIZE_64KB*, *XALLOC_ALIGNMENT_64K*. These attributes should be set using `MAKE_XALLOC_ATTRIBUTES()`, as shown in the example below. This memory should not be freed until [XDspDisconnect](../reference\audio\xdspaudio\functions/xdspdisconnect.md) call succeeds. This buffer should be at least 64KB in size.  

1. _baseBufferLength_ - The length of the _baseBuffer_ in bytes. This buffer should be at least 64KB and no more than 500 MB.  

1. _aggregateImpulseResponseInSeconds_ - It represents the overall duration of all the individual impulse responses that will be activated simultaneously using [XDspActivate](../reference\audio\xdspaudio\functions/xdspactivate.md) with [XDspProcessType::Convolution](../reference\audio\xdspaudio\enums/xdspprocesstype.md). If this value is 0, no streams with [XDspProcessType::Convolution](../reference\audio\xdspaudio\enums/xdspprocesstype.md) can be activated.  

1. handle - a pointer to the [XDspClientHandle](../reference\audio\xdspaudio\handles/xdspclienthandle.md) to hold the handle returned by this call.  

If the call succeeds, the _baseBuffer_ can be used by the caller to pass input data and retrieve the output data of the streams via [XDspCommand](../reference\audio\xdspaudio\structs/xdspcommand.md) parameters. Any buffer that is passed in the [XDspCommand](../reference\audio\xdspaudio\structs/xdspcommand.md) should be 16 byte aligned. The following example of a simple buffer manager can be used for managing the input and output buffers.  

```cpp
class ConvolveOneBufferManager
{
private:
    float const* _outputBuffer = nullptr;
    uint32_t _maxBufferFrameCount = 0;
    uint32_t _bufferStride = 0;
    uint32_t _maxBufferCount = 0;
    uint32_t _acquiredBufferCount = 0;
    uint32_t _channelCount = 1;

public:
    void Reset(float const* outputBuffer, uint32_t maxBufferCount, uint32_t maxBufferFrameCount, uint32_t channelCount) {
        _outputBuffer = outputBuffer;
        _maxBufferCount = maxBufferCount;
        _maxBufferFrameCount = maxBufferFrameCount;
        _channelCount = channelCount;
    }

    uint32_t GetMaxBufferFrameCount() const {
        return _maxBufferFrameCount;
    }

    bool IsFull() const {
        return _acquiredBufferCount >= _maxBufferCount;
    }

    void Acquire() {
        if (_acquiredBufferCount < _maxBufferCount) {
            _acquiredBufferCount++;
        }
    }

    void Release() {
        if (_acquiredBufferCount > 0) {
            _acquiredBufferCount--;
        }
    }

    float* GetOutputBuffer(uint32_t index) {
        return const_cast<float*>(_outputBuffer) + (((index % _maxBufferCount) * _maxBufferFrameCount * _channelCount));
    }

};
```

Following is the code example for the first step to allocate memory and establish a connection.

```cpp
static const ULONGLONG XMemAllocAttributes = MAKE_XALLOC_ATTRIBUTES(allocatorId,
                      0,
                      XALLOC_MEMTYPE_PHYSICAL_CACHEABLE,
                      XALLOC_PAGESIZE_64KB,
                      XALLOC_ALIGNMENT_64K,
                      FALSE);

float* baseBuffer = (float *)XMemAlloc(baseBufferLength, XMemAllocAttributes);
```
Where XMemAllocAttributes represents the attributes mentioned above. The following code sets the _aggregateImpulseResponse_ to 32 seconds.

```cpp
hr = XDspConnect(baseBuffer, baseBufferLength, 32 /*aggregateImpulseResponseInSeconds*/, &clientHandle);
```

## Activation and deactivation of streams

After the connection is established with the device, the caller should send a stream activation command to engage a convolution, FFT or IFFT. The caller must specify the [XDspProcessType](../reference\audio\xdspaudio\enums/xdspprocesstype.md), block frame count, channel count, impulse response length in floats and a pointer to the impulse response data in frequency domain in the [XDspActivationParameters](../reference\audio\xdspaudio\structs/xdspactivationparameters.md). Only mono or stereo streams are allowed. For [XDspProcessType::ForwardFourierTransform](../reference\audio\xdspaudio\enums/xdspprocesstype.md) and [XDspProcessType::inverseFourierTransform](../reference\audio\xdspaudio\enums/xdspprocesstype.md), [XDspActivationParameters::impulseResponse](../reference\audio\xdspaudio\structs/xdspactivationparameters.md) should be nullptr and [XDspActivationParameters::impulseResponseLengthInFloats](../reference\audio\xdspaudio\structs/xdspactivationparameters.md) = 0. [XDspActivationOptions](../reference\audio\xdspaudio\enums/xdspactivationoptions.md) should be set appropriately.

Following is the code to activate one stream for convolution.

```cpp
XDspActivationParameters params;
XDspStatus* status;
XDspStreamHandle* streamHandle;
params.type = XDspProcessType::Convolution;
params.blockFrameCount = maxBufferFrameCount;
params.channelCount = channelCount; // mono or stereo
params.impulseResponseLengthInFloats = filterFrameCount;
params.impulseResponse = filterBuffer;

if (channelCount == 2 && deinterleaved)
{
    params.options |= XDspActivationOptions::Deinterleaved;
}
if (stereoImpulseResponse)
{
    params.options |= XDspActivationOptions::StereoImpulseResponse;
}
hr = XDspActivate(clientHandle, &params, &status, &streamHandle); 
```
[XDspActivate](../reference\audio\xdspaudio\functions/xdspactivate.md) returns a [XDspStatus](../reference\audio\xdspaudio\structs/xdspstatus.md) buffer as one of its parameters. This [XDspStatus](../reference\audio\xdspaudio\structs/xdspstatus.md) buffer should be used to find the status of the commands processed by the hardware for this stream. After the activation result is received, the caller can start submitting data for Convolution/FFT/IFFT. This should be done by using the [XDspSubmitCommand](../reference\audio\xdspaudio\functions/xdspsubmitcommand.md) API. For each [XDspSubmitCommand](../reference\audio\xdspaudio\functions/xdspsubmitcommand.md), the caller must do the following:
1. Fill the input buffer with exactly _blockFrameCount_ of data. 
1. Fill in the [XDspCommand](../reference\audio\xdspaudio\structs/xdspcommand.md) with appropriate values and input and output buffers that are 16 byte aligned. 
1. Call [XDspSubmitCommand](../reference\audio\xdspaudio\functions/xdspsubmitcommand.md) to submit the command to the hardware. This function returns a command sequence number that can be used to track the number of commands sent to the hardware.

```cpp
XDspCommand command;

command.beginScale = 1.0f;
command.endScale = 1.0f;
command.inputBlockBuffer = inputDataBuffer;
command.outputBlockBuffer =  bufferManager.GetOutputBuffer(_totalCommandsSubmitted + 1);
command.blockBufferMultiplier = nullptr;

uint32_t sequence = 0;
hr = XDspSubmitCommand(streamHandle, &command, &sequence);

if (SUCCEEDED(hr))
{
    totalCommandsSubmitted++;
}
```
Next, [XDspStatus](../reference\audio\xdspaudio\structs/xdspstatus.md) can be checked to find the status of the commands submitted to the hardware as follows:

```cpp
while (status->lastProcessedCommandSequence > totalResponsesReceived)
{
    totalResponsesReceived++;
 
    // Hardware status is only updated when there is a hardware fault and the
    // error is going to persist for the duration of the stream. But, all the
    // commands that have already been submitted will still be processed by
    // the hardware and we have to wait for these commands to be processed 
    // before calling XDspDeactivate.
    hr = status->result; 
     
    float* outBuffer = bufferManager.GetOutputBuffer(totalResponsesReceived);
    // The output will be in the outBuffer
    // Do something with the outBuffer
    bufferManager.Release();
}
```

The packets in the stream are processed or the hardware returns an error in [XDspStatus](../reference\audio\xdspaudio\structs/xdspstatus.md) result, [XDspDeactivate](../reference\audio\xdspaudio\functions/xdspdeactivate.md) should be called.

```cpp
while (totalResponsesReceived < totalCommandsSubmitted)
{
    // run the above code in the while loop to obtain all the responses
}
hr = XDspDeactivate(streamHandle);
```

[XDspDeactivate](../reference\audio\xdspaudio\functions/xdspdeactivate.md) returns *XDSP_E_PENDING_RESULTS* if the hardware is not done processing all commands submitted for this stream.

## Termination

After [XDspDeactivate](../reference\audio\xdspaudio\functions/xdspdeactivate.md) succeeds, the caller must call [XDspDisconnect](../reference\audio\xdspaudio\functions/xdspdisconnect.md) to disconnect from the audio hardware acceleration unit to free all the allocated resources. If all streams are not deactivated, [XDspDisconnect](../reference\audio\xdspaudio\functions/xdspdisconnect.md) will return *XDSP_E_NOT_ALL_HANDLES_DEACTIVATED* error.

```cpp
hr = XDspDisconnect(clientHandle);
XMemFree(baseBuffer, XMemAllocAttributes);
```

## Reference API documentation

- [XDspAudio (API contents)](../reference\audio\xdspaudio/xdspaudio_members.md)
  - Functions
    - [XDspConnect](../reference\audio\xdspaudio\functions/xdspconnect.md)
    - [XDspConnectWithMaximumStreamLimit](../reference\audio\xdspaudio\functions/xdspconnectwithmaximumstreamlimit.md)
    - [XDspDisconnect](../reference\audio\xdspaudio\functions/xdspdisconnect.md)
    - [XDspActivate](../reference\audio\xdspaudio\functions/xdspactivate.md)
    - [XDspSubmitCommand](../reference\audio\xdspaudio\functions/xdspsubmitcommand.md)
    - [XDspDeactivate](../reference\audio\xdspaudio\functions/xdspdeactivate.md)
  - Structures
    - [XDspCommand](../reference\audio\xdspaudio\structs/xdspcommand.md)
    - [XDspActivationParameters](../reference\audio\xdspaudio\structs/xdspactivationparameters.md)
    - [XDspStatus](../reference\audio\xdspaudio\structs/xdspstatus.md)
## See also  
[XDSP Overview](xdsp-overview.md)  

