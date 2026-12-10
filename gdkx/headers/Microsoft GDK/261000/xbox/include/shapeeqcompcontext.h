/*++

Copyright (C) Microsoft Corporation.  All rights reserved.

Module Name:

    ShapeEqCompContext.h

Abstract:

    SHAPE EQ/Comp context data types and utilities

--*/

#pragma once
#ifndef SHAPE_EQCOMP_CONTEXT_H
#define SHAPE_EQCOMP_CONTEXT_H

#include "ShapeContexts.h"

////////////////////////////////////////////////////////////////////////////////
// Flags used by the ACP command ACP_COMMAND_UPDATE_EQCOMP_CONTEXT
////////////////////////////////////////////////////////////////////////////////

static const UINT32 SHAPE_EQCOMP_UPDATE_EQA_COEFFICIENTS        = 0x00000001;
static const UINT32 SHAPE_EQCOMP_UPDATE_EQB_COEFFICIENTS        = 0x00000002;
static const UINT32 SHAPE_EQCOMP_UPDATE_EQC_COEFFICIENTS        = 0x00000004;
static const UINT32 SHAPE_EQCOMP_UPDATE_EQA_COEFFICIENTS_TARGET = 0x00000008;
static const UINT32 SHAPE_EQCOMP_UPDATE_EQB_COEFFICIENTS_TARGET = 0x00000010;
static const UINT32 SHAPE_EQCOMP_UPDATE_EQC_COEFFICIENTS_TARGET = 0x00000020;
static const UINT32 SHAPE_EQCOMP_UPDATE_COMP_ATTACK             = 0x00000040;
static const UINT32 SHAPE_EQCOMP_UPDATE_COMP_RELEASE            = 0x00000080;
static const UINT32 SHAPE_EQCOMP_UPDATE_COMP_THRESHOLD          = 0x00000100;
static const UINT32 SHAPE_EQCOMP_UPDATE_COMP_ONE_OVER_RATIO     = 0x00000200;
static const UINT32 SHAPE_EQCOMP_UPDATE_COMP_GAIN               = 0x00000400;
static const UINT32 SHAPE_EQCOMP_UPDATE_COMP_GAIN_TARGET        = 0x00000800;
static const UINT32 SHAPE_EQCOMP_UPDATE_COMP_ENABLE             = 0x00001000;
static const UINT32 SHAPE_EQCOMP_UPDATE_COMP_LOG_GAIN           = 0x00002000;
static const UINT32 SHAPE_EQCOMP_UPDATE_COMP_EXPAND             = 0x00004000;
static const UINT32 SHAPE_EQCOMP_UPDATE_COMP_SIDECHAIN_MODE     = 0x00008000;
static const UINT32 SHAPE_EQCOMP_UPDATE_COMP_MODE               = 0x00010000;
static const UINT32 SHAPE_EQCOMP_UPDATE_MASK                    = 0x0001ffff;

////////////////////////////////////////////////////////////////////////////////
// SHAPE EQ/Comp Context
////////////////////////////////////////////////////////////////////////////////

#pragma pack(push, 1)
struct SHAPE_EQCOMP_CONTEXT
{
    UINT32 timestamp         : 21; // R: Timestamp context was processed
    UINT32                   : 2;
    UINT32 internalSaturate  : 1;  // R: 1 if EQ/Comp saturated, 0 otherwise  
    UINT32 mixBufPeakMag     : 4;  // R: Peak Magnitude of output mix-buffer
    UINT32 peakMag           : 4;  // R: Peak Magnitude of output  

    UINT32 eqAB0             : 24; // R/W: EQ A b0 coefficient  
    UINT32 eqAB1_L           : 8;  // R/W: EQ A b1 coefficient (low 8 bits)

    UINT32 eqAB1_H           : 16; // R/W: EQ A b1 coefficient (high 16 bits) 
    UINT32 eqAB2_L           : 16; // R/W: EQ A b2 coefficient (low 16 bits)

    UINT32 eqAB2_H           : 8;  // R/W: EQ A b2 coefficient (high 8 bits)
    UINT32 eqAA1             : 24; // R/W: EQ A a1 coefficient  

    UINT32 eqAA2             : 24; // R/W: EQ A a2 coefficient  
    UINT32 eqBB0_L           : 8;  // R/W: EQ B b0 coefficient (low 8 bits)

    UINT32 eqBB0_H           : 16; // R/W: EQ B b0 coefficient (high 16 bits)
    UINT32 eqBB1_L           : 16; // R/W: EQ B b1 coefficient (low 16 bits)

    UINT32 eqBB1_H           : 8;  // R/W: EQ B b1 coefficient (high 8 bits)
    UINT32 eqBB2             : 24; // R/W: EQ B b2 coefficient  
                                     
    UINT32 eqBA1             : 24; // R/W: EQ B a1 coefficient  
    UINT32 eqBA2_L           : 8;  // R/W: EQ B a2 coefficient (low 8 bits)

    UINT32 eqBA2_H           : 16; // R/W: EQ B a2 coefficient (high 16 bits)
    UINT32 eqCB0_L           : 16; // R/W: EQ C b0 coefficient (low 16 bits)

    UINT32 eqCB0_H           : 8;  // R/W: EQ C b0 coefficient (high 8 bits)
    UINT32 eqCB1             : 24; // R/W: EQ C b1 coefficient  

    UINT32 eqCB2             : 24; // R/W: EQ C b2 coefficient  
    UINT32 eqCA1_L           : 8;  // R/W: EQ C a1 coefficient (low 8 bits)

