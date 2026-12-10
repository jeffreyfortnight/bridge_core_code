/*++

Copyright (C) Microsoft Corporation.  All rights reserved.

Module Name:

    ShapeSrcContext.h

Abstract:

    SHAPE SRC context data types and utilities

--*/

#pragma once
#ifndef SHAPE_SRC_CONTEXT_H
#define SHAPE_SRC_CONTEXT_H

#include "ShapeContexts.h"

////////////////////////////////////////////////////////////////////////////////
// Flags used by the ACP command ACP_COMMAND_UPDATE_SRC_CONTEXT
////////////////////////////////////////////////////////////////////////////////

static const UINT32 SHAPE_SRC_UPDATE_BLOCKS_TO_SKIP            = 0x00000001; 
static const UINT32 SHAPE_SRC_UPDATE_SAMPLING_INCREMENT        = 0x00000002;
static const UINT32 SHAPE_SRC_UPDATE_SAMPLING_INCREMENT_TARGET = 0x00000004;
static const UINT32 SHAPE_SRC_UPDATE_CMD                       = 0x00000008;
static const UINT32 SHAPE_SRC_UPDATE_MASK                      = 0x0000000f;

////////////////////////////////////////////////////////////////////////////////
// SHAPE SRC Context
////////////////////////////////////////////////////////////////////////////////

#pragma pack(push, 1)
struct SHAPE_SRC_CONTEXT
{
    UINT32 timestamp               : 21; // R: Timestamp context was processed
    UINT32 blocksToSkip            : 2;  // W: Number of XMA blocks to skip when starting
    UINT32 internalSaturate        : 1;  // R: 1 if SRC saturated, 0 otherwise
    UINT32 mixBufPeakMag           : 4;  // R: Peak Magnitude of left/mono output mixbuffer
    UINT32 peakMag                 : 4;  // R: Peak Magnitude of left/mono channel

    UINT32 samplingIncrement       : 21; // R/W: Start value of sampling increment
    UINT32                         : 1;     
    UINT32 cmd                     : 2;  // R/W: SHAPE_SRC_COMMAND_TYPE
    UINT32 mixBufPeakMag2          : 4;  // R: Peak Magnitude of right output mixbuffer
    UINT32 peakMag2                : 4;  // R: Peak Magnitude of right channel
                                        
    UINT32 sampleCount             : 32; // R: Number of audio samples of audio data processed since voice playback started
                                        
    UINT32 samplePointer           : 25; // R/W: Current pointer to XMA/PCM input sample for SRC
    UINT32                         : 7;

    UINT32 samplingIncrementTarget : 21; // R/W: Target or end value of sampling increment 
    UINT32                         : 11;

    UINT32 reserved[3];
};
#pragma pack(pop)

C_ASSERT(sizeof(SHAPE_SRC_CONTEXT) == 32);

////////////////////////////////////////////////////////////////////////////////
// SHAPE SRC Constants
////////////////////////////////////////////////////////////////////////////////

static const float SHAPE_SRC_MIN_PITCH = 1.0f / 16.0f;
static const float SHAPE_SRC_MAX_PITCH = 3.99f;
static const UINT32 SHAPE_SRC_MAX_BLOCKS_TO_SKIP = 3;

////////////////////////////////////////////////////////////////////////////////
// SHAPE SRC Enumerations
////////////////////////////////////////////////////////////////////////////////

enum SHAPE_SRC_COMMAND_TYPE
{
    SHAPE_SRC_COMMAND_TYPE_STOP_IMMEDIATE,
    // The SRC stops sending processed input samples to the Mix Buffer and 
    // just outputs zeros. It stops reading source data.  

    SHAPE_SRC_COMMAND_TYPE_START,
    // The SRC will play the data from Buffer Start, looping as necessary.  
    // It will continue to loop until told to stop.  
    // If looping is not set (see Loop End definitions for when looping is set or not), 
    // it will try to play from the beginning of the buffer to the end of the buffer, 
    // ignoring the loop end points.  
    // In the event the end of the buffer is reached prior to the end of the audio frame, 
    // the SRC will output 0s for the remainder of the audio frame and the SRC will 
    // transition to STOP_IMMEDIATE mode for the next audio frame.

    SHAPE_SRC_COMMAND_TYPE_STOP_END
    // The SRC reads data from the buffer from its current point.  
    // Upon reaching the loop point, it will continue to play until the end of the buffer.  
    // Once the end of the buffer is reached, it will output 0s if needed to 
    // finish out the current audio frame. The SRC will then transition to the 
    // STOP_IMMEDIATE mode for the next audio frame. This means that hardware 
    // sets the command field to STOP_IMMEDIATE before writing the SRC context 
    // back to main memory once it has completed the current context.  
    // Note there is a special case when an SRC context finishes right before 
    // the loop end. If the ReadPtr finishes less than 8 samples before loop
    // end then the SRC used some of the samples from the loop start for the final 
    // output samples of that context. Therefore if by the next time the context 
    // is called SW has changed the context CMD to STOP_END, the SRC must do one
    // more round of the loop even though the ReadPtr is positioned before the loop end.
    // This is because it will have already started to use samples from the loop start.

};

////////////////////////////////////////////////////////////////////////////////
// SHAPE SRC Utilities
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
// Converts a floating point pitch value to a SRC sampling increment 
// without error checking
inline UINT32 
PitchToShapeSrcSamplingIncrement
(
    float val
    // Pitch value to convert
)
{
    return (UINT32)((double)SHAPE_Q18 * (double)val);
}

