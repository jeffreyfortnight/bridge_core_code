---
author: M-Stahl
title: "Comparison of Xbox One Software Development Kit and Microsoft Game Development Kit (GDK) audio API"
description: "Describes differences between the Xbox One Software Development Kit and Microsoft Game Development Kit (GDK) audio API."
kindex: Comparison of Xbox One Software Development Kit and Microsoft Game Development Kit (GDK) Audio API
ms.author: algren
ms.topic: article
edited: 05/13/2024
ms.date: '08/01/2022'
permissioned-type: private
---

# Comparison of Xbox One Software Development Kit and Microsoft Game Development Kit Audio API  
  
This topic describes how the Audio APIs in the Xbox One Software Development Kit were changed for Microsoft Game Development Kit (GDK).  
  
## Guidelines  
  
* To help ensure that users have the best gaming experience possible, determine if the endpoint supports multichannel audio. First, call [IAudioClient::IsFormatSupported](/windows/desktop/api/audioclient/nf-audioclient-iaudioclient-isformatsupported). If the preferred format isn't supported, fall back to rendering to the mix format, [IAudioClient::GetMixFormat](/windows/desktop/api/audioclient/nf-audioclient-iaudioclient-getmixformat).

* Instead of handling only 7.1 endpoints, titles must also be able to handle 2.0, 5.1, and 7.1 endpoints natively and react in real-time if formats change through audio client invalidations. If a title doesn't want to provide three (with respect to the channel counts) different sources of audio, it can ask the OS to perform the upmixing and downmixing for it, with the [AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM](/windows/desktop/coreaudio/audclnt-streamflags-xxx-constants) streamflag on Audioclient initialize. Even if the game asks the OS to perform upmixing and downmixing, it will still receive
and be required to react to audio client invalidations.

* To enumerate (render and capture) audio devices, use the [MMDevice API](/windows/desktop/coreaudio/mmdevice-api). If rendering audio to the main HDMI endpoint only, call [GetDefaultAudioEndpoint](/windows/win32/api/mmdeviceapi/nf-mmdeviceapi-immdeviceenumerator-getdefaultaudioendpoint)

* On Xbox, render audio from one process at a time.

* Xbox Manager remote control is designed to support audio through [Windows Audio Session API ](wasapi-overview.md) (WASAPI). However, it does not support audio streaming from [ISpatialAudioClient](spatial-audio-overview.md) (ISAC) when Dolby/DTS home theater settings are activated.

* Many methods associated with WASAPI may return error code [AUDCLNT_E_DEVICE_INVALIDATED](/windows/win32/api/audioclient/nf-audioclient-iaudioclient-start) if the audio endpoint device that the client application is using becomes invalid. Ensure that your title is responding properly to these errors which may occur if an endpoint device is changed in any way. More information on recovering from an invalid device error with WASAPI is [here](/windows/win32/coreaudio/recovering-from-an-invalid-device-error). An easy way to confirm that your title handles audio device invalidation correctly is by switching to the audio settings page while your title is running and changing the channel count on the HDMI device. During an invalidation scenario, the following error codes can be returned by WASAPI:

  * AUDCLNT_E_DEVICE_INVALIDATED  

  * AUDCLNT_E_RESOURCES_INVALIDATED  

  * AUDCLNT_E_UNSUPPORTED_FORMAT  

  * AUDCLNT_E_ENDPOINT_CREATE_FAILED  

* When Spatial Sound is used by your title you will be interacting with the ISAC APIs and they also return error codes surrounding device invalidation. For ISAC, invalidation occurs when the audio endpoint is changed or the spatial rendering mode is changed during playback. More information on recovering from an invalid device error with ISAC is [here](/windows/win32/coreaudio/recovering-from-an-invalid-device-error-spatial-sound). This happens when any of the following methods returns one of the following values.

    Methods:  
  * [ISpatialAudioObjectRenderStreamBase](/windows/win32/api/spatialaudioclient/nn-spatialaudioclient-ispatialaudioobjectrenderstreambase)  

  * [ISpatialAudioObjectRenderStream](/windows/win32/api/spatialaudioclient/nn-spatialaudioclient-ispatialaudioobjectrenderstream)  
  * [ISpatialAudioObjectRenderStreamForMetadata](/windows/win32/api/spatialaudiometadata/nn-spatialaudiometadata-ispatialaudioobjectrenderstreamformetadata)  
  * [ISpatialAudioObjectRenderStreamForHrtf](/windows/win32/api/spatialaudiohrtf/nn-spatialaudiohrtf-ispatialaudioobjectrenderstreamforhrtf)  
  
  Values:  
  * SPTLAUDCLNT_E_DESTROYED  
  * AUDCLNT_E_DEVICE_INVALIDATED  
  * AUDCLNT_E_RESOURCES_INVALIDATED  
  * AUDCLNT_E_UNSUPPORTED_FORMAT  
  * SPTLAUDCLNT_E_INTERNAL  

    Additionally, plugging in or unplugging a headset from the controller when the console is set up to use a Spatial format (like Windows Sonic for Headphones) will likely lead to these events. 

