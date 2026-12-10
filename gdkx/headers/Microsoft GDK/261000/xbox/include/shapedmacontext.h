/*++

Copyright (C) Microsoft Corporation.  All rights reserved.

Module Name:

    ShapeDmaContext.h

Abstract:

    SHAPE DMA context data types and utilities

    DMA buffers are circular and contain de-interleaved samples in 128 sample blocks.
    Each sample is either a 32 bit float or 32 bit signed integer.
 
    The full size of the DMA buffer (in bytes) is calculated as follows:
        fullBufferSizeInBytes = 128 * 4 * numChannels * numFrames

    Read and write pointers are incremented as such:
        readPointer = (readPointer + 1) % numFrames
        writePointer = (writePointer + 1) % numFrames

    Addresses within the audio buffer are calculated as follows:
        readAddress = audioBuffer + (128 * 4 * ((readPointer * numChannels) + channel))
        writeAddress = audioBuffer + (128 * 4 * ((writePointer * numChannels) + channel))


    For example:
    If the DMA buffer contains 3 frames of 4 channels of audio, the buffer will look like:

    Frame 0           Frame 1           Frame 2
    Ch0-Ch1-Ch2-Ch3 | Ch0-Ch1-Ch2-Ch3 | Ch0-Ch1-Ch2-Ch3 

    with each channel block (Ch#) containing 128 contiguous samples.

    Note:
    In the equations above, numFrames and numChannels are one-based.
    They are stored in the context as zero-based values.
    ex: An actual channel count of 4 is stored as 3.

--*/

#pragma once
#ifndef SHAPE_DMA_CONTEXT_H
#define SHAPE_DMA_CONTEXT_H

#include "ShapeContexts.h"

////////////////////////////////////////////////////////////////////////////////
// Flags used by the ACP command ACP_COMMAND_UPDATE_DMA_CONTEXT
////////////////////////////////////////////////////////////////////////////////

static const UINT32 SHAPE_DMA_UPDATE_READ_POINTER  = 0x00000001;
static const UINT32 SHAPE_DMA_UPDATE_WRITE_POINTER = 0x00000002;
static const UINT32 SHAPE_DMA_UPDATE_FULL          = 0x00000004;
static const UINT32 SHAPE_DMA_UPDATE_ADDRESS       = 0x00000008;
static const UINT32 SHAPE_DMA_UPDATE_NUM_FRAMES    = 0x00000010;
static const UINT32 SHAPE_DMA_UPDATE_FLOAT_CONVERT = 0x00000020;
static const UINT32 SHAPE_DMA_UPDATE_NUM_CHANNELS  = 0x00000040;
static const UINT32 SHAPE_DMA_UPDATE_CHANNEL       = 0x00000080;
static const UINT32 SHAPE_DMA_UPDATE_MASK          = 0x000000ff;

////////////////////////////////////////////////////////////////////////////////
// SHAPE DMA Context
////////////////////////////////////////////////////////////////////////////////

#pragma pack(push, 1)
struct SHAPE_DMA_CONTEXT 
{
    UINT32 timestamp     : 21; // R: Timestamp context was processed
    UINT32               : 3;
    UINT32 mixBufPeakMag : 4;  // R: Peak Magnitude of output mix-buffer
    UINT32 peakMag       : 4;  // R: Peak Magnitude of output

    UINT32 readPointer   : 5;  // R/W: Read pointer from the start of buffer
    UINT32               : 3;
    UINT32 writePointer  : 5;  // R/W: Write pointer from the start of buffer
    UINT32               : 3;
    UINT32 full          : 1;  // R/W: When readPointer == writePointer, this indicates if the buffer is empty of full (1 = full, 0 = empty)
    UINT32               : 15;

    UINT32               : 9;
    UINT32 address       : 23; // W: Buffer address aligned to 128 samples (512 bytes): 32BitAddress & 0x1ff == 0: address = 32BitAddress >> 9

    UINT32 numFrames     : 5;  // W: Number of audio frames in the buffer
    UINT32               : 3;
    UINT32 floatConvert  : 1;  // W: 1 if the data needs to be converted to/from float, 0 if it's 32bit integer
    UINT32               : 7;
    UINT32 numChannels   : 3;  // W: Number of channels of audio in the buffer
    UINT32               : 5;
    UINT32 channel       : 3;  // W: The channel to read/write
    UINT32               : 5;
};
#pragma pack(pop)

C_ASSERT(sizeof(SHAPE_DMA_CONTEXT) == 16);

