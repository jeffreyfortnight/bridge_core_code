/*++

Copyright (C) Microsoft Corporation.  All rights reserved.

Module Name:

    ShapeFiltVolContext.h

Abstract:

    SHAPE Filt/Vol context data types and utilities

--*/

#pragma once
#ifndef SHAPE_FILTVOL_CONTEXT_H
#define SHAPE_FILTVOL_CONTEXT_H

#include "ShapeContexts.h"

////////////////////////////////////////////////////////////////////////////////
// Flags used by the ACP command ACP_COMMAND_UPDATE_FILTVOL_CONTEXT
////////////////////////////////////////////////////////////////////////////////

static const UINT32 SHAPE_FILTVOL_UPDATE_GAIN           = 0x00000001;
static const UINT32 SHAPE_FILTVOL_UPDATE_GAIN_TARGET    = 0x00000002;
static const UINT32 SHAPE_FILTVOL_UPDATE_HEADROOM       = 0x00000004;
static const UINT32 SHAPE_FILTVOL_UPDATE_SVF_MODE       = 0x00000008;
static const UINT32 SHAPE_FILTVOL_UPDATE_Q_RECIP        = 0x00000010;
static const UINT32 SHAPE_FILTVOL_UPDATE_Q_RECIP_TARGET = 0x00000020;
static const UINT32 SHAPE_FILTVOL_UPDATE_FC             = 0x00000040;
static const UINT32 SHAPE_FILTVOL_UPDATE_FC_TARGET      = 0x00000080;
static const UINT32 SHAPE_FILTVOL_UPDATE_MASK           = 0x000000ff;

////////////////////////////////////////////////////////////////////////////////
// SHAPE Filt/Vol Context
////////////////////////////////////////////////////////////////////////////////

#pragma pack(push, 1)
struct SHAPE_FILTVOL_CONTEXT
{
    UINT32 timestamp        : 21; // R: Timestamp context was processed
    UINT32                  : 2;
    UINT32 internalSaturate : 1;  // R: 1 if SRC saturated, 0 otherwise
    UINT32 mixBufPeakMag    : 4;  // R: Peak Magnitude of output mix-buffer
    UINT32 peakMag          : 4;  // R: Peak Magnitude of output

    UINT32 delay1           : 30; // R: Delay element
    UINT32 headroom         : 2;  // W: SHAPE_FILTER_HEADROOM
                           
    UINT32 delay2           : 30; // R: Delay element
    UINT32 svfMode          : 2;  // W: SHAPE_FILTER_MODE
                           
    UINT32 gainTarget       : 16; // W: Gain target
    UINT32 gain             : 16; // R/W: Gain
                           
    UINT32 qRecip           : 24; // R/W: 1 / Q
    UINT32                  : 8;
                           
    UINT32 qRecipTarget     : 24; // W: 1 / Q target
    UINT32                  : 8;
                           
    UINT32 fc               : 24; // R/W: Frequency
    UINT32                  : 8;
                           
    UINT32 fcTarget         : 24; // W: Frequency target
    UINT32                  : 8;
};
#pragma pack(pop)

C_ASSERT(sizeof(SHAPE_FILTVOL_CONTEXT) == 32);

////////////////////////////////////////////////////////////////////////////////
// SHAPE Filt/Vol Constants
////////////////////////////////////////////////////////////////////////////////

static const float SHAPE_FILTVOL_MIN_FREQUENCY = 0.0f;
static const float SHAPE_FILTVOL_MAX_FREQUENCY = 7999.0f;
static const float SHAPE_FILTVOL_MIN_Q = 2.0f / 3.0f;
static const float SHAPE_FILTVOL_MAX_Q = (float)SHAPE_Q23;
static const float SHAPE_FILTVOL_MIN_GAIN = (float)(-(double)SHAPE_Q15 / (double)SHAPE_Q14);
static const float SHAPE_FILTVOL_MAX_GAIN = (float)((double)(SHAPE_Q15 - 1) / (double)SHAPE_Q14);

////////////////////////////////////////////////////////////////////////////////
// SHAPE Filt/Vol Enumerations
////////////////////////////////////////////////////////////////////////////////

enum SHAPE_FILTER_MODE
{
    SHAPE_FILTER_MODE_BYPASS,
    SHAPE_FILTER_MODE_LOWPASS,
    SHAPE_FILTER_MODE_BANDPASS,
    SHAPE_FILTER_MODE_HIGHPASS
};

