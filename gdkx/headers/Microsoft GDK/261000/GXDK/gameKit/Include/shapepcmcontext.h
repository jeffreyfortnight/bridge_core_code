/*++

Copyright (C) Microsoft Corporation.  All rights reserved.

Module Name:

    ShapePcmContext.h

Abstract:

    SHAPE PCM context data types and utilities

--*/

#pragma once
#ifndef SHAPE_PCM_CONTEXT_H
#define SHAPE_PCM_CONTEXT_H

#include "ShapeContexts.h"

////////////////////////////////////////////////////////////////////////////////
// Flags used by the ACP command ACP_COMMAND_UPDATE_PCM_CONTEXT
////////////////////////////////////////////////////////////////////////////////

static const UINT32 SHAPE_PCM_UPDATE_BUFFER_START             = 0x00000001;
static const UINT32 SHAPE_PCM_UPDATE_BUFFER_LENGTH            = 0x00000002;
static const UINT32 SHAPE_PCM_UPDATE_FORMAT                   = 0x00000004;
static const UINT32 SHAPE_PCM_UPDATE_MODE                     = 0x00000008;
static const UINT32 SHAPE_PCM_UPDATE_READ_POINTER             = 0x00000010;
static const UINT32 SHAPE_PCM_UPDATE_LOOP_START_WRITE_POINTER = 0x00000020;
static const UINT32 SHAPE_PCM_UPDATE_LOOP_END                 = 0x00000040;
static const UINT32 SHAPE_PCM_UPDATE_LOOP_COUNT               = 0x00000080;
static const UINT32 SHAPE_PCM_UPDATE_FULL                     = 0x00000100;
static const UINT32 SHAPE_PCM_UPDATE_MASK                     = 0x000001ff;

////////////////////////////////////////////////////////////////////////////////
// SHAPE PCM Context
////////////////////////////////////////////////////////////////////////////////

#pragma pack(push, 1)
struct SHAPE_PCM_CONTEXT
{
    UINT32 bufferStart            : 32; // W: Audio buffer  

    UINT32 bufferLength           : 21; // W: Length of audio buffer in samples
    UINT32                        : 11;
                           
    UINT32 loopCount              : 8;  // R/W: Loop count
    UINT32                        : 8;
    UINT32 full                   : 1;  // W: For circular buffers: when readPointer == loopStartWritePointer: 1 == full buffer, 0 == empty buffer
    UINT32                        : 15;
                           
    UINT32 readPointer            : 21; // R/W: Frame aligned (128 sample) offset in samples from the beginning of audio buffer (lower 7 bits are ignored)     
    UINT32                        : 11;

    UINT32 loopStartWritePointer  : 21; // W: Non-frame aligned sample offset from the beginning the audio buffer indicating the loop start (for linear buffers, or the write pointer for circular buffers)
    UINT32                        : 11;

    UINT32 loopEnd                : 21; // W: Non-frame aligned sample offset from the beginning of the audio buffer indicating the loop end. Minimum loop size if 128 samples.
    UINT32                        : 11;

    UINT32 mode                   : 1;  // W: SHAPE_PCM_MODE
    UINT32                        : 15;
    UINT32 format                 : 2;  // W: SHAPE_PCM_FORMAT  
    UINT32                        : 14;

    UINT32 reserved[1];
};
#pragma pack(pop)

C_ASSERT(sizeof(SHAPE_PCM_CONTEXT) == 32);

////////////////////////////////////////////////////////////////////////////////
// SHAPE PCM Constants
////////////////////////////////////////////////////////////////////////////////

static const UINT32 SHAPE_PCM_MAX_BUFFER_LENGTH = 2097151;
static const UINT32 SHAPE_PCM_READ_POINTER_MASK = 0xffffff80;
static const UINT32 SHAPE_PCM_MAX_LOOP_COUNT = 254;
static const UINT32 SHAPE_PCM_INFINITE_LOOP_COUNT = 255;
static const UINT32 SHAPE_PCM_CIRCULAR_BUFFER_ALIGNMENT = 128; // 128 sample aligned