    UINT32 eqCA1_H           : 16; // R/W: EQ C a1 coefficient (high 16 bits)
    UINT32 eqCA2_L           : 16; // R/W: EQ C a2 coefficient (low 16 bits)

    UINT32 eqCA2_H           : 8;  // R/W: EQ C a2 coefficient (high 8 bits)
    UINT32                   : 24;

    UINT32 eqAInputDelay0    : 24; // R: Delay Element 
    UINT32                   : 8;

    UINT32 eqAInputDelay1    : 24; // R: Delay Element 
    UINT32                   : 8;

    UINT32 eqDelayElements2;       // R: Delay Element
    
    UINT32 eqDelayElements3;       // R: Delay Element
    
    UINT32 eqDelayElements4;       // R: Delay Element
    
    UINT32 eqDelayElements5;       // R: Delay Element
    
    UINT32 eqDelayElements6;       // R: Delay Element
    
    UINT32 eqDelayElements7;       // R: Delay Element

    UINT32 compInputLevel;         // R: Input level

    UINT32 compGainReduction : 24; // R: Gain reduction
    UINT32                   : 8;

    UINT32 compGain          : 16; // R/W: Gain 
    UINT32                   : 16;

    UINT32 eqAB0Target       : 24; // R/W: EQ A b0 coefficient target  
    UINT32 eqAB1Target_L     : 8;  // R/W: EQ A b1 coefficient target (low 8 bits)

    UINT32 eqAB1Target_H     : 16; // R/W: EQ A b1 coefficient target (high 16 bits)  
    UINT32 eqAB2Target_L     : 16; // R/W: EQ A b2 coefficient target (low 16 bits)

    UINT32 eqAB2Target_H     : 8;  // R/W: EQ A b2 coefficient target (high 8 bits)
    UINT32 eqAA1Target       : 24; // R/W: EQ A a1 coefficient target  

    UINT32 eqAA2Target       : 24; // R/W: EQ A a2 coefficient target  
    UINT32 eqBB0Target_L     : 8;  // R/W: EQ B b0 coefficient target (low 8 bits)

    UINT32 eqBB0Target_H     : 16; // R/W: EQ B b0 coefficient target (high 16 bits)
    UINT32 eqBB1Target_L     : 16; // R/W: EQ B b1 coefficient target (low 16 bits)

    UINT32 eqBB1Target_H     : 8;  // R/W: EQ B b1 coefficient target (high 8 bits)
    UINT32 eqBB2Target       : 24; // R/W: EQ B b2 coefficient target  
                                    
    UINT32 eqBA1Target       : 24; // R/W: EQ B a1 coefficient target  
    UINT32 eqBA2Target_L     : 8;  // R/W: EQ B a2 coefficient target (low 8 bits)

    UINT32 eqBA2Target_H     : 16; // R/W: EQ B a2 coefficient target (high 16 bits)
    UINT32 eqCB0Target_L     : 16; // R/W: EQ C b0 coefficient target (low 16 bits)

    UINT32 eqCB0Target_H     : 8;  // R/W: EQ C b0 coefficient target (high 8 bits)
    UINT32 eqCB1Target       : 24; // R/W: EQ C b1 coefficient target  

    UINT32 eqCB2Target       : 24; // R/W: EQ C b2 coefficient target  
    UINT32 eqCA1Target_L     : 8;  // R/W: EQ C a1 coefficient target (low 8 bits)

    UINT32 eqCA1Target_H     : 16; // R/W: EQ C a1 coefficient target (high 16 bits)
    UINT32 eqCA2Target_L     : 16; // R/W: EQ C a2 coefficient target (low 16 bits)

    UINT32 eqCA2Target_H     : 8;  // R/W: EQ C a2 coefficient target (high 8 bits)
    UINT32                   : 24;

    UINT32 compRelease       : 24; // W: Release 
    UINT32                   : 2;
    UINT32 compExpand        : 1;  // W: SHAPE_EQCOMP_EXPAND_MODE
    UINT32 compLogGain       : 1;  // W: SHAPE_EQCOMP_LOG_GAIN 
    UINT32 compSidechainMode : 2;  // W: SHAPE_EQCOMP_SIDECHAIN_MODE
    UINT32 compMode          : 1;  // W: SHAPE_EQCOMP_COMPRESSOR_MODE  
    UINT32 compEnable        : 1;  // W: 1 enabled, 0 disabled 

    UINT32 compThreshold     : 24; // W: Threshold
    UINT32                   : 8;

    UINT32 compAttack        : 24; // W: Attack 
    UINT32                   : 8;

    UINT32 compOneOverRatio  : 16; // W: 1 / ratio
    UINT32 compGainTarget    : 16; // W: Gain target
};
#pragma pack(pop)

C_ASSERT(sizeof(SHAPE_EQCOMP_CONTEXT) == 160);

////////////////////////////////////////////////////////////////////////////////
// SHAPE EQ/Comp Constants
////////////////////////////////////////////////////////////////////////////////