enum SHAPE_FILTER_HEADROOM
{
    SHAPE_FILTER_HEADROOM_0_DB,
    SHAPE_FILTER_HEADROOM_6_DB,
    SHAPE_FILTER_HEADROOM_12_DB,
    SHAPE_FILTER_HEADROOM_18_DB
};

////////////////////////////////////////////////////////////////////////////////
// SHAPE Filt/Vol Utilities
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
// Sets the output gain for the Filt/Vol context
inline HRESULT
SetShapeFiltVolOutputGain
(
    _Inout_ SHAPE_FILTVOL_CONTEXT* context,
    // Context to modify
    
    float outputGain
    // Starting output gain [-2.0, 2.0)
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (outputGain < SHAPE_FILTVOL_MIN_GAIN) || 
       (outputGain > SHAPE_FILTVOL_MAX_GAIN))
    {
        return E_INVALIDARG;
    }
#endif

    context->gain = (UINT32)((INT32)(outputGain * SHAPE_Q14)) & 0xffff;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the output gain for the Filt/Vol context
// [-2.0, 2.00)
inline float
GetShapeFiltVolOutputGain
(
    _In_ const SHAPE_FILTVOL_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (float)((INT32)(context->gain << 16) >> 16) / SHAPE_Q14;
}

//------------------------------------------------------------------------------
// Sets the output gain target for the Filt/Vol context
inline HRESULT
SetShapeFiltVolOutputGainTarget
(
    _Inout_ SHAPE_FILTVOL_CONTEXT* context,
    // Context to modify 
    
    float outputGainTarget
    // Output gain target [-2.0, 2.00)
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (outputGainTarget < SHAPE_FILTVOL_MIN_GAIN) || 
       (outputGainTarget > SHAPE_FILTVOL_MAX_GAIN))
    {
        return E_INVALIDARG;
    }
#endif

    context->gainTarget = (UINT32)((INT32)(outputGainTarget * SHAPE_Q14)) & 0xffff;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the output gain target for the Filt/Vol context
// [-2.0, 2.00)
inline float
GetShapeFiltVolOutputGainTarget
(
    _In_ const SHAPE_FILTVOL_CONTEXT* context 
    // Context to query
    )
{
    SHAPE_ASSERT(context != nullptr);
    return (float)((INT32)(context->gainTarget << 16) >> 16) / SHAPE_Q14;
}