//------------------------------------------------------------------------------
// Converts a SRC sampling increment value to a float pitch value
// without error checking
inline float 
ShapeSrcSamplingIncrementToPitch
(
    UINT32 val
    // SRC sampling increment
) 
{ 
    return (float)((double)val / (double)SHAPE_Q18); 
}

//------------------------------------------------------------------------------
// Sets the SRC command
inline HRESULT
SetShapeSrcCommand
(
    _Inout_ SHAPE_SRC_CONTEXT* context,
    // Context to modify

    SHAPE_SRC_COMMAND_TYPE command     
    // SRC command type
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if(context == nullptr)
    {
        return E_INVALIDARG;
    }
#endif

    context->cmd = command;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the SRC command
inline SHAPE_SRC_COMMAND_TYPE
GetShapeSrcCommandType
(
    _In_ const SHAPE_SRC_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (SHAPE_SRC_COMMAND_TYPE)context->cmd;
}

//------------------------------------------------------------------------------
// Sets the number of XMA blocks to skip when (used for XMA startup)
inline HRESULT
SetShapeSrcXmaBlocksToSkip
(
    _Inout_ SHAPE_SRC_CONTEXT* context,            
    // Context to modify

    UINT32 xmaBlocksToSkip     
    // How many XMA blocks to skip (primarily used to skip initial 384 garbage samples)
    // [0, SHAPE_SRC_MAX_BLOCKS_TO_SKIP]
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (xmaBlocksToSkip > SHAPE_SRC_MAX_BLOCKS_TO_SKIP))
    {
        return E_INVALIDARG;
    }
#endif

    context->blocksToSkip = xmaBlocksToSkip;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the number of XMA blocks to skip when (used for XMA startup)
inline UINT32
GetShapeSrcXmaBlocksToSkip
(
    _In_ const SHAPE_SRC_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->blocksToSkip;
}

//------------------------------------------------------------------------------
// Sets the SRC pitch
inline HRESULT
SetShapeSrcPitch
(
    _Inout_ SHAPE_SRC_CONTEXT* context,
    // Context to modify
 
    float pitch
    // Pitch [SHAPE_SRC_MIN_PITCH, SHAPE_SRC_MAX_PITCH]
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (pitch < SHAPE_SRC_MIN_PITCH) || 
       (pitch > SHAPE_SRC_MAX_PITCH))
    {
        return E_INVALIDARG;
    }
#endif

    context->samplingIncrement = PitchToShapeSrcSamplingIncrement(pitch);
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the SRC pitch
inline float
GetShapeSrcPitch
(
    _In_ const SHAPE_SRC_CONTEXT* context 
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return ShapeSrcSamplingIncrementToPitch(context->samplingIncrement);
}

//------------------------------------------------------------------------------
// Sets the SRC pitch target
inline HRESULT
SetShapeSrcPitchTarget
(
    _Inout_ SHAPE_SRC_CONTEXT* context,
    // Context to modify

    float pitchTarget
    // Pitch target [SHAPE_SRC_MIN_PITCH, SHAPE_SRC_MAX_PITCH]
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (pitchTarget < SHAPE_SRC_MIN_PITCH) || 
       (pitchTarget > SHAPE_SRC_MAX_PITCH))
    {
        return E_INVALIDARG;
    }
#endif

    context->samplingIncrementTarget = PitchToShapeSrcSamplingIncrement(pitchTarget);
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the SRC pitch target
inline float
GetShapeSrcPitchTarget
(
    _In_ const SHAPE_SRC_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return ShapeSrcSamplingIncrementToPitch(context->samplingIncrementTarget);
}

//------------------------------------------------------------------------------
// Gets the SRC sample count
inline UINT32
GetShapeSrcSampleCount
(
    _In_ const SHAPE_SRC_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->sampleCount;
}

//------------------------------------------------------------------------------
// Gets the SRC sample pointer
inline UINT32
GetShapeSrcSamplePointer
(
    _In_ const SHAPE_SRC_CONTEXT* context   
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->samplePointer;
}

//------------------------------------------------------------------------------
// Gets the SRC time stamp
inline UINT32
GetShapeSrcTimestamp
(
    const SHAPE_SRC_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->timestamp;
}

//------------------------------------------------------------------------------
// Gets the SRC internal saturate flag
// true == internal saturation, false == no saturation
inline bool
GetShapeSrcInternalSaturate
(
    _In_ const SHAPE_SRC_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->internalSaturate != 0;
}

//------------------------------------------------------------------------------
// Gets the SRC peak magnitude for the left / mono channel
inline float
GetShapeSrcPeakMagnitude0
(
    _In_ const SHAPE_SRC_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->peakMag * -6.0f;
}

//------------------------------------------------------------------------------
// Gets the SRC peak magnitude for the right / second channel
inline float
GetShapeSrcPeakMagnitude1
(
    _In_ const SHAPE_SRC_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->peakMag2 * -6.0f;
}

//------------------------------------------------------------------------------
// Gets the SRC mix buffer peak magnitude for the left / mono channel
inline float
GetShapeSrcMixBufferPeakMagnitude0
(
    const SHAPE_SRC_CONTEXT* context   
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->mixBufPeakMag * -6.0f;
}

//------------------------------------------------------------------------------
// Gets the SRC mix buffer peak magnitude for the right / second channel
inline float
GetShapeSrcMixBufferPeakMagnitude1
(
    _In_ const SHAPE_SRC_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->mixBufPeakMag2 * -6.0f;
}

#endif // #ifndef SHAPE_SRC_CONTEXT_H
