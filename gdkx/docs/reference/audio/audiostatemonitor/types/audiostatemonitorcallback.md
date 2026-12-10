---
author: M-Stahl
title: "AudioStateMonitorCallback"
description: "The callback function, registered by calling IAudioStateMonitor RegisterCallback, which is called by the system when there is a change in the sound level of the audio streams associated with IAudioStateMonitor."
kindex: AudioStateMonitorCallback callback function Core Audio
ms.topic: reference
edited: 06/25/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# AudioStateMonitorCallback 

The callback function, registered by calling  [IAudioStateMonitor::RegisterCallback](../interfaces/iaudiostatemonitor-registercallback.md), is called by the system when the sound level of the audio streams associated with the  [IAudioStateMonitor](../interfaces/iaudiostatemonitor.md) changes.


## Syntax

```cpp
void CALLBACK AudioStateMonitorCallback(
  IAudioStateMonitor *audioStateMonitor,
  void *context
);
```

### Parameters  

*audioStateMonitor* \_Out\_   
Type: IAudioStateMonitor*  
   
The [IAudioStateMonitor](../interfaces/iaudiostatemonitor.md) interface with which the callback was registered. Call the interface's [GetSoundLevel](../interfaces/iaudiostatemonitor-getsoundlevel.md) method to get the new current sound level of the associated audio streams.

*context*  
Type: void*  
   
An app-defined context object passed into the `RegisterCallback` method.  

### Return value  

This callback function does not return a value.

## Remarks

For convenience, Audiostatemonitorapi.h defines a pointer type for this callback as **PAudioStateMonitorCallback**.

The following code example shows how to register a new callback with  `AudioStateMonitor`. For convenience, *Audiostatemonitorapi.h* defines a pointer type for this callback as `PAudioStateMonitorCallback`.

```cpp
// Registers a new callback with the AudioStateMonitor.

    STDMETHOD(RegisterCallback) (_In_ PAudioStateMonitorCallback callback, _In_opt_ void* context, _Out_ AudioStateMonitorRegistrationHandle* registration) PURE;
```


## Requirements  

**Header:** Audiostatemonitorapi.h

**Supported platforms:** Windows, Xbox One family consoles and Xbox Series consoles  
   
## See also

[AUDIO_STREAM_CATEGORY](/windows/win32/api/audiosessiontypes/ne-audiosessiontypes-audio_stream_category)

[About WASAPI](/windows/desktop/CoreAudio/wasapi)  

[WASAPI](../features\console\audio\overviews/wasapi-overview.md)









