
/**************************************************************************
 *
 * Copyright (c) Microsoft Corporation.  All rights reserved.
 *
 * File:    GameAudioAPIs.h
 * Content: Additional declarations for the audio APIs,
 *          that are specific to Game OS.
 *
 **************************************************************************/
#ifdef _MSC_VER
#pragma once
#endif

#ifndef __GAME_AUDIO_APIS_INCLUDED__
#define __GAME_AUDIO_APIS_INCLUDED__

#pragma region Application Family
#if WINAPI_FAMILY_PARTITION(WINAPI_PARTITION_GAMES)

// Additional flags for IAudioClient
#define AUDCLNT_STREAMFLAGS_EXCLUDE_FROM_GAME_DVR_CAPTURE 0x01000000 // used in IAudioClient::Initialize to prevent the stream from being captured by game DVR

// Additional flags for ISpatialAudioClient
#define SPATIAL_AUDIO_STREAM_OPTIONS_EXCLUDE_FROM_GAME_DVR_CAPTURE 0x01000000 // used in SPATIAL_AUDIO_STREAM_OPTIONS to prevent the spatial audio stream from being captured by game DVR

#endif // #if WINAPI_FAMILY_PARTITION(WINAPI_PARTITION_GAMES)
#pragma endregion

#endif // #ifndef__GAME_AUDIO_APIS_INCLUDED__