* An audio device invalidation can occur at any time after the [IMMDevice](/windows/win32/api/mmdeviceapi/nn-mmdeviceapi-immdevice) is obtained from the [MMDevice API](/windows/desktop/coreaudio/mmdevice-api). All calls including [IMMDevice::Activate](/windows/win32/api/mmdeviceapi/nf-mmdeviceapi-immdevice-activate) can return an invalidation error. Anytime the game encounters an invalidation error, it should re-create its audio streams by first obtaining a new IMMDevice through [IMMDeviceEnumerator](/windows/win32/api/mmdeviceapi/nf-mmdeviceapi-immdevice-activate).

## Changes in API 

| Target platform| Xbox One Software Development Kit API| Microsoft Game Development Kit (GDK) API replacement| Description| 
| --- | --- | --- | --- | --- | --- | --- | --- | --- | 
| PC and Xbox| ActivateAudioInterfaceAsync and IActivateAudioInterfaceAsync| [IMMDevice::Activate()](/windows/desktop/api/mmdeviceapi/nf-mmdeviceapi-immdevice-activate)| To activate an audio client synchronously from an [IMMDevice](/windows/desktop/api/Mmdeviceapi/nn-mmdeviceapi-immdevice). Use [MMDevice API](/windows/desktop/coreaudio/mmdevice-api) to enumerate endpoints.|
| PC and Xbox| IAudioClient2::RegisterXBoxVolumeNotificationCallback and IAudioClient2::UnregisterXBoxVolumeNotificationCallback| [AudioStateMonitor API](../reference\audio\audiostatemonitor\interfaces/iaudiostatemonitor.md)| These APIs were previously intended to alert titles that game media streams were attenuated. The new way of doing it is by using the [AudioStateMonitor API](../reference\audio\audiostatemonitor\interfaces/iaudiostatemonitor.md).|
| PC and Xbox| ExcludeFromGameDVRCapture| Not applicable| When creating an [AudioClient](/windows/desktop/api/audioclient/nf-audioclient-iaudioclient-initialize), use AUDCLNT_STREAMFLAGS_EXCLUDE_FROM_GAMEDVR_CAPTURE as a StreamFlags constant. Include XAUDIO2XBOX.H.|
| PC and Xbox| IMMGameDVRDeviceCreator| Not applicable| Deprecated.|
| Xbox| IMMXBoxDevice| Not applicable| Deprecated.|
| PC and Xbox| GetPnpId| Not applicable| Deprecated.|
| Xbox| IMMXboxDeviceEnumerator| [IAudioClient::GetMixFormat](/windows/desktop/api/audioclient/nf-audioclient-iaudioclient-getmixformat)| |
| Xbox| GetHdAudioChannelCounts, RegisterChannelCountNotificationCallback, and UnregisterChannelCountNotificationCallback| [IAudioClient::GetMixFormat](/windows/desktop/api/audioclient/nf-audioclient-iaudioclient-getmixformat)| If the endpoint format changes, your streams will be invalidated. The next call to [IAudioClient::GetMixFormat](/windows/desktop/api/audioclient/nf-audioclient-iaudioclient-getmixformat) will return the appropriate channel count for the endpoint.|
| Xbox| DisableBitStreamOut and RestoreBitstreamOut| Not applicable| Deprecated.|
| PC and Xbox| EnableSpatialAudio| Not applicable| Call is no longer required to use Spatial Sound.|
| PC and Xbox| SetWasapiThreadAffinityMask| Not applicable| Deprecated. Games that use XAudio2 can choose to adjust the *XAudio2Processor* parameter with [XAudio2CreateWithSharedContexts](../reference\audio\xaudio2xbox\functions/xaudio2createwithsharedcontexts.md) to specify which processor XAudio2 runs on.|

## Reference API documentation

- [AudioStateMonitor (API contents)](../reference\audio\audiostatemonitor/audiostatemonitor_members.md)
- [XAudio2Xbox (API contents)](../reference\audio\xaudio2xbox/xaudio2xbox_members.md)
  - Functions
    - [XAudio2CreateWithSharedContexts](../reference\audio\xaudio2xbox\functions/xaudio2createwithsharedcontexts.md)
## See also  
[Microsoft Game Development Kit samples list](../gdk-dev\development-downloads/gdk-samples-list.md)  
  