////////////////////////////////////////////////////////////////////////////////
// SHAPE PCM Enumerations
////////////////////////////////////////////////////////////////////////////////

enum SHAPE_PCM_MODE
{
    SHAPE_PCM_MODE_LINEAR,  // Single one-shot buffer
    SHAPE_PCM_MODE_CIRCULAR // Circular buffer
};

enum SHAPE_PCM_FORMAT
{
    SHAPE_PCM_FORMAT_16_BIT_MONO,
    SHAPE_PCM_FORMAT_16_BIT_STEREO, // Treated as a single 32bit sample for read and write pointers
    SHAPE_PCM_FORMAT_32_BIT_MONO, // 24bit left justified or 32bit with lower 8 bits masked off
    SHAPE_PCM_FORMAT_32_BIT_FLOAT
};

////////////////////////////////////////////////////////////////////////////////
// SHAPE PCM Utilities
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
// Set the PCM context audio buffer
inline HRESULT 
SetShapePcmAudioBuffer
(
    _Inout_ SHAPE_PCM_CONTEXT* context,
    // Context to modify
    
    _In_ const void* audioBuffer
    // Audio buffer (alignment requirement depends on the type of buffer and the format)
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) || (audioBuffer == nullptr) ||
       !ApuIsVirtualAddressValid(audioBuffer, 1))
    {
        return E_INVALIDARG;
    }
#endif

    context->bufferStart = ApuMapVirtualAddress(audioBuffer);
    return S_OK;
}

//------------------------------------------------------------------------------
// Set the PCM context audio buffer
inline HRESULT 
SetShapePcmAudioBuffer
(
    _Inout_ SHAPE_PCM_CONTEXT* context,
    // Context to modify
    
    _In_ APU_ADDRESS audioBuffer
    // Audio buffer (alignment requirement depends on the type of buffer and the format)
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) || (audioBuffer == 0))
    {
        return E_INVALIDARG;
    }
#endif

    context->bufferStart = (UINT32)audioBuffer;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the PCM context audio buffer
inline void*
GetShapePcmAudioBuffer
(
    _In_ SHAPE_PCM_CONTEXT* context
    // Context to query
)
{
    return ApuMapApuAddress(context->bufferStart);
}

//------------------------------------------------------------------------------
// Sets the PCM context buffer length
inline HRESULT
SetShapePcmBufferLength
(
    _Inout_ SHAPE_PCM_CONTEXT* context,
    // Context to modify
    
    UINT32 bufferLengthInSamples
    // Length of audio buffer in samples
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) || (bufferLengthInSamples > SHAPE_PCM_MAX_BUFFER_LENGTH))
    {
        return E_INVALIDARG;
    }
#endif

    context->bufferLength = bufferLengthInSamples;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the PCM context buffer length
inline UINT32
GetShapePcmBufferLength
(
    _In_ const SHAPE_PCM_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->bufferLength;
}

//------------------------------------------------------------------------------
// Sets the PCM context buffer format
inline HRESULT
SetShapePcmFormat
(
    _Inout_ SHAPE_PCM_CONTEXT* context,
    // Context to modify
    
    SHAPE_PCM_FORMAT format
    // Format of audio buffer
    )
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if(context == nullptr)
    {
        return E_INVALIDARG;
    }
#endif

    context->format = format;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the PCM context buffer format
inline SHAPE_PCM_FORMAT
GetShapePcmFormat
(
    _In_ const SHAPE_PCM_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (SHAPE_PCM_FORMAT)context->format;
}

//------------------------------------------------------------------------------
// Sets the PCM context mode
inline HRESULT
SetShapePcmMode
(
    _Inout_ SHAPE_PCM_CONTEXT* context,
    // Context to modify

    SHAPE_PCM_MODE mode
    // Buffer mode
    )
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if(context == nullptr)
    {
        return E_INVALIDARG;
    }