// Structure used to query read/write pointers and full bit in one operation
struct SHAPE_DMA_READ_WRITE_FULL
{
    UINT32 readPointer   : 5;  // R/W: Read pointer from the start of buffer
    UINT32               : 3;
    UINT32 writePointer  : 5;  // R/W: Write pointer from the start of buffer
    UINT32               : 3;
    UINT32 full          : 1;  // R/W: When readPointer == writePointer, this indicates if the buffer is empty of full (1 = full, 0 = empty)
    UINT32               : 15;
};
C_ASSERT(sizeof(SHAPE_DMA_READ_WRITE_FULL) == sizeof(UINT32));

////////////////////////////////////////////////////////////////////////////////
// SHAPE DMA Constants
////////////////////////////////////////////////////////////////////////////////

static const UINT32 SHAPE_DMA_MIN_READ_POINTER = 0;
static const UINT32 SHAPE_DMA_MAX_READ_POINTER = 31;
static const UINT32 SHAPE_DMA_MIN_WRITE_POINTER = 0;
static const UINT32 SHAPE_DMA_MAX_WRITE_POINTER = 31;
static const UINT32 SHAPE_DMA_MIN_NUM_FRAMES = 1;
static const UINT32 SHAPE_DMA_MAX_NUM_FRAMES = 32;
static const UINT32 SHAPE_DMA_MIN_NUM_CHANNELS = 1;
static const UINT32 SHAPE_DMA_MAX_NUM_CHANNELS = 8;
static const UINT32 SHAPE_DMA_ADDRESS_SHIFT = 9;
static const UINT32 SHAPE_DMA_ADDRESS_MASK = 0x1ff;
static const UINT32 SHAPE_DMA_ADDRESS_ALIGNMENT = 512;
static const UINT32 SHAPE_DMA_SAMPLES_PER_FRAME = 128;
static const UINT32 SHAPE_DMA_SAMPLE_SIZE_IN_BYTES = 4;

////////////////////////////////////////////////////////////////////////////////
// SHAPE DMA Utilities
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
// Sets the DMA read pointer
inline HRESULT
SetShapeDmaReadPointer
(
    _Inout_ SHAPE_DMA_CONTEXT* context,
    // Context to modify

    UINT32 readPointer
    // Read pointer within audio buffer (raw 5bit value - see comments at the top of the file for more information)
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (readPointer > SHAPE_DMA_MAX_READ_POINTER))
    {
        return E_INVALIDARG;
    }
#endif

    context->readPointer = readPointer;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the DMA read pointer
// raw 5bit value - See comments at the top of the file for more information
inline UINT32
GetShapeDmaReadPointer
(
    _In_ const SHAPE_DMA_CONTEXT* context 
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->readPointer;
}

//------------------------------------------------------------------------------
// Set the DMA write pointer
inline HRESULT
SetShapeDmaWritePointer
(
    _Inout_ SHAPE_DMA_CONTEXT* context,
    // Context to modify
    
    UINT32 writePointer
    // Write pointer within audio buffer (raw 5bit value - see comments at the top of the file for more information)
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) || 
       (writePointer > SHAPE_DMA_MAX_WRITE_POINTER))
    {
        return E_INVALIDARG;
    }
#endif

    context->writePointer = writePointer;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the DMA write pointer
// raw 5bit value - See comments at the top of the file for more information
inline UINT32
GetShapeDmaWritePointer
(
    _In_ const SHAPE_DMA_CONTEXT* context 
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->writePointer;
}

//------------------------------------------------------------------------------
// Set the DMA buffer full flag
inline HRESULT
SetShapeDmaBufferFull
(
    _Inout_ SHAPE_DMA_CONTEXT* context,
    // Context to modify

    bool bufferFull
    // True if the buffer is full, False if empty or partially filled
)
{
    SHAPE_ASSERT(context != nullptr);
    context->full = bufferFull ? 1u : 0u;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the buffer full flag
//------------------------------------------------------------------------------
inline bool
GetShapeDmaBufferFull
(
    _In_ const SHAPE_DMA_CONTEXT* context 
    // Context to query
)
{
    return (context->full != 0);
}

//------------------------------------------------------------------------------
// Set the DMA audio buffer
inline HRESULT
SetShapeDmaAudioBuffer
(
    _Inout_ SHAPE_DMA_CONTEXT* context,
    // Context to modify

    _In_ void* audioBuffer
    // Audio buffer to read / write aligned to 512 bytes
    )
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION

    if((context == nullptr) || 
       !ApuIsVirtualAddressValid(audioBuffer, SHAPE_DMA_ADDRESS_ALIGNMENT))
    {
        return E_INVALIDARG;
    }

#endif

    context->address = ApuMapVirtualAddress(audioBuffer) >> SHAPE_DMA_ADDRESS_SHIFT;
    return S_OK;
}

