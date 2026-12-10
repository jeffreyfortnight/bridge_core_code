---
author: M-Stahl
title: "CreateCaptureAudioStateMonitorForCategoryAndDeviceId"
description: "Creates a new instance of IAudioStateMonitor that monitors the audio level of all audio capture streams in the specified category for the audio endpoint with the specified device ID."
kindex: CreateCaptureAudioStateMonitorForCategoryAndDeviceId function Core Audio
ms.topic: reference
edited: 06/25/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# CreateCaptureAudioStateMonitorForCategoryAndDeviceId 

\[Some information relates to pre-released product which may be substantially modified before it's commercially released. Microsoft makes no warranties, express or implied, with respect to the information provided here.\]

Creates a new instance of [IAudioStateMonitor](../interfaces/iaudiostatemonitor.md) that monitors the audio level of all audio capture streams in the specified category for the audio endpoint with the specified `device` ID.

## Syntax

```cpp
HRESULT WINAPI CreateCaptureAudioStateMonitorForCategoryAndDeviceId(
  AUDIO_STREAM_CATEGORY category,
  PCWSTR deviceId,
  _Out_ IAudioStateMonitor **audioStateMonitor
);
```

### Parameters

*category*  
Type: AUDIO_STREAM_CATEGORY  

A member of the **AUDIO_STREAM_CATEGORY** enumeration that specifies the category of the audio capture streams to be monitored.  

*deviceId*   
Type: PCWSTR  

A device ID specifying the audio endpoint for which audio capture streams are monitored.  

*audioStateMonitor* \_Out\_  
Type: IAudioStateMonitor**  

This output parameter is populated with the created `IAudioStateMonitor` object. 



### Return value  
Type: HRESULT  

If the method succeeds, it returns `S\_OK`.  

## Remarks

This is one of the functions that create and return an `AudioStateMonitor` instance. 

There are four variants each for capture and render streams that determine whether a process can do one of the following for a given role: 

* Capture or render any audio of any category 
* Capture or render audio of a specific category 
* Capture or render audio of a specific category, to a specific endpoint.     
The endpoint may be specified using the `MMDevice` ID (obtained using `IMMDevice::GetId()`), or by using its `SWD` ID (obtained using `Windows.Devices.Enumeration` or `Windows.Media.Devices.MediaDevice`) 
* Capture or render audio of a specific category to the default endpoint 

## Requirements  

**Header:** Audiostatemonitorapi.h  

**Library:** Windows.Media.MediaControl.lib  

**Supported platforms:** Windows, Xbox One family consoles and Xbox Series consoles  

## See also 


[AUDIO_STREAM_CATEGORY](/windows/win32/api/audiosessiontypes/ne-audiosessiontypes-audio_stream_category)

[About WASAPI](/windows/desktop/CoreAudio/wasapi)

[WASAPI](../features\console\audio\overviews/wasapi-overview.md)

[XAudio2 Overview](../features\console\audio\overviews/xaudio2-overview.md)

[Audio Overview](../reference\chat\gamechat2\classes\post_decode_audio_sink_stream\methods/post_decode_audio_sink_stream_can_receive_audio_from_source_stream.md)