static const float SHAPE_EQCOMP_MIN_GAIN = 0.0f;
static const float SHAPE_EQCOMP_MAX_GAIN = (float)(65535.0 / (double)SHAPE_Q13);
static const float SHAPE_EQCOMP_MIN_RATIO = 1.0f;
static const float SHAPE_EQCOMP_MAX_RATIO = (float)SHAPE_Q15;
static const float SHAPE_EQCOMP_MIN_THRESHOLD = 0.0f;
static const float SHAPE_EQCOMP_MAX_THRESHOLD = 1.0f;
static const float SHAPE_EQCOMP_MIN_ATTACK = (float)(1.0 / (double)SHAPE_Q23);
static const float SHAPE_EQCOMP_MAX_ATTACK = 1.0f;
static const float SHAPE_EQCOMP_MIN_RELEASE = (float)(1.0 / (double)SHAPE_Q23);
static const float SHAPE_EQCOMP_MAX_RELEASE = 1.0f;
static const INT32 SHAPE_EQCOMP_MIN_COEFFICIENT = -(INT32)SHAPE_Q23;
static const INT32 SHAPE_EQCOMP_MAX_COEFFICIENT = (INT32)SHAPE_Q23 - 1;
static const float SHAPE_EQCOMP_MIN_FLOAT_COEFFICIENT = -(float)((double)(SHAPE_EQCOMP_MIN_COEFFICIENT) / (double)SHAPE_Q20);
static const float SHAPE_EQCOMP_MAX_FLOAT_COEFFICIENT = (float)((double)(SHAPE_EQCOMP_MAX_COEFFICIENT) / (double)SHAPE_Q20);

////////////////////////////////////////////////////////////////////////////////
// SHAPE EQ/Comp Enumerations
////////////////////////////////////////////////////////////////////////////////

enum SHAPE_EQCOMP_FILTER_INDEX
{
    SHAPE_EQCOMP_FILTER_INDEX_A,   // First
    SHAPE_EQCOMP_FILTER_INDEX_B,   // Second
    SHAPE_EQCOMP_FILTER_INDEX_C    // Third
};

enum SHAPE_EQCOMP_SIDECHAIN_MODE
{
    SHAPE_EQCOMP_SIDECHAIN_MODE_NORMAL,
    //
    //                 Side-chain
    //                 +--------+
    //                 |        V
    // Input ---> EQ --+--> Compressor ---> Output

    SHAPE_EQCOMP_SIDECHAIN_MODE_INTERNAL,
    //
    //          EQ -------+  
    //          ^         |
    //          |         V
    // Input ---+---> Compressor ---> Output

    SHAPE_EQCOMP_SIDECHAIN_MODE_EXTERNAL
    //
    // Side-chain ------------+
    //                        V
    // Input ---> EQ ---> Compressor ---> Output

};

enum SHAPE_EQCOMP_COMPRESSOR_MODE
{
    SHAPE_EQCOMP_COMPRESSOR_MODE_PEAK,              // Peak
    SHAPE_EQCOMP_COMPRESSOR_MODE_RUNNING_AVERAGE    // Running average
};

enum SHAPE_EQCOMP_EXPAND_MODE
{
    SHAPE_EQCOMP_EXPAND_MODE_COMPRESSOR,    // Compression
    SHAPE_EQCOMP_EXPAND_MODE_EXPANDER       // Expansion
};

enum SHAPE_EQCOMP_LOG_GAIN
{
    SHAPE_EQCOMP_LOG_GAIN_NORMAL,   // Normal
    SHAPE_EQCOMP_LOG_GAIN_LOG       // Log gain
};

////////////////////////////////////////////////////////////////////////////////
// SHAPE EQ/Comp Utilities
////////////////////////////////////////////////////////////////////////////////

inline INT32 ShapeSignedFromU24(UINT32 u24) { return (INT32)(u24 << 8) >> 8; }
inline INT32 ShapeSignedFromU8_16(UINT32 highU8, UINT32 lowU16) { return ShapeSignedFromU24(highU8 << 16 | lowU16); }
inline INT32 ShapeSignedFromU16_8(UINT32 highU16, UINT32 lowU8) { return ShapeSignedFromU24(highU16 << 8 | lowU8); }
inline UINT32 ShapeSignedToU24(INT32 value) { return (UINT32)value & 0xffffff; }
inline UINT32 ShapeSignedToLowU8(INT32 value) { return (UINT32)value & 0xff; }
inline UINT32 ShapeSignedToLowU16(INT32 value) { return (UINT32)value & 0xffff; }
inline UINT32 ShapeSignedToHighU8(INT32 value) { return (UINT32)(value >> 16) & 0xff; }
inline UINT32 ShapeSignedToHighU16(INT32 value) { return (UINT32)(value >> 8) & 0xffff; }
inline UINT32 ShapeSignedToU16(INT32 value) { return (UINT32)value & 0xffff; };
inline UINT32 ShapeUnsignedToU24(UINT32 value) { return value & 0xffffff; }
inline UINT32 ShapeUnsignedToU16(UINT32 value) { return value & 0xffff; }

//------------------------------------------------------------------------------
// Sets the raw filter coefficients
inline HRESULT 
SetShapeEqCompRawFilterCoefficients
(
    _Inout_ SHAPE_EQCOMP_CONTEXT* context, 
    // Context to modify

    SHAPE_EQCOMP_FILTER_INDEX filterIndex, 
    // Filter index

    INT32 a1, 
    // Coefficient a1

    INT32 a2, 
    // Coefficient a2

    INT32 b0, 
    // Coefficient b0

    INT32 b1, 
    // Coefficient b1

    INT32 b2
    // Coefficient b2
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (a1 < SHAPE_EQCOMP_MIN_COEFFICIENT) || (a1 > SHAPE_EQCOMP_MAX_COEFFICIENT) ||
       (a2 < SHAPE_EQCOMP_MIN_COEFFICIENT) || (a2 > SHAPE_EQCOMP_MAX_COEFFICIENT) ||
       (b0 < SHAPE_EQCOMP_MIN_COEFFICIENT) || (b0 > SHAPE_EQCOMP_MAX_COEFFICIENT) ||
       (b1 < SHAPE_EQCOMP_MIN_COEFFICIENT) || (b1 > SHAPE_EQCOMP_MAX_COEFFICIENT) ||
       (b2 < SHAPE_EQCOMP_MIN_COEFFICIENT) || (b2 > SHAPE_EQCOMP_MAX_COEFFICIENT))
    {
        return E_INVALIDARG;
    }
