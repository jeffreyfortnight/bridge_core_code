---
author: M-Stahl
title: "AudioStateMonitor (API contents)"
description: "Reference material for AudioStateMonitor APIs."
kindex: AudioStateMonitor
ms.topic: article
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# AudioStateMonitor  

Reference material for AudioStateMonitor APIs.  
  
  
## Functions  
  
| Function | Description |  
| --- | --- |  
| [AudioStateMonitorCallback](./types/audiostatemonitorcallback.md) | The callback function, registered by calling IAudioStateMonitor RegisterCallback, which is called by the system when there is a change in the sound level of the audio streams associated with IAudioStateMonitor. |  
| [CreateCaptureAudioStateMonitor](./functions/createcaptureaudiostatemonitor.md) | Creates a new instance of IAudioStateMonitor that monitors the audio level of all audio capture streams. |  
| [CreateCaptureAudioStateMonitorForCategory](./functions/createcaptureaudiostatemonitorforcategory.md) | Creates a new instance of IAudioStateMonitor that monitors the audio level of all audio capture streams in the specified category. |  
| [CreateCaptureAudioStateMonitorForCategoryAndDeviceId](./functions/createcaptureaudiostatemonitorforcategoryanddeviceid.md) | Creates a new instance of IAudioStateMonitor that monitors the audio level of all audio capture streams in the specified category for the audio endpoint with the specified device ID. |  
| [CreateCaptureAudioStateMonitorForCategoryAndDeviceRole](./functions/createcaptureaudiostatemonitorforcategoryanddevicerole.md) | Creates a new instance of IAudioStateMonitor that monitors the audio level of all audio capture streams in the specified category and with the specified role. |  
| [CreateRenderAudioStateMonitor](./functions/createrenderaudiostatemonitor.md) | Creates a new instance of IAudioStateMonitor that monitors the audio level of all audio-rendering streams. |  
| [CreateRenderAudioStateMonitorForCategory](./functions/createrenderaudiostatemonitorforcategory.md) | Creates a new instance of IAudioStateMonitor that monitors the audio level of all audio-rendering streams in the specified category. |  
| [CreateRenderAudioStateMonitorForCategoryAndDeviceId](./functions/createrenderaudiostatemonitorforcategoryanddeviceid.md) | Creates a new instance of IAudioStateMonitor that monitors the audio level of all audio-rendering streams in the specified category for the audio endpoint with the specified device ID. |  
| [CreateRenderAudioStateMonitorForCategoryAndDeviceRole](./functions/createrenderaudiostatemonitorforcategoryanddevicerole.md) | Creates a new instance of IAudioStateMonitor that monitors the audio level of all audio-rendering streams in the specified category and with the specified role. |  
  
## Enumerations  
  
| Enumeration | Description |  
| --- | --- |  
| [AudioStateMonitorSoundLevel](./enums/audiostatemonitorsoundlevel.md) | Specifies the sound level of the capture or render stream. |  
  
## Interfaces  
  
| Interface | Description |  
| --- | --- |  
| [IAudioStateMonitor](./interfaces/iaudiostatemonitor.md) | Provides methods that allow desktop apps and games to determine the time their audio streams' sound levels are modified by the system. |  

## Conceptual documentation

- [Audio overview](../reference\chat\gamechat2\classes\post_decode_audio_sink_stream\methods/post_decode_audio_sink_stream_can_receive_audio_from_source_stream.md)
- [Comparison of XDK and GDK audio API](../../../features/console/audio/overviews/comparison-of-xdk-and-gdk-audio-api.md)

## See also  
[Audio API reference](../reference\audio/gc-reference-audio-toc.md)



