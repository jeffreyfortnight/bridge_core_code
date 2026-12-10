
/**************************************************************************
 *
 * Copyright (c) Microsoft Corporation.  All rights reserved.
 *
 * File:    xaudio2xbox.h
 * Content: Additional declarations for the XAudio2 game audio API,
 *          specific for Xbox One game consoles.
 *
 **************************************************************************/

#pragma once
#ifndef __XAUDIO2_XBOX_INCLUDED__
#define __XAUDIO2_XBOX_INCLUDED__

#include <xaudio2.h>
#include <GameAudioAPIs.h>
#include <AcpHal.h>            // ACP HAL
#pragma region Application Family
#if WINAPI_FAMILY_PARTITION(WINAPI_PARTITION_GAMES)

// Additional flags
#define XAUDIO2_DO_NOT_USE_SHAPE              0x0400    // Used in XAudio2Create, XAudio2CreateWithSharedContexts & IXAudio2::CreateSourceVoice/SubmixVoice to prohibit the engine/voice from using SHAPE (including XMA)
#define XAUDIO2_DO_NOT_SHARE_SHAPE_CONTEXTS   0x0800    // Used in XAudio2CreateWithSharedContexts to force exclusive use of the SHAPE contexts provided (no other engine instance will share the contexts)
#define XAUDIO2_EXCLUDE_FROM_GAME_DVR_CAPTURE 0x4000    // Used in IXAudio2::CreateMasteringVoice to prevent the voice from being captured by game DVR

// Additional FX class IDs
#ifdef __cplusplus
// Loudness meter FXAPO. Instantiate with CreateFX
class __declspec(uuid("54E34CC6-934C-4DCC-B53D-85C2088644D3")) FXLoudness;
EXTERN_C const GUID DECLSPEC_SELECTANY CLSID_FXLoudness = __uuidof(FXLoudness);
#else // __cplusplus
DEFINE_GUID(CLSID_FXLoudness, 0x54E34CC6, 0x934C, 0x4DCC, 0xB5, 0x3D, 0x85, 0xC2, 0x08, 0x86, 0x44, 0xD3);
#endif // __cplusplus

// Loudness parameters for the FXLoudness FXAPO, used with IXAPOParameters::SetParameters:
// Loudness Units relative to Full Scale (LUFS) is a synonym for LKFS that was introduced in EBU R128
// Each LUFS unit is 1 dB.
// Loudness supports only FLOAT32 audio format at 48 kHz.
typedef struct FXLOUDNESS_PARAMETERS
{
    double MomentaryLUFS;
    double ShortTermLUFS;
    double IntegratedLUFS;
    double RangeHigh;
    double RangeLow;
    float TruePeak;
} FXLOUDNESS_PARAMETERS;

// When the SHAPE (Scalable Hardware Audio Processing Engine) is used on XBox One, it is possible to
// share SHAPE state across multiple IXAudio2 instances. PXAUDIO2_SHARED_SHAPE_CONTEXTS is a pointer
// to the shared state.
#ifndef PXAUDIO2_SHARED_SHAPE_CONTEXTS
#define PXAUDIO2_SHARED_SHAPE_CONTEXTS struct SHARED_SHAPE_CONTEXTS*
#endif
// This function works the same way as XAudio2Create but it takes one extra parameter, to allow
// state for the Scalable Hardware Audio Processing Engine (SHAPE) on Xbox One to be shared across
// multiple IXAudio2 instances.
XAUDIO2_STDAPI XAudio2CreateWithSharedContexts(
    _Outptr_ IXAudio2** ppXAudio2,
    _In_ UINT32 Flags,
    _In_ XAUDIO2_PROCESSOR XAudio2Processor,
    _In_ const PXAUDIO2_SHARED_SHAPE_CONTEXTS SharedShapeContexts);

#ifndef __cplusplus
// When using older xaudio2.h header where IXAudio2_RegisterForCallbacks and IXAudio2_UnregisterForCallbacks are not defined,
// define those macros here.
#ifndef IXAudio2_RegisterForCallbacks
typedef HRESULT(STDMETHODCALLTYPE *_FNREGISTERFORCALLBACK)(_In_ IXAudio2*, _In_ IXAudio2EngineCallback*);
typedef void(STDMETHODCALLTYPE *_FNUNREGISTERFORCALLBACK)(_In_ IXAudio2*, _In_ IXAudio2EngineCallback*);
#define IXAudio2_RegisterForCallbacks(This,pCallback) (((_FNREGISTERFORCALLBACK)((This)->lpVtbl->RegisterForCallbacks))(This,pCallback))
#define IXAudio2_UnregisterForCallbacks(This,pCallback) (((_FNUNREGISTERFORCALLBACK)((This)->lpVtbl->UnregisterForCallbacks))(This,pCallback))
#endif // IXAudio2_RegisterForCallbacks
#endif // __cplusplus

#endif // #if WINAPI_FAMILY_PARTITION(WINAPI_PARTITION_GAMES)
#pragma endregion

#endif // #ifndef __XAUDIO2_XBOX_INCLUDED__