#endif

    switch (filterIndex) 
    {
        case SHAPE_EQCOMP_FILTER_INDEX_A:
            context->eqAA1   = ShapeSignedToU24(a1);
            context->eqAA2   = ShapeSignedToU24(a2);
            context->eqAB0   = ShapeSignedToU24(b0);
            context->eqAB1_L = ShapeSignedToLowU8(b1);
            context->eqAB1_H = ShapeSignedToHighU16(b1);
            context->eqAB2_L = ShapeSignedToLowU16(b2);
            context->eqAB2_H = ShapeSignedToHighU8(b2);
            break;

        case SHAPE_EQCOMP_FILTER_INDEX_B:
            context->eqBA1   = ShapeSignedToU24(a1);
            context->eqBA2_L = ShapeSignedToLowU8(a2);
            context->eqBA2_H = ShapeSignedToHighU16(a2);
            context->eqBB0_L = ShapeSignedToLowU8(b0);
            context->eqBB0_H = ShapeSignedToHighU16(b0);
            context->eqBB1_L = ShapeSignedToLowU16(b1);
            context->eqBB1_H = ShapeSignedToHighU8(b1);
            context->eqBB2   = ShapeSignedToU24(b2);
            break;

        case SHAPE_EQCOMP_FILTER_INDEX_C:
            context->eqCA1_L = ShapeSignedToLowU8(a1);
            context->eqCA1_H = ShapeSignedToHighU16(a1);
            context->eqCA2_L = ShapeSignedToLowU16(a2);
            context->eqCA2_H = ShapeSignedToHighU8(a2);
            context->eqCB0_L = ShapeSignedToLowU16(b0);
            context->eqCB0_H = ShapeSignedToHighU8(b0);
            context->eqCB1   = ShapeSignedToU24(b1);
            context->eqCB2   = ShapeSignedToU24(b2);
            break;

        default:
            return E_INVALIDARG;    
    }

    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the raw filter coefficients
inline HRESULT
GetShapeEqCompRawFilterCoefficients
(
    _In_ const SHAPE_EQCOMP_CONTEXT* context, 
    // Context to query

    SHAPE_EQCOMP_FILTER_INDEX filterIndex, 
    // Filter index

    _Out_ INT32* a1, 
    // Coefficient a1

    _Out_ INT32* a2, 
    // Coefficient a2

    _Out_ INT32* b0, 
    // Coefficient b0

    _Out_ INT32* b1, 
    // Coefficient b1

    _Out_ INT32* b2
    // Coefficient b2
    )
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) || (a1 == nullptr) || (a2 == nullptr) || (b0 == nullptr) || (b1 == nullptr) || (b2 == nullptr))
    {
        return E_INVALIDARG;
    }
#endif

    switch (filterIndex) 
    {
        case SHAPE_EQCOMP_FILTER_INDEX_A:
            *a1 = ShapeSignedFromU24(context->eqAA1);
            *a2 = ShapeSignedFromU24(context->eqAA2);
            *b0 = ShapeSignedFromU24(context->eqAB0);
            *b1 = ShapeSignedFromU16_8(context->eqAB1_H, context->eqAB1_L);
            *b2 = ShapeSignedFromU8_16(context->eqAB2_H, context->eqAB2_L);
            break;

        case SHAPE_EQCOMP_FILTER_INDEX_B:
            *a1 = ShapeSignedFromU24(context->eqBA1);
            *a2 = ShapeSignedFromU16_8(context->eqBA2_H, context->eqBA2_L);
            *b0 = ShapeSignedFromU16_8(context->eqBB0_H, context->eqBB0_L);
            *b1 = ShapeSignedFromU8_16(context->eqBB1_H, context->eqBB1_L);
            *b2 = ShapeSignedFromU24(context->eqBB2);
            break;

        case SHAPE_EQCOMP_FILTER_INDEX_C:
            *a1 = ShapeSignedFromU16_8(context->eqCA1_H, context->eqCA1_L);
            *a2 = ShapeSignedFromU8_16(context->eqCA2_H, context->eqCA2_L);
            *b0 = ShapeSignedFromU8_16(context->eqCB0_H, context->eqCB0_L);
            *b1 = ShapeSignedFromU24(context->eqCB1);
            *b2 = ShapeSignedFromU24(context->eqCB2);
            break;

        default:
            return E_INVALIDARG;    
    }
    return S_OK;
}

//------------------------------------------------------------------------------
// Sets the raw filter target coefficient
inline HRESULT 
SetShapeEqCompRawFilterTargetCoefficients
(
    _Inout_ SHAPE_EQCOMP_CONTEXT* context, 
    // Context to modify

    SHAPE_EQCOMP_FILTER_INDEX filterIndex, 
    // Filter index

    INT32 a1, 
    // Coefficient a1

    INT32 a2, 
    // Coefficient a2

    INT32 b0, 
    // Coefficient b0

    INT32 b1, 
    // Coefficient b1

    INT32 b2
    // Coefficient b2
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (a1 < SHAPE_EQCOMP_MIN_COEFFICIENT) || (a1 > SHAPE_EQCOMP_MAX_COEFFICIENT) ||
       (a2 < SHAPE_EQCOMP_MIN_COEFFICIENT) || (a2 > SHAPE_EQCOMP_MAX_COEFFICIENT) ||
       (b0 < SHAPE_EQCOMP_MIN_COEFFICIENT) || (b0 > SHAPE_EQCOMP_MAX_COEFFICIENT) ||
       (b1 < SHAPE_EQCOMP_MIN_COEFFICIENT) || (b1 > SHAPE_EQCOMP_MAX_COEFFICIENT) ||
       (b2 < SHAPE_EQCOMP_MIN_COEFFICIENT) || (b2 > SHAPE_EQCOMP_MAX_COEFFICIENT))
    {
        return E_INVALIDARG;
    }
