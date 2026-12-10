---
author: M-Stahl
title: "Audio overview"
description: "Describes the capabilities of Xbox one audio."
kindex: Audio overview
ms.author: algren
ms.topic: article
edited: 06/23/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Overview of audio

Video games engage three senses in users: sight, touch, and hearing. It's important to make full use of a user's hearing. Well-designed audio helps elicit more meaningful feedback from the user and helps tell stories and evoke emotions.

To help ensure that your game sounds its absolute best, use the following on the platform.

* General capabilities such as surround sound and hardware acceleration
* Specific features such as fold-down (also called *downmixing*) and category ducking

Use the information in this topic to produce the best audio experience possible for your game.

* [Audio categories on Xbox and Windows 10](audio.md#ID_CATEGORIES)  
* [Voice Chat](audio.md#ID_VOICECHAT)  
* [Endpoint compatibility](audio.md#ID_ENDPOINT)  
* [Limits on clients](audio.md#ID_LIMITS)  
* [Run from PC](audio.md#ID_RFPC)  

___
<a id="ID_CATEGORIES"></a>

## Audio categories on Xbox and Windows 10

This section describes how the platform ducks (attenuates) your game's audio. By designating an audio category for a sound or a group of sounds, you can invoke the system-level priority rules to achieve clear sound and a feature-rich user experience.

### Examples

* Users can choose their own background music stream. Using this option should make the in-game musical score inaudible.

* Some system-level notifications, such as Xbox Achievement notifications, are very important to users and bring consistency to the experience across every game on the system. These sounds will duck (attenuate) the master mix of your game.

* A game might require that the sources of the user's live voice (such as Game Chat and Party Chat) are always audible over the prerecorded in-game dialog. You can help the gameplay by managing the audio priority.

The following code example shows the audio categories that you can assign and manage.

```cpp  
typedef enum _AUDIO_STREAM_CATEGORY {  
    AudioCategory_Other = 0,  
    AudioCategory_Communications,  
    AudioCategory_Alerts,  
    AudioCategory_SoundEffects,  
    AudioCategory_GameEffects,  
    AudioCategory_GameMedia,  
    AudioCategory_GameChat,  
    AudioCategory_Speech,  
    AudioCategory_Movie,  
    AudioCategory_Media  
} AUDIO_STREAM_CATEGORY;  
```  

For the same list with constants and calls, see [AUDIO_STREAM_CATEGORY enumeration](/windows/desktop/api/audiosessiontypes/ne-audiosessiontypes-audio_stream_category) on Microsoft Docs. It's a developer-oriented, in-depth discussion of the technology.

For specific information on how your game can set the category please refer to the WASAPI [SetClientProperties](/windows/win32/api/audioclient/nf-audioclient-iaudioclient2-setclientproperties) method or the XAudio2 [CreateMasteringVoice](/windows/win32/api/xaudio2/nf-xaudio2-ixaudio2-createmasteringvoice) method, depending on your implementation.

___
<a id="ID_VOICECHAT"></a>  

## Voice Chat  

Xbox is one of the most socially engaging platforms, partly due to its chat features.

To enhance the experience within a multiplayer game:

* Ensure that the voices of the users in Game Chat are never mixed with users in a Party Chat.
* Ensure that user voices are *always* heard over the in-game audio mix.

In order too manage audio priority and dynamic mix, use the audio category `AudioCategory_GameChat` for your capture stream. Setting the category for the capture stream accordingly on Xbox guarantees mic priority for users already in a communication channel. Note that using Xbox provided APIs such as Game Chat 2 or PlayFab Party, will automatically tag the capture stream for you.

For an example of how to know when to create a GameChat audio capture stream, see [CreateCaptureAudioStateMonitor](../reference\audio\audiostatemonitor\functions/createcaptureaudiostatemonitor.md).

### Game DVR and Broadcasting

Voice chat should be considered user generated content which can contain personally identifiable information or other potentially sensitive data. Because of this a user's rendered voice in game chat should never be included in any recorded clips or game captures. This can be done by assigning the proper audio category to the render stream containing the user's voice, `AudioCategory_GameChat`. This tags the stream accordingly so that the system knows to ignore this audio stream when capturing for Game DVR clips.

### Game Chat

Use Game Chat 2 to easily add voice and text chat communication to your game while respecting your users' privacy settings and fulfilling the Xbox console Microsoft Game Development Kit (GDK) title requirements that relate to voice and text chat.

For details, see [Using the Game Chat 2 C++ API](../services\multiplayer\chat\game-chat2/using-game-chat-2.md).



___
<a id="ID_ENDPOINT"></a>  

## Endpoint compatibility

Users have various home setups. For example, some users listen through headphones and others listen through elaborately arranged speakers. Therefore, ensure that your game supports stereo, surround, and spatial sound.

The Xbox platform processes all audio in 48KHz sample rate. For the best quality and performance, ensure all audio processed through the core audio APIs uses this sample rate.

The Xbox platform makes it relatively easy to achieve endpoint compatibility. You can create your code once and have your audio play well on any user configuration with minimal title-side work.

### Handling different channel counts

The information that the Xbox platform provides back to the game is highly realistic. Therefore, you can have more accurate fold-downs (downmixes) and, ultimately, produce the most immersive experience possible. For example, if a user's audio setup is rendering 5.1 audio to the room, the Xbox platform requests 5.1 audio from your game. The same applies to the 2.0 and 7.1 speaker configurations. If spatial audio is being rendered through stereo headphones, the Xbox platform requests 7.1 audio from your game.

The game must support changing between these user formats while it is running. A user may plug in headphones or turn on their soundbar, prompting the Xbox to recalculate the channel count the game must provide. When this occurs, the game will receive an invalid device error in [WASAPI](/windows/win32/coreaudio/recovering-from-an-invalid-device-error) and [ISACAPI](/windows/win32/coreaudio/recovering-from-an-invalid-device-error-spatial-sound). More information on these errors specific to Xbox can be found in the [comparison of XDK and GDK audio](./comparison-of-xdk-and-gdk-audio-api.md).

While it is recommended that a game provide audio to match the user's speaker configuration, the Windows Audio Session API (WASAPI) supports upmixing/downmixing internally for channel counts. To do so, provide the flag `AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM` when initializing an audio client. When using this flag, the title should always provide 7.1 channel audio to ensure users with a surround sound system continue to receive an immersive experience. More information on available stream flags can be on [AUDCLNT_STREAMFLAGS_XXX Constants](/windows/win32/coreaudio/audclnt-streamflags-xxx-constants).

When downmixing, Xbox uses the following coefficients based on AC-3 standards:

**7.1 to Stereo**

| Source | Left | Right |
| ------ | ---- | ----- |
| Front Left | 0 dB | -âˆž dB |
| Front Right | -âˆž dB | 0 dB |
| Center | -3 dB | -3 dB |
| LFE | -âˆž dB | -âˆž dB |
| Surround Left | -3 dB | -âˆž dB |
| Surround Right | -âˆž dB | -3 dB |
| Rear Left | -3 dB | -âˆž dB |
| Rear Right | -âˆž dB | -3 dB |


**5.1 to Stereo**

| Source | Left | Right  |
| ------ | ---- | ----- |
| Front Left | 0 dB | -âˆž dB |
| Front Right | -âˆž dB | 0 dB |
| Center | -3 dB | -3 dB |
| LFE | -âˆž dB | -âˆž dB |
| Surround Left | -3 dB | -âˆž dB |
| Surround Right | -âˆž dB | -3 dB |


**7.1 to 5.1**
> [!NOTE]
> Differs from AC-3 Standard

| Source | Left | Right | Center | LFE | Surround Left | Surround Right |
| ------ | ---- | ----- | ------ | --- | ------------- | -------------- |
| Front Left | 0 dB | -âˆž dB | -âˆž dB | -âˆž dB | -8.35 dB | -âˆž dB |
| Front Right | -âˆž dB | 0 dB | -âˆž dB | -âˆž dB | -âˆž dB | -8.35 dB |
| Center | -âˆž dB | -âˆž dB | 0 dB | -âˆž dB | -âˆž dB | -âˆž dB |
| LFE | -âˆž dB | -âˆž dB | -âˆž dB | 0 dB | -âˆž dB | -âˆž dB |
| Surround Left | -âˆž dB | -âˆž dB | -âˆž dB | -âˆž dB | 0 dB | -âˆž dB |
| Surround Right | -âˆž dB | -âˆž dB | -âˆž dB | -âˆž dB | -âˆž dB | 0 dB |
| Rear Left | -âˆž dB | -âˆž dB | -âˆž dB | -âˆž dB | -0.9 dB | -7.25 dB |
| Rear Right | -âˆž dB | -âˆž dB | -âˆž dB | -âˆž dB | -7.25 dB | -0.9 dB |


### Endpoints for spatial sound

For details about spatial sound and its use, see [Spatial Sound](/windows/desktop/coreaudio/spatial-sound) on Microsoft Docs.

Choose one of the following two audio-rendering paths in code.

#### Windows Audio Session API (WASAPI)

WASAPI, the default call, delivers surround and stereo experiences. WASAPI has existed since Xbox&nbsp;360.

#### Interactive Spatial Audio Client API (ISACAPI)

ISACAPI is our spatial sound renderer. Use ISACAPI to add height-based audio around the user (via head-related transfer function (HRTF)) and to render audio through headphones, built-in PC speakers, or external HDMI decoders (such as Dolby Atmos AVRs). You can send sounds, groups of sounds, or your entire mix to ISACAPI.

In addition to using WASAPI or ISACAPI separately, you can mix and match the two renderer paths within your title according to your needs and preferences.

 An end user can select a spatial format from the Audio Settings menu. Xbox supports the following formats.

* **Windows Sonic:** Headphone HRTF
* **Dolby Atmos:** Headphone HRTF, built-in speakers, and HDMI AVRs
* **How to adopt spatial:** See the Middleware section
* **GoldenEar:** Results of direct-to-ears and guidance about coloration

Following are examples of content that's commonly spatialized or not spatialized.

* **Spatialized:** Environmental sounds, location-based sound effects, and diegetic in-world music sources
* **Not spatialized:** Surround or stereo, 2D sounds for UI/UX and heads up display (HUD) overlays, and musical score (often stereo or quad with static panning)

___
<a id="ID_LIMITS"></a>  

## Limits on Audio Client Creation

On Xbox platforms, there is a hard limit of 30 total active event-based audio or spatial audio clients. Clients created after this limit is reached will fail initialization with E_OUTOFMEMORY. Additionally, there is a 1 MB buffer size limit for the total buffer space used by all clients. If this limit is reached, further client initialization will fail with E_OUTOFMEMORY until other clients are destroyed.

___
<a id="ID_RFPC"></a>  

## Audio and "Run From PC"

On Xbox One platforms, using the "Run From PC" function will likely cause extensive glitching to occur in the audio.
Therefore it is not recommended for games to measure audio performance on Xbox One consoles when using Run From PC. On
Xbox Series consoles, glitching will be less likely, but still possible.
## Reference API documentation

- [AudioStateMonitor (API contents)](../reference\audio\audiostatemonitor/audiostatemonitor_members.md)
  - Functions
    - [CreateCaptureAudioStateMonitor](../reference\audio\audiostatemonitor\functions/createcaptureaudiostatemonitor.md)
## See also

[Audio](../features\console\audio/gc-audio-toc.md)  
[Chat](../services\multiplayer\chat/gc-chat-toc.md)  
[Overview of spatial sound](spatial-audio-overview.md)  
[WASAPI](wasapi-overview.md)  
  