//------------------------------------------------------------------------------
// Set the DMA audio buffer
inline HRESULT
SetShapeDmaAudioBuffer
(
    _Inout_ SHAPE_DMA_CONTEXT* context,
    // Context to modify

    _In_ APU_ADDRESS audioBuffer
    // Audio buffer to read / write aligned to 512 bytes
    )
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION

    if((context == nullptr) || (audioBuffer == 0) || ((audioBuffer & (SHAPE_DMA_ADDRESS_ALIGNMENT - 1)) != 0))
    {
        return E_INVALIDARG;
    }

#endif

    context->address = (UINT32)audioBuffer >> SHAPE_DMA_ADDRESS_SHIFT;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the DMA audio buffer
inline void*
GetShapeDmaAudioBuffer
(
    _In_ const SHAPE_DMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return ApuMapApuAddress(context->address << SHAPE_DMA_ADDRESS_SHIFT);
}

//------------------------------------------------------------------------------
// Set the number of frames in the DMA audio buffer
inline HRESULT
SetShapeDmaNumFrames
(
    _Inout_ SHAPE_DMA_CONTEXT* context,
    // Context to modify
    
    UINT32 numFrames
    // Number of frames in the audio buffer (see comments at the top of the file for more information)
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (numFrames < SHAPE_DMA_MIN_NUM_FRAMES) || 
       (numFrames > SHAPE_DMA_MAX_NUM_FRAMES))
    {
        return E_INVALIDARG;
    }
#endif

    context->numFrames = numFrames - 1;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the number of frames in the audio buffer
// See comments at the top of the file for more information
inline UINT32
GetShapeDmaNumFrames
(
    _In_ const SHAPE_DMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->numFrames + 1;
}

//------------------------------------------------------------------------------
// Gets the total number of bytes in a complete frame 
// numChannels * samplesPerFrame * bytesPerSample
inline UINT32
GetShapeDmaBytesPerFrame
(
    _In_ const SHAPE_DMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (context->numChannels + 1) * SHAPE_DMA_SAMPLES_PER_FRAME * SHAPE_DMA_SAMPLE_SIZE_IN_BYTES;
}

//------------------------------------------------------------------------------
// Gets the number of bytes in the audio buffer
// See comments at the top of the file for more information
inline UINT32
GetShapeDmaNumBytes
(
    _In_ const SHAPE_DMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (context->numFrames + 1) * GetShapeDmaBytesPerFrame(context);
}