#endif

    switch (filterIndex) 
    {
        case SHAPE_EQCOMP_FILTER_INDEX_A:
            context->eqAA1Target   = ShapeSignedToU24(a1);
            context->eqAA2Target   = ShapeSignedToU24(a2);
            context->eqAB0Target   = ShapeSignedToU24(b0);
            context->eqAB1Target_L = ShapeSignedToLowU8(b1);
            context->eqAB1Target_H = ShapeSignedToHighU16(b1);
            context->eqAB2Target_L = ShapeSignedToLowU16(b2);
            context->eqAB2Target_H = ShapeSignedToHighU8(b2);
            break;

        case SHAPE_EQCOMP_FILTER_INDEX_B:
            context->eqBA1Target   = ShapeSignedToU24(a1);
            context->eqBA2Target_L = ShapeSignedToLowU8(a2);
            context->eqBA2Target_H = ShapeSignedToHighU16(a2);
            context->eqBB0Target_L = ShapeSignedToLowU8(b0);
            context->eqBB0Target_H = ShapeSignedToHighU16(b0);
            context->eqBB1Target_L = ShapeSignedToLowU16(b1);
            context->eqBB1Target_H = ShapeSignedToHighU8(b1);
            context->eqBB2Target   = ShapeSignedToU24(b2);
            break;

        case SHAPE_EQCOMP_FILTER_INDEX_C:
            context->eqCA1Target_L = ShapeSignedToLowU8(a1);
            context->eqCA1Target_H = ShapeSignedToHighU16(a1);
            context->eqCA2Target_L = ShapeSignedToLowU16(a2);
            context->eqCA2Target_H = ShapeSignedToHighU8(a2);
            context->eqCB0Target_L = ShapeSignedToLowU16(b0);
            context->eqCB0Target_H = ShapeSignedToHighU8(b0);
            context->eqCB1Target   = ShapeSignedToU24(b1);
            context->eqCB2Target   = ShapeSignedToU24(b2);
            break;

        default:
            return E_INVALIDARG;    

    }

    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the filter target coefficients
inline HRESULT
GetShapeEqCompRawFilterTargetCoefficients
(
    _In_ const SHAPE_EQCOMP_CONTEXT* context, 
    // Context to query

    SHAPE_EQCOMP_FILTER_INDEX filterIndex, 
    // Filter index

    _Out_ INT32* a1, 
    // Coefficient a1

    _Out_ INT32* a2, 
    // Coefficient a2

    _Out_ INT32* b0, 
    // Coefficient b0

    _Out_ INT32* b1, 
    // Coefficient b1

    _Out_ INT32* b2
    // Coefficient b2
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) || (a1 == nullptr) || (a2 == nullptr) || (b0 == nullptr) || (b1 == nullptr) || (b2 == nullptr))
    {
        return E_INVALIDARG;
    }
#endif

    switch (filterIndex) 
    {
        case SHAPE_EQCOMP_FILTER_INDEX_A:
            *a1 = ShapeSignedFromU24(context->eqAA1Target);
            *a2 = ShapeSignedFromU24(context->eqAA2Target);
            *b0 = ShapeSignedFromU24(context->eqAB0Target);
            *b1 = ShapeSignedFromU16_8(context->eqAB1Target_H, context->eqAB1Target_L);
            *b2 = ShapeSignedFromU8_16(context->eqAB2Target_H, context->eqAB2Target_L);
            break;

        case SHAPE_EQCOMP_FILTER_INDEX_B:
            *a1 = ShapeSignedFromU24(context->eqBA1Target);
            *a2 = ShapeSignedFromU16_8(context->eqBA2Target_H, context->eqBA2Target_L);
            *b0 = ShapeSignedFromU16_8(context->eqBB0Target_H, context->eqBB0Target_L);
            *b1 = ShapeSignedFromU8_16(context->eqBB1Target_H, context->eqBB1Target_L);
            *b2 = ShapeSignedFromU24(context->eqBB2Target);
            break;

        case SHAPE_EQCOMP_FILTER_INDEX_C:
            *a1 = ShapeSignedFromU16_8(context->eqCA1Target_H, context->eqCA1Target_L);
            *a2 = ShapeSignedFromU8_16(context->eqCA2Target_H, context->eqCA2Target_L);
            *b0 = ShapeSignedFromU8_16(context->eqCB0Target_H, context->eqCB0Target_L);
            *b1 = ShapeSignedFromU24(context->eqCB1Target);
            *b2 = ShapeSignedFromU24(context->eqCB2Target);
            break;

        default:
            return E_INVALIDARG;    
    }
    return S_OK;
}