#endif

    context->mode = mode;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the PCM context mode
inline SHAPE_PCM_MODE
GetShapePcmMode
(
    _In_ const SHAPE_PCM_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (SHAPE_PCM_MODE)context->mode;
}

//------------------------------------------------------------------------------
// Sets the PCM context read pointer
inline HRESULT
SetShapePcmReadPointer
(
    _Inout_ SHAPE_PCM_CONTEXT* context,
    // Context to modify
    
    UINT32 readPointerInSamples
    // Read pointer into audio buffer (sample index) aligned to 128 samples
    )
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (readPointerInSamples > SHAPE_PCM_MAX_BUFFER_LENGTH) || 
       (readPointerInSamples & ~SHAPE_PCM_READ_POINTER_MASK))
    {
        return E_INVALIDARG;
    }
#endif

    context->readPointer = readPointerInSamples;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the PCM context read pointer (sample offset)
inline UINT32
GetShapePcmReadPointer
(
    _In_ const SHAPE_PCM_CONTEXT* context 
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->readPointer;
}

//------------------------------------------------------------------------------
// Sets the PCM context loop start or write pointer
inline HRESULT
SetShapePcmLoopStartOrWritePointer
(
    _Inout_ SHAPE_PCM_CONTEXT* context,
    // Context to modify
    
    UINT32 loopStartOrWritePointerInSamples
    // Loop start for linear buffers, write pointer for circular buffers (sample offset)
    )
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (loopStartOrWritePointerInSamples > SHAPE_PCM_MAX_BUFFER_LENGTH))
    {
        return E_INVALIDARG;
    }
#endif

    context->loopStartWritePointer = loopStartOrWritePointerInSamples;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the PCM context loop start or write pointer (sample offset)
inline UINT32
GetShapePcmLoopStartOrWritePointer
(
    _In_ const SHAPE_PCM_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->loopStartWritePointer;
}

//------------------------------------------------------------------------------
// Sets the PCM context loop end
inline HRESULT 
SetShapePcmLoopEnd
(
    _Inout_ SHAPE_PCM_CONTEXT* context,
    // Context to query

    UINT32 loopEndInSamples
    // Loop end for linear buffers (in samples)
    )
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (loopEndInSamples > SHAPE_PCM_MAX_BUFFER_LENGTH))
    {
        return E_INVALIDARG;
    }
#endif

    context->loopEnd = loopEndInSamples;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the PCM context loop end (sample offset)
inline UINT32
GetShapePcmLoopEnd
(
    _In_ const SHAPE_PCM_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->loopEnd;
}

//------------------------------------------------------------------------------
// Sets the PCM context loop count
inline HRESULT 
SetShapePcmLoopCount
(
    _Inout_ SHAPE_PCM_CONTEXT* context,
    // Context to modify

    UINT32 loopCount
    // Loop count for linear buffers
    )
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       ((loopCount > SHAPE_PCM_MAX_LOOP_COUNT) && (loopCount != SHAPE_PCM_INFINITE_LOOP_COUNT)))
    {
        return E_INVALIDARG;
    }
#endif

    context->loopCount = loopCount;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the PCM context loop count
inline UINT32
GetShapePcmLoopCount(
    _In_ const SHAPE_PCM_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->loopCount;
}

//------------------------------------------------------------------------------
// Sets the PCM context buffer full flag
inline HRESULT
SetShapePcmBufferFull
(
    _Inout_ SHAPE_PCM_CONTEXT* context,
    // Context to modify
    
    bool bufferFull
    // True if the circular buffer is full, False otherwise
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if(context == nullptr)
    {
        return E_INVALIDARG;
    }
#endif

    context->full = bufferFull ? 1u : 0u;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the PCM context buffer full flag
// true if the buffer is full, false otherwise (only valid for circular buffers)
inline bool
GetShapePcmBufferFull
(
    _In_ const SHAPE_PCM_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->full != 0;
}

#endif // #ifndef SHAPE_PCM_CONTEXT_H