//------------------------------------------------------------------------------
// Set a flag indicating if the samples in the audio buffer are float or integer
inline HRESULT
SetShapeDmaFloatSamples
(
    _Inout_ SHAPE_DMA_CONTEXT* context,
    // Context to modify

    bool floatSamples
    // true if the samples in audio buffer are float, false if integer
)
{
    SHAPE_ASSERT(context != nullptr);
    context->floatConvert = floatSamples ? 1u : 0u;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the float sample flag 
// true if the samples are float, false if they are integer
inline bool
GetShapeDmaFloatSamples
(
    _In_ const SHAPE_DMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (context->floatConvert != 0);
}

//------------------------------------------------------------------------------
// Set the number of channels in the audio buffer
inline HRESULT
SetShapeDmaNumChannels
(
    _Inout_ SHAPE_DMA_CONTEXT* context,
    // Context to modify

    UINT32 numChannels
    // Number of channels in the audio buffer
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (numChannels < SHAPE_DMA_MIN_NUM_CHANNELS) || 
       (numChannels > SHAPE_DMA_MAX_NUM_CHANNELS))
    {
        return E_INVALIDARG;
    }
#endif

    context->numChannels = numChannels - 1;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the number of channels in the audio buffer
inline UINT32
GetShapeDmaNumChannels
(
    _In_ const SHAPE_DMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->numChannels + 1;
}

//------------------------------------------------------------------------------
// Sets the channel in the audio buffer to stream
inline HRESULT
SetShapeDmaChannel
(
    _Inout_ SHAPE_DMA_CONTEXT* context,
    // Context to modify
    
    UINT32 channel
    // Channel within audio buffer to stream (0 based)
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (channel >= SHAPE_DMA_MAX_NUM_CHANNELS))
    {
        return E_INVALIDARG;
    }
#endif

    context->channel = channel;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the DMA channel to read from the audio buffer (0 based)
inline UINT32
GetShapeDmaChannel
(
    _In_ const SHAPE_DMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->channel;
}

//------------------------------------------------------------------------------
// Gets the peak magnitude
inline float
GetShapeDmaPeakMagnitude
(
    _In_ const SHAPE_DMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->peakMag * -6.0f;
}

//------------------------------------------------------------------------------
// Gets the output mix buffer peak magnitude after filter output
inline float
GetShapeDmaMixBufferPeakMagnitude
(
    _In_ const SHAPE_DMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->mixBufPeakMag * -6.0f;
}

//------------------------------------------------------------------------------
// Increment the DMA read pointer and updates the full bit
inline void
IncrementShapeDmaReadPointer
(
    _Inout_ SHAPE_DMA_CONTEXT* context
    // Context to modify
)
{
    context->readPointer = (context->readPointer + 1) % (context->numFrames + 1);
    context->full = 0;
}

//------------------------------------------------------------------------------
// Increment the DMA write pointer and updates the full bit
inline void
IncrementShapeDmaWritePointer
(
    _Inout_ SHAPE_DMA_CONTEXT* context 
    // Context to modify
)
{
    context->writePointer = (context->writePointer + 1) % (context->numFrames + 1);
    context->full = (context->writePointer == context->readPointer) ? 1u : 0u;
}

//------------------------------------------------------------------------------
// Gets the DMA time stamp
inline UINT32
GetShapeDmaTimestamp
(
    _In_ const SHAPE_DMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->timestamp;
}

//------------------------------------------------------------------------------
// Sets the read/write pointers and full bit in a single atomic operation
inline HRESULT
SetShapeDmaReadWriteFull
(
    _Inout_ SHAPE_DMA_CONTEXT* context,
    // Context to modify

    SHAPE_DMA_READ_WRITE_FULL readWriteFull
    // 32bit value containing the read/write pointers and full bit
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if(context == nullptr)
    {
        return E_INVALIDARG;
    }
#endif

    *(SHAPE_DMA_READ_WRITE_FULL*)((UINT32*)context + 1) = readWriteFull;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets a 32 bit value that contains the read/write pointers and the full bit
// This atomic operations guarantees that the values are sync
inline SHAPE_DMA_READ_WRITE_FULL
GetShapeDmaReadWriteFull
(
    _In_ const SHAPE_DMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return *(const SHAPE_DMA_READ_WRITE_FULL*)((const UINT32*)context + 1);
}

//------------------------------------------------------------------------------
// Gets the number of frames available to read
inline UINT32
GetShapeDmaFramesAvailable
(
    _In_ const SHAPE_DMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);

    // Read the read/write pointers and full bit in one atomic operation
    SHAPE_DMA_READ_WRITE_FULL readWriteFull = GetShapeDmaReadWriteFull(context);

    if(readWriteFull.full)
    {
        return context->numFrames + 1;
    }
    else if(readWriteFull.readPointer > readWriteFull.writePointer)
    {
        return (context->numFrames + 1) - (readWriteFull.readPointer - readWriteFull.writePointer);
    }
    else if(readWriteFull.readPointer < readWriteFull.writePointer)
    {
        return readWriteFull.writePointer - readWriteFull.readPointer;
    }
    else
    {
        return 0;
    }
}

//------------------------------------------------------------------------------
// Gets the number of frames available to write
inline UINT32
GetShapeDmaFramesFree
(
    _In_ const SHAPE_DMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);

    // Read the read/write pointers and full bit in one atomic operation
    SHAPE_DMA_READ_WRITE_FULL readWriteFull = GetShapeDmaReadWriteFull(context);

    if(readWriteFull.full)
    {
        return 0;
    }
    else if(readWriteFull.readPointer > readWriteFull.writePointer)
    {
        return readWriteFull.readPointer - readWriteFull.writePointer;
    }
    else if(readWriteFull.readPointer < readWriteFull.writePointer)
    {
        return (context->numFrames + 1) - (readWriteFull.writePointer - readWriteFull.readPointer);
    }
    else
    {
        return context->numFrames + 1;
    }
}

#endif // #ifndef SHAPE_DMA_CONTEXT_H