//------------------------------------------------------------------------------
// Sets the filter coefficients
inline HRESULT
SetShapeEqCompFilterCoefficients
(
    _Inout_ SHAPE_EQCOMP_CONTEXT* context, 
    // Context to modify

    SHAPE_EQCOMP_FILTER_INDEX filterIndex, 
    // Filter index

    float a1, 
    // Coefficient a1

    float a2, 
    // Coefficient a2

    float b0, 
    // Coefficient b0

    float b1, 
    // Coefficient b1

    float b2
    // Coefficient b2
)
{
    return SetShapeEqCompRawFilterCoefficients(context, filterIndex, (INT32)((double)a1 * (double)SHAPE_Q20), (INT32)((double)a2 * (double)SHAPE_Q20), (INT32)((double)b0 * (double)SHAPE_Q20), (INT32)((double)b1 * (double)SHAPE_Q20), (INT32)((double)b2 * (double)SHAPE_Q20));
}

//------------------------------------------------------------------------------
// Gets the filter coefficients
inline HRESULT
GetShapeEqCompFilterCoefficients
(
    _In_ const SHAPE_EQCOMP_CONTEXT* context, 
    // Context to modify

    SHAPE_EQCOMP_FILTER_INDEX filterIndex, 
    // Filter index

    _Out_ float* a1, 
    // Coefficient a1

    _Out_ float* a2, 
    // Coefficient a2

    _Out_ float* b0, 
    // Coefficient b0

    _Out_ float* b1, 
    // Coefficient b1

    _Out_ float* b2
    // Coefficient b2
)
{
    INT32 ia1, ia2, ib0, ib1, ib2;
    HRESULT hr = GetShapeEqCompRawFilterCoefficients(context, filterIndex, &ia1, &ia2, &ib0, &ib1, &ib2);
    if(SUCCEEDED(hr))
    {
        *a1 = (float)((double)ia1 / (double)SHAPE_Q20);
        *a2 = (float)((double)ia2 / (double)SHAPE_Q20);
        *b0 = (float)((double)ib0 / (double)SHAPE_Q20);
        *b1 = (float)((double)ib1 / (double)SHAPE_Q20);
        *b2 = (float)((double)ib2 / (double)SHAPE_Q20);
    }
    return hr;
}

//------------------------------------------------------------------------------
// Sets the filter target coefficients
inline HRESULT 
SetShapeEqCompFilterTargetCoefficients
(
    _Inout_ SHAPE_EQCOMP_CONTEXT* context, 
    // Context to modify

    SHAPE_EQCOMP_FILTER_INDEX filterIndex, 
    // Filter index

    float a1, 
    // Coefficient a1

    float a2, 
    // Coefficient a2

    float b0, 
    // Coefficient b0

    float b1, 
    // Coefficient b1

    float b2
    // Coefficient b2
)
{
    return SetShapeEqCompRawFilterTargetCoefficients(context, filterIndex, (INT32)((double)a1 * (double)SHAPE_Q20), (INT32)((double)a2 * (double)SHAPE_Q20), (INT32)((double)b0 * (double)SHAPE_Q20), (INT32)((double)b1 * (double)SHAPE_Q20), (INT32)((double)b2 * (double)SHAPE_Q20));
}

//------------------------------------------------------------------------------
// Gets the filter target coefficients
inline HRESULT
GetShapeEqCompFilterTargetCoefficients
(
    _In_ const SHAPE_EQCOMP_CONTEXT* context, 
    // Context to query

    SHAPE_EQCOMP_FILTER_INDEX filterIndex, 
    // Filter index
    
    _Out_ float* a1, 
    // Coefficient a1

    _Out_ float* a2, 
    // Coefficient a2

    _Out_ float* b0, 
    // Coefficient b0

    _Out_ float* b1, 
    // Coefficient b1

    _Out_ float* b2
    // Coefficient b2
    )
{
    INT32 ia1, ia2, ib0, ib1, ib2;
    HRESULT hr = GetShapeEqCompRawFilterTargetCoefficients(context, filterIndex, &ia1, &ia2, &ib0, &ib1, &ib2);
    if(SUCCEEDED(hr))
    {
        *a1 = (float)((double)ia1 / (double)SHAPE_Q20);
        *a2 = (float)((double)ia2 / (double)SHAPE_Q20);
        *b0 = (float)((double)ib0 / (double)SHAPE_Q20);
        *b1 = (float)((double)ib1 / (double)SHAPE_Q20);
        *b2 = (float)((double)ib2 / (double)SHAPE_Q20);
    }
    return hr;
}