//------------------------------------------------------------------------------
// Sets the input headroom for the Filt/Vol context
inline HRESULT
SetShapeFiltVolInputHeadroom
(
    _Inout_ SHAPE_FILTVOL_CONTEXT* context,
    // Context to modify

    SHAPE_FILTER_HEADROOM inputHeadroom
    // Headroom (amount to attenuate input)
)
{
    SHAPE_ASSERT(context != nullptr);
    context->headroom = (UINT32)inputHeadroom;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the input headroom for the Filt/Vol context
inline SHAPE_FILTER_HEADROOM
GetShapeFiltVolInputHeadroom
(
    _In_ const SHAPE_FILTVOL_CONTEXT* context 
    // Context to query
    )
{
    SHAPE_ASSERT(context != nullptr);
    return (SHAPE_FILTER_HEADROOM)context->headroom;
}

//------------------------------------------------------------------------------
// Sets the filter mode for the Filt/Vol context
inline HRESULT
SetShapeFiltVolMode
(
    _Inout_ SHAPE_FILTVOL_CONTEXT* context,
    // Context to modify

    SHAPE_FILTER_MODE ShapeFilterMode
    // Filter mode
)
{
    SHAPE_ASSERT(context != nullptr);
    context->svfMode = (UINT32)ShapeFilterMode;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the filter mode for the Filt/Vol context
inline SHAPE_FILTER_MODE
GetShapeFiltVolMode
(
    _In_ const SHAPE_FILTVOL_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (SHAPE_FILTER_MODE)context->svfMode;
}

//------------------------------------------------------------------------------
// Sets the frequency for the Filt/Vol context
inline HRESULT
SetShapeFiltVolFrequency
(
    _Inout_ SHAPE_FILTVOL_CONTEXT* context,
    // Context to modify 

    float frequency
    // Starting frequency [0, 8000] Hz
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (frequency < SHAPE_FILTVOL_MIN_FREQUENCY) || 
       (frequency > SHAPE_FILTVOL_MAX_FREQUENCY))
    {
        return E_INVALIDARG;
    }
#endif

    context->fc = (UINT32)((INT32)(2.0f * (float)sin(M_PI * frequency / SHAPE_SAMPLE_RATE) * SHAPE_Q24));
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the frequency for the Filt/Vol context
inline float
GetShapeFiltVolFrequency
(
    _In_ const SHAPE_FILTVOL_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (float)(asin(((double)context->fc / (double)SHAPE_Q24) / 2.0) * SHAPE_SAMPLE_RATE / M_PI);
}

//------------------------------------------------------------------------------
// Sets the frequency target for the Filt/Vol context
inline HRESULT
SetShapeFiltVolFrequencyTarget
(
    _Inout_ SHAPE_FILTVOL_CONTEXT* context,
    // Context to modify 

    float frequencyTarget
    // Frequency target [0, 8000]
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (frequencyTarget < SHAPE_FILTVOL_MIN_FREQUENCY) || 
       (frequencyTarget > SHAPE_FILTVOL_MAX_FREQUENCY))
    {
        return E_INVALIDARG;
    }
#endif

    context->fcTarget = (UINT32)((INT32)(2.0f * (float)sin(M_PI * frequencyTarget / SHAPE_SAMPLE_RATE) * SHAPE_Q24));
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the frequency target for the Filt/Vol context
inline float
GetShapeFiltVolFrequencyTarget
(
    _In_ const SHAPE_FILTVOL_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (float)(asin(((double)context->fcTarget / (double)SHAPE_Q24) / 2.0) * SHAPE_SAMPLE_RATE / M_PI);
}

//------------------------------------------------------------------------------
// Sets the Q for the Filt/Vol context
inline HRESULT
SetShapeFiltVolQ
(
    _Inout_ SHAPE_FILTVOL_CONTEXT* context,
    // Context to modify 

    float q
    // Starting bandwidth
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (q < SHAPE_FILTVOL_MIN_Q) || 
       (q > SHAPE_FILTVOL_MAX_Q))
    {
        return E_INVALIDARG;
    }
#endif

    context->qRecip = (UINT32)((INT32)((1.0f / q) * SHAPE_Q23));
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the Q for the Filt/Vol context
inline float
GetShapeFiltVolQ
(
    _In_ const SHAPE_FILTVOL_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (float)(1.0 / ((double)context->qRecip / (double)SHAPE_Q23));
}

//------------------------------------------------------------------------------
// Sets the Q target for the Filt/Vol context
inline HRESULT
SetShapeFiltVolQTarget
(
    _Inout_ SHAPE_FILTVOL_CONTEXT* context,
    // Context to modify

    float qTarget
    // Bandwidth target
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (qTarget < SHAPE_FILTVOL_MIN_Q) || 
       (qTarget > SHAPE_FILTVOL_MAX_Q))
    {
        return E_INVALIDARG;
    }
#endif

    context->qRecipTarget = (UINT32)((INT32)((1.0f / qTarget) * SHAPE_Q23));
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the Q target for the Filt/Vol context
//------------------------------------------------------------------------------
inline float
GetShapeFiltVolQTarget
(
    _In_ const SHAPE_FILTVOL_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (float)(1.0 / ((double)context->qRecipTarget / (double)SHAPE_Q23));
}

//------------------------------------------------------------------------------
// Gets the filter delay element 1
inline float
GetShapeFiltVolDelay1
(
    _In_ const SHAPE_FILTVOL_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (float)((double)((INT32)(context->delay1 << 2) >> 2) / (double)SHAPE_Q28);
}

//------------------------------------------------------------------------------
// Gets the filter delay elemant 2
inline float
GetShapeFiltVolDelay2
(
    _In_ const SHAPE_FILTVOL_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (float)((double)((INT32)(context->delay2 << 2) >> 2) / (double)SHAPE_Q28);
}

//------------------------------------------------------------------------------
// Gets the internal saturate flag
inline bool
GetShapeFiltVolInternalSaturate
(
    _In_ const SHAPE_FILTVOL_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (context->internalSaturate != 0);
}

//------------------------------------------------------------------------------
// Gets the timestamp the context was processed
inline UINT32
GetShapeFiltVolTimestamp
(
    _In_ const SHAPE_FILTVOL_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->timestamp;
}

//------------------------------------------------------------------------------
// Gets the peak magnitude in dB
inline float
GetShapeFiltVolPeakMagnitude
(
    _In_ const SHAPE_FILTVOL_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->peakMag * -6.0f;
}

//------------------------------------------------------------------------------
// Gets the output mix buffer peak magnitude after filter output in dB
inline float
GetShapeFiltVolMixBufferPeakMagnitude
(
    _In_ const SHAPE_FILTVOL_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->mixBufPeakMag * -6.0f;
}

#endif // #ifndef SHAPE_FILTVOL_CONTEXT_H
