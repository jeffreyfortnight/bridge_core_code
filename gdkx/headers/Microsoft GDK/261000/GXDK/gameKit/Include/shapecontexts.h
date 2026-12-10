/*++

Copyright (C) Microsoft Corporation.  All rights reserved.

Module Name:

    ShapeContexts.h

Abstract:

    SHAPE contexts.

    Peak Magnitude explanation
    Value	Meaning
    0000	Saturation: The resulting accumulation has overflowed the
            signed 24-bit range and has been set to the nearest extreme.  
            Specifically, a value greater than 8,388,607 (0x7F_FFFF) 
            was set to 8,388,607 or a value less than -8,388,608 (0x80_0000)
            was set to -8,388,608.
    0001	Intra-frame Peak greater than MAX >> 1 (0x3F_FFFF)
    0010	Intra-frame Peak greater than MAX >> 2 (0x1F_FFFF)
    0011	Intra-frame Peak greater than MAX >> 3
    0100	Intra-frame Peak greater than MAX >> 4
    0101	Intra-frame Peak greater than MAX >> 5
    ...
    1110	Intra-frame Peak greater than MAX >> 14
    1111	Intra-frame Peak less than or equal to MAX >> 14

--*/

#pragma once
#ifndef SHAPE_CONTEXTS_H
#define SHAPE_CONTEXTS_H

#include <sal.h>
#include <windows.h>
#include <assert.h>
#define _USE_MATH_DEFINES // Make math.h define M_PI
#include <math.h>
#include "Apu.h"
#include <float.h>

////////////////////////////////////////////////////////////////////////////////
// Constants
////////////////////////////////////////////////////////////////////////////////

static const UINT32 SHAPE_Q13 = 8192;
static const UINT32 SHAPE_Q14 = 16384;
static const UINT32 SHAPE_Q15 = 32768;
static const UINT32 SHAPE_Q18 = 262144;
static const UINT32 SHAPE_Q20 = 1048576;
static const UINT32 SHAPE_Q23 = 8388608;
static const UINT32 SHAPE_Q24 = 16777216;
static const UINT32 SHAPE_Q28 = 268435456;

#define SHAPE_SAMPLE_RATE 48000
#define SHAPE_FRAME_SIZE  128

#ifndef M_PI
    #define M_PI 3.14159265358979323846
#endif

#ifndef C_ASSERT
    #define C_ASSERT(e) typedef char __C_ASSERT__[(e)?1:-1]
#endif

#ifndef M_LN2
    #define M_LN2 0.69314718055994530942
#endif

////////////////////////////////////////////////////////////////////////////////
// SHAPE_ASSERT
// To override the default assert behavior in the SHAPE helper functions,
// define SHAPE_ASSERT before including any of the SHAPE headers.
//
// Example:
//   #define SHAPE_ASSERT MY_ASSERT
//   #include <AcpHal.h>
//
// To disable parameter validation in the SHAPE helper functions
// define NO_SHAPE_CONTEXT_VALIDATION before include the SHAPE header files.
//
// Example:
//   #define NO_SHAPE_CONTEXT_VALIDATION
//   #include <AcpHal.h>
////////////////////////////////////////////////////////////////////////////////

#ifndef SHAPE_ASSERT
    #ifdef ASSERT
        #define SHAPE_ASSERT ASSERT
    #else
        #define SHAPE_ASSERT(X)
    #endif
#endif

//------------------------------------------------------------------------------
// Converts a peak magnitude value into a decibel value
inline float
ShapePeakMagnitudeToDecibel
(
    UINT32 peakMagnitude
    // Peak magnitude (see above)
)
{
    if(peakMagnitude < 23)
    {
        return (float)(20.0 * log10((double)(0x7fffff >> peakMagnitude) / (double)0x7fffff));
    }
    return -3.402823466e+38f; // not -inf, but close enough
}

#endif // #ifndef SHAPE_CONTEXTS_H