//------------------------------------------------------------------------------
// Sets the EQ sidechain mode
inline HRESULT
SetShapeEqCompSidechainMode
(
    _Inout_ SHAPE_EQCOMP_CONTEXT* context,
    // Context to modify

    SHAPE_EQCOMP_SIDECHAIN_MODE mode
    // Mode
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if(context == nullptr)
    {
        return E_INVALIDARG;
    }
#endif

    context->compSidechainMode = mode;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the EQ side-chain mode
inline SHAPE_EQCOMP_SIDECHAIN_MODE
GetShapeEqCompSidechainMode
(
    _In_ const SHAPE_EQCOMP_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (SHAPE_EQCOMP_SIDECHAIN_MODE)context->compSidechainMode;
}

//------------------------------------------------------------------------------
// Sets the EQ compressor / expander mode
inline HRESULT
SetShapeEqCompExpandMode
(
    _Inout_ SHAPE_EQCOMP_CONTEXT* context,
    // Context to modify
    
    SHAPE_EQCOMP_EXPAND_MODE mode
    // Mode
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if(context == nullptr)
    {
        return E_INVALIDARG;
    }
#endif

    context->compExpand = mode;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the EQ compressor / expander mode
inline SHAPE_EQCOMP_EXPAND_MODE
GetShapeEqCompExpandMode
(
    _In_ const SHAPE_EQCOMP_CONTEXT* context 
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (SHAPE_EQCOMP_EXPAND_MODE)context->compExpand;
}

//------------------------------------------------------------------------------
// Sets the EQ compressor mode
inline HRESULT
SetShapeEqCompCompressorMode
(
    _Inout_ SHAPE_EQCOMP_CONTEXT* context,
    // Context to modify

    SHAPE_EQCOMP_COMPRESSOR_MODE mode
    // Mode
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if(context == nullptr)
    {
        return E_INVALIDARG;
    }
#endif

    context->compMode = mode;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the EQ compressor mode
inline SHAPE_EQCOMP_COMPRESSOR_MODE
GetShapeEqCompCompressorMode
(
    _In_ const SHAPE_EQCOMP_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (SHAPE_EQCOMP_COMPRESSOR_MODE)context->compMode;
}

//------------------------------------------------------------------------------
// Sets the EQ log gain mode
inline HRESULT
SetShapeEqCompLogGain
(
    _Inout_ SHAPE_EQCOMP_CONTEXT* context,
    // Context to modify

    SHAPE_EQCOMP_LOG_GAIN mode
    // Mode
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if(context == nullptr)
    {
        return E_INVALIDARG;
    }
#endif

    context->compLogGain = mode;
    return S_OK;
}

//------------------------------------------------------------------------------
// Sets the EQ log gain mode
inline SHAPE_EQCOMP_LOG_GAIN
GetShapeEqCompLogGain
(
    _In_ const SHAPE_EQCOMP_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (SHAPE_EQCOMP_LOG_GAIN)context->compLogGain;
}
    
//------------------------------------------------------------------------------
// Enables / disables the compressor portion of the block
inline HRESULT
SetShapeEqCompEnableCompressor
(
    _Inout_ SHAPE_EQCOMP_CONTEXT* context, 
    // Context to modify
    
    bool enable
    // Mode
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if(context == nullptr)
    {
        return E_INVALIDARG;
    }
#endif

    context->compEnable = enable ? 1u : 0u;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the state of the compressor (enabled / disabled)
inline bool
GetShapeEqCompEnableCompressor
(
    _In_ const SHAPE_EQCOMP_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->compEnable != 0;
}

//------------------------------------------------------------------------------
// Sets the compressor gain
inline HRESULT
SetShapeEqCompGain
(
    _Inout_ SHAPE_EQCOMP_CONTEXT* context,
    // Context to modify
    
    float gain
    // Gain (amplitude, not dB)
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (gain < SHAPE_EQCOMP_MIN_GAIN) || (gain > SHAPE_EQCOMP_MAX_GAIN))
    {
        return E_INVALIDARG;
    }
#endif

    context->compGain = ShapeUnsignedToU16((UINT32)(gain * SHAPE_Q13));
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the compressor gain
inline float
GetShapeEqCompGain
(
    _In_ const SHAPE_EQCOMP_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (float)((double)context->compGain / (double)SHAPE_Q13);
}

//------------------------------------------------------------------------------
// Sets the compressor gain target
inline HRESULT
SetShapeEqCompGainTarget
(
    _Inout_ SHAPE_EQCOMP_CONTEXT* context,
    // Context to modify 

    float gainTarget
    // Gain target (amplitude, not dB)
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (gainTarget < SHAPE_EQCOMP_MIN_GAIN) || (gainTarget > SHAPE_EQCOMP_MAX_GAIN))
    {
        return E_INVALIDARG;
    }
#endif

    context->compGainTarget = ShapeUnsignedToU16((UINT32)(gainTarget * SHAPE_Q13));
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the compressor gain target
inline float
GetShapeEqCompGainTarget
(
    _In_ const SHAPE_EQCOMP_CONTEXT* context 
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (float)((double)context->compGainTarget / (float)SHAPE_Q13);
}

//------------------------------------------------------------------------------
// Sets the compressor ratio
inline HRESULT 
SetShapeEqCompRatio
(
    _Inout_ SHAPE_EQCOMP_CONTEXT* context, 
    // Context to modify

    float ratio
    // Ratio
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (ratio < SHAPE_EQCOMP_MIN_RATIO) || (ratio > SHAPE_EQCOMP_MAX_RATIO))
    {
        return E_INVALIDARG;
    }
#endif

    context->compOneOverRatio = ShapeUnsignedToU16((UINT32)(1.0f / ratio * SHAPE_Q15));
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the compressor ratio
inline float
GetShapeEqCompRatio
(
    _In_ const SHAPE_EQCOMP_CONTEXT* context 
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (float)(1.0 / ((double)context->compOneOverRatio / (float)SHAPE_Q15));
}

//------------------------------------------------------------------------------
// Sets the compressor threshold
inline HRESULT
SetShapeEqCompThreshold
(
    _Inout_ SHAPE_EQCOMP_CONTEXT* context, 
    // Context to modify

    float threshold
    // Ratio (amplitude, not dB)
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (threshold < SHAPE_EQCOMP_MIN_THRESHOLD) || (threshold > SHAPE_EQCOMP_MAX_THRESHOLD))
    {
        return E_INVALIDARG;
    }
#endif

    context->compThreshold = ShapeUnsignedToU24((UINT32)(threshold * SHAPE_Q23));
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the compressor threshold
inline float
GetShapeEqCompThreshold
(
    _In_ const SHAPE_EQCOMP_CONTEXT* context 
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (float)((double)context->compThreshold / (float)SHAPE_Q23);
}

//------------------------------------------------------------------------------
// Sets the compressor attack
inline HRESULT 
SetShapeEqCompAttack
(
    _Inout_ SHAPE_EQCOMP_CONTEXT* context,
    // Context to modify

    float attack
    // Attack - rate of change of gain reduction (approximate calculations):
    // For linear ramps: 1.0 / (timeInSeconds * 48,000)
    // For log ramps: 4.0 / (timeInSeconds * 48,000)
    // timeInSeconds is the time required to change from full scale to 0 gain 
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (attack < SHAPE_EQCOMP_MIN_ATTACK) || (attack > SHAPE_EQCOMP_MAX_ATTACK))
    {
        return E_INVALIDARG;
    }
#endif

    context->compAttack = ShapeUnsignedToU24((UINT32)(attack * SHAPE_Q23));
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the compressor attack
inline float
GetShapeEqCompAttack
(
    _In_ const SHAPE_EQCOMP_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (float)((double)context->compAttack / (float)SHAPE_Q23);
}

//------------------------------------------------------------------------------
// Sets the compressor release
inline HRESULT
SetShapeEqCompRelease
(
    _Inout_ SHAPE_EQCOMP_CONTEXT* context,
    // Context to modify

    float release
    // Release - rate of change of gain reduction (approximate calculations):
    // For linear ramps: 1.0 / (timeInSeconds * 48,000)
    // For log ramps: 4.0 / (timeInSeconds * 48,000)
    // timeInSeconds is the time required to change from full scale to 0 gain 
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (release < SHAPE_EQCOMP_MIN_RELEASE) || (release > SHAPE_EQCOMP_MAX_RELEASE))
    {
        return E_INVALIDARG;
    }
#endif

    context->compRelease = ShapeUnsignedToU24((UINT32)(release  * SHAPE_Q23));
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the compressor release
inline float
GetShapeEqCompRelease
(
    _In_ const SHAPE_EQCOMP_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (float)((double)context->compRelease / (float)SHAPE_Q23);
}

//------------------------------------------------------------------------------
// Gets the peak magnitude
inline float
GetShapeEqCompPeakMagnitude
(
    _In_ const SHAPE_EQCOMP_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->peakMag * -6.0f;
}

//------------------------------------------------------------------------------
// Gets the peak magnitude of the output mix-buffer (after EqComp has been mixed in)
inline float
GetShapeEqCompMixBufferPeakMagnitude
(
    _In_ const SHAPE_EQCOMP_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->mixBufPeakMag * -6.0f;
}

//------------------------------------------------------------------------------
// Gets the time stamp
inline UINT32
GetShapeEqCompTimestamp(
    _In_ const SHAPE_EQCOMP_CONTEXT* context   // Context
    // Context to query    
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->timestamp;
}

//------------------------------------------------------------------------------
// Gets the internal saturate flag
inline bool
GetShapeEqCompInternalSaturate(
    _In_ const SHAPE_EQCOMP_CONTEXT* context   // Context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->internalSaturate != 0;
}

//------------------------------------------------------------------------------
// Gets the EQ delay element
inline float
GetShapeEqCompInputDelay0
(
    _In_ const SHAPE_EQCOMP_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (float)(ShapeSignedFromU24(context->eqAInputDelay0) / (float)SHAPE_Q23);
}

//------------------------------------------------------------------------------
// Gets the EQ delay element
inline float
GetShapeEqCompInputDelay1
(
    _In_ const SHAPE_EQCOMP_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (float)(ShapeSignedFromU24(context->eqAInputDelay1) / (float)SHAPE_Q23);
}

//------------------------------------------------------------------------------
// Gets the EQ delay element
inline float
GetShapeEqCompDelayElement2
(
    _In_ const SHAPE_EQCOMP_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (float)(INT32)context->eqDelayElements2 / (float)SHAPE_Q23;
}

//------------------------------------------------------------------------------
// Gets the EQ delay element
inline float
GetShapeEqCompDelayElement3
(
    _In_ const SHAPE_EQCOMP_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (float)(INT32)context->eqDelayElements3 / (float)SHAPE_Q23;
}

//------------------------------------------------------------------------------
// Gets the EQ delay element
inline float
GetShapeEqCompDelayElement4
(
    _In_ const SHAPE_EQCOMP_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (float)(INT32)context->eqDelayElements4 / (float)SHAPE_Q23;
}

//------------------------------------------------------------------------------
// Gets the EQ delay element
inline float
GetShapeEqCompDelayElement5
(
    _In_ const SHAPE_EQCOMP_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (float)(INT32)context->eqDelayElements5 / (float)SHAPE_Q23;
}

//------------------------------------------------------------------------------
// Gets the EQ delay element
inline float
GetShapeEqCompDelayElement6
(
    _In_ const SHAPE_EQCOMP_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (float)(INT32)context->eqDelayElements6 / (float)SHAPE_Q23;
}

//------------------------------------------------------------------------------
// Gets the EQ delay element
inline float
GetShapeEqCompDelayElement7
(
    _In_ const SHAPE_EQCOMP_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (float)(INT32)context->eqDelayElements7 / (float)SHAPE_Q23;
}

//------------------------------------------------------------------------------
// Gets the compressor input level
// (amplitude, not dB)
inline float 
GetShapeEqCompInputLevel
(
    _In_ const SHAPE_EQCOMP_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (float)((double)context->compInputLevel / (double)SHAPE_Q23);
}

//------------------------------------------------------------------------------
// Gets the compressor gain reduction
// (amplitude, not dB)
inline float 
GetShapeEqCompGainReduction
(
    _In_ const SHAPE_EQCOMP_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (float)((double)context->compGainReduction / (double)SHAPE_Q23);
}

#endif // #ifndef SHAPE_EQCOMP_CONTEXT_H
