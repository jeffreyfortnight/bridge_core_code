/*++

Copyright (C) Microsoft Corporation.  All rights reserved.

Module Name:

    SHAPE_XMA_CONTEXT.h

Abstract:

    SHAPE XMA context data types and utilities

--*/

#pragma once
#ifndef SHAPE_XMA_CONTEXT_H
#define SHAPE_XMA_CONTEXT_H

#include "xma2defs.h"
#include "ShapeContexts.h"

////////////////////////////////////////////////////////////////////////////////
// Flags used by the ACP command ACP_COMMAND_UPDATE_XMA_CONTEXT
////////////////////////////////////////////////////////////////////////////////

static const UINT32 SHAPE_XMA_UPDATE_SIZE_READ0               = 0x00000001;
static const UINT32 SHAPE_XMA_UPDATE_SIZE_READ1               = 0x00000002;
static const UINT32 SHAPE_XMA_UPDATE_NUM_LOOPS                = 0x00000004;
static const UINT32 SHAPE_XMA_UPDATE_VALID_BUFFER             = 0x00000008; // Update both bits of validBuffer
static const UINT32 SHAPE_XMA_UPDATE_VALID_BUFFER0            = 0x00000010; // Update bit 0 of validBuffer (buffer 0)
static const UINT32 SHAPE_XMA_UPDATE_VALID_BUFFER1            = 0x00000020; // Update bit 1 of validBuffer (buffer 1)
static const UINT32 SHAPE_XMA_UPDATE_SIZE_WRITE               = 0x00000040;
static const UINT32 SHAPE_XMA_UPDATE_LOOP_SUBFRAME_END        = 0x00000080;
static const UINT32 SHAPE_XMA_UPDATE_LOOP_SUBFRAME_SKIP       = 0x00000100;
static const UINT32 SHAPE_XMA_UPDATE_NUM_SUBFRAME_TO_DECODE   = 0x00000200;
static const UINT32 SHAPE_XMA_UPDATE_NUM_SUBFRAMES_TO_SKIP    = 0x00000400;
static const UINT32 SHAPE_XMA_UPDATE_SAMPLERATE               = 0x00000800;
static const UINT32 SHAPE_XMA_UPDATE_NUM_CHANNELS             = 0x00001000;
static const UINT32 SHAPE_XMA_UPDATE_VALID_WRITE              = 0x00002000;
static const UINT32 SHAPE_XMA_UPDATE_OFFSET_READ              = 0x00004000;
static const UINT32 SHAPE_XMA_UPDATE_LOOP_START_OFFSET        = 0x00008000;
static const UINT32 SHAPE_XMA_UPDATE_LOOP_END_OFFSET          = 0x00010000;
static const UINT32 SHAPE_XMA_UPDATE_PACKET_METADATA          = 0x00020000;
static const UINT32 SHAPE_XMA_UPDATE_CURRENT_BUFFER           = 0x00040000;
static const UINT32 SHAPE_XMA_UPDATE_PTR_READ0                = 0x00080000;
static const UINT32 SHAPE_XMA_UPDATE_PTR_READ1                = 0x00100000;
static const UINT32 SHAPE_XMA_UPDATE_PTR_WRITE                = 0x00200000;
static const UINT32 SHAPE_XMA_UPDATE_PTR_OVERLAPADD           = 0x00400000;
static const UINT32 SHAPE_XMA_UPDATE_WRITE_BUFFER_OFFSET_READ = 0x00800000;
static const UINT32 SHAPE_XMA_UPDATE_OFFSET_WRITE             = 0x01000000;
static const UINT32 SHAPE_XMA_UPDATE_MASK                     = 0x03ffffff;


////////////////////////////////////////////////////////////////////////////////
// SHAPE XMA Context
////////////////////////////////////////////////////////////////////////////////

#pragma pack(push, 1)
struct SHAPE_XMA_CONTEXT 
{
    UINT32 sizeRead0             : 12; // W: Size of input buffer 0 in 2KB blocks
    UINT32 numLoops              : 8;  // R/W: Number of loops (255 = infinite)
    UINT32 validBuffer           : 2;  // R/W: Input buffer valid flags: 00 = neither, 01 = buffer 0, 10 = buffer 1, 11 = both
    UINT32 sizeWrite             : 5;  // W: Size of output buffer in 256 byte blocks
    UINT32 offsetWrite           : 5;  // R: Offset into output buffer in 256 byte blocks where HW will write
                                 
    UINT32 sizeRead1             : 12; // W: Size of input buffer 1 in 2KB blocks
    UINT32 loopSubframeEnd       : 2;  // W: Sub-frame number of loop end point, inclusive
    UINT32                       : 3;
    UINT32 loopSubframeSkip      : 3;  // W: Number of sub-frames to skip before decoding and outputting data at the loop start point (valid values are 1, 2, 3, and 4).
    UINT32 numSubframesToDecode  : 4;  // W: Number of sub-frames to decode per pass. Valid values are 1, 2, 4, and 8.
    UINT32 numSubframesToSkip    : 3;  // W: Number of sub-frames to skip. Valid values are 0, 1, 2, 3, and 4.
    UINT32 sampleRate            : 2;  // W: Sample rate of the stream: SHAPE_XMA_SAMPLE_RATE
    UINT32 numChannels           : 1;  // W: Number of channels in the stream: 0 = mono, 1 = stereo
    UINT32                       : 1;
    UINT32 validWrite            : 1;  // R/W: Write buffer valid flag: 1 = HW can write, 0 = HW cannot write
                                 
    UINT32 offsetRead            : 26; // R/W: Offset in bits from the beginning of the input buffer
    UINT32 errorStatus           : 5;
    UINT32 errorSet              : 1;
                                 
    UINT32 loopStartOffset       : 26; // W: Specifies the bit offset from the read buffer pointer where hardware should start decoding
    UINT32 parserErrorStatus     : 5;  // R: Parser error status. See SHAPE_XMA_PARSER_ERROR_STATUS_*
    UINT32 parserErrorSet        : 1;  // R: True when a parser error occurred. See parserErrorStatus
                                 
    UINT32 loopEndOffset         : 26; // W: Specifies the bit offset from the read buffer pointer where hardware should end decoding 
    UINT32 packetMetaData        : 5;
    UINT32 currentBuffer         : 1;  // R/W: 0 = buffer 0, 1 = buffer 1

    UINT32 ptrRead0;                   // W: Pointer to input buffer 0 (2KB aligned - lower 11 bits are ignored)

    UINT32 ptrRead1;                   // W: Pointer to input buffer 1 (2KB aligned - lower 11 bits are ignored)

    UINT32 ptrWrite;                   // W: Pointer to output buffer (64B aligned)

    UINT32 ptrOverlapAdd;              // W: Pointer to working buffer (128B aligned)
                                       // Size must be 256 bytes for mono content and 512 bytes for stereo

    UINT32 writeBufferOffsetRead : 5;  // W: Software read pointer offset into output buffer in 256 byte blocks
    UINT32                       : 25;
    UINT32 stopWhenDone          : 1;  // Ignored
    UINT32 interruptWhenDone     : 1;  // Ignored

    UINT32 reserved[6];
};
#pragma pack(pop)

C_ASSERT(sizeof(SHAPE_XMA_CONTEXT) == 64);

////////////////////////////////////////////////////////////////////////////////
// SHAPE XMA Constants
////////////////////////////////////////////////////////////////////////////////

#define SHAPE_XMA_VALID_LOOPSUBFRAMESKIP  { 0, 1, 2, 3, 4 }
#define SHAPE_XMA_VALID_NUMSUBFRAMEDECODE { 1, 2, 4, 8 }
#define SHAPE_XMA_VALID_NUMSUBFRAMESKIP   { 0, 1, 2, 3, 4 }

static const UINT32 SHAPE_NUM_XMA_HW_CONTEXTS = 512;
static const UINT32 SHAPE_XMA_MAX_INPUT_BUFFER_SIZE = 8386560;
static const UINT32 SHAPE_XMA_INPUT_BUFFER_ALIGNMENT = 2048;
static const UINT32 SHAPE_XMA_INPUT_BUFFER_SIZE_ALIGNMENT = 2048;
static const UINT32 SHAPE_XMA_INPUT_BUFFER_SIZE_BITS = 11;
static const UINT32 SHAPE_XMA_INPUT_BUFFER_SIZE_MASK = 0x7ff;
static const UINT32 SHAPE_XMA_INPUT_BUFFER_MASK = 0x7ff;
static const UINT32 SHAPE_XMA_MAX_LOOP_COUNT = 254;
static const UINT32 SHAPE_XMA_INFINITE_LOOP_COUNT = 255;
static const UINT32 SHAPE_XMA_MAX_OUTPUT_BUFFER_SIZE = 7936;
static const UINT32 SHAPE_XMA_OUTPUT_BUFFER_SIZE_ALIGNMENT = 256;
static const UINT32 SHAPE_XMA_OUTPUT_BUFFER_SIZE_BITS = 8;
static const UINT32 SHAPE_XMA_OUTPUT_BUFFER_SIZE_MASK = 0xff;
static const UINT32 SHAPE_XMA_MAX_LOOP_SUBFRAME_END = 3;
static const UINT32 SHAPE_XMA_MAX_NUM_CHANNELS = 2;
static const UINT32 SHAPE_XMA_MAX_LOOP_START_OFFSET = 67108863;
static const UINT32 SHAPE_XMA_MAX_LOOP_END_OFFSET = 67108863;
static const UINT32 SHAPE_XMA_MAX_METADATA = 31;
static const UINT32 SHAPE_XMA_OVERLAP_ADD_BUFFER_MASK = 0x7ff;
static const UINT32 SHAPE_XMA_OUTPUT_BUFFER_ALIGNMENT = 64;
static const UINT32 SHAPE_XMA_OUTPUT_BUFFER_MASK = 0x3f;
static const UINT32 SHAPE_XMA_OUTPUT_BUFFER_READ_OFFSET_MASK = 0xff;
static const UINT32 SHAPE_XMA_OUTPUT_BUFFER_READ_OFFSET_BITS = 8;
static const UINT32 SHAPE_XMA_MAX_INPUT_BUFFER_READ_OFFSET = 67108863;
static const UINT32 SHAPE_XMA_OVERLAP_ADD_BUFFER_SIZE_MONO = 256;
static const UINT32 SHAPE_XMA_OVERLAP_ADD_BUFFER_SIZE_STEREO = 512;
static const UINT32 SHAPE_XMA_OVERLAP_ADD_BUFFER_ALIGNMENT = 128;
static const UINT32 SHAPE_XMA_SAMPLE_SIZE_IN_BYTES = 2;
static const UINT32 SHAPE_XMA_SUBFRAME_SIZE_IN_SAMPLES = 128;
static const UINT32 SHAPE_XMA_SUBFRAME_SIZE_IN_BYTES = SHAPE_XMA_SUBFRAME_SIZE_IN_SAMPLES * SHAPE_XMA_SAMPLE_SIZE_IN_BYTES;


static const UINT32 SHAPE_XMA_ERROR_STATUS_NO_ERROR_OCCURRED_ERRORSET_IS_0 = 0;
static const UINT32 SHAPE_XMA_ERROR_STATUS_WRITE_BUFFER_INVALID_VALIDWR_IS_0 = 1;
static const UINT32 SHAPE_XMA_ERROR_STATUS_INSUFFICIENT_WRITE_BUFFER_SPACE_VALIDWR_IS_1 = 2;
static const UINT32 SHAPE_XMA_ERROR_STATUS_READ_BUFFER_INVALID_VALIDBUFFER_CURRBUF_IS_0 = 4;
static const UINT32 SHAPE_XMA_ERROR_STATUS_FRAME_CROSSES_BOUNDARY_INTO_INVALID_READ_BUFFER_VALIDBUFFER_CURRBUF_IS_0 = 8;
static const UINT32 SHAPE_XMA_ERROR_STATUS_FRAME_CROSSES_BOTH_READ_BUFFER_BOUNDARIES = 16;

static const UINT32 SHAPE_XMA_PARSER_ERROR_STATUS_UNKNOWN_STATE = 1;
static const UINT32 SHAPE_XMA_PARSER_ERROR_STATUS_OUT_OF_RANGE = 2;
static const UINT32 SHAPE_XMA_PARSER_ERROR_STATUS_FRAME_SIZE_EXCEEDED  = 3;
static const UINT32 SHAPE_XMA_PARSER_ERROR_STATUS_BITSTREAM_CORRUPTION = 4;
static const UINT32 SHAPE_XMA_PARSER_ERROR_STATUS_BARKVLC_ERROR  = 5;
static const UINT32 SHAPE_XMA_PARSER_ERROR_STATUS_BARKRLC_ERROR = 6;
static const UINT32 SHAPE_XMA_PARSER_ERROR_STATUS_VLC4D_ERROR = 7;
static const UINT32 SHAPE_XMA_PARSER_ERROR_STATUS_VLC2D_ERROR = 8;
static const UINT32 SHAPE_XMA_PARSER_ERROR_STATUS_VLC1D_ERROR = 9;
static const UINT32 SHAPE_XMA_PARSER_ERROR_STATUS_RLC0_ERROR = 10;
static const UINT32 SHAPE_XMA_PARSER_ERROR_STATUS_RLC1_ERROR = 11;
static const UINT32 SHAPE_XMA_PARSER_ERROR_STATUS_LARGEVAL24_ERROR = 15; 

////////////////////////////////////////////////////////////////////////////////
// SHAPE XMA Enumerations
////////////////////////////////////////////////////////////////////////////////

enum SHAPE_XMA_SAMPLE_RATE
{
    SHAPE_XMA_SAMPLE_RATE_24K,
    SHAPE_XMA_SAMPLE_RATE_32K,
    SHAPE_XMA_SAMPLE_RATE_44_1K,
    SHAPE_XMA_SAMPLE_RATE_48K
};

////////////////////////////////////////////////////////////////////////////////
// SHAPE XMA Utilities
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
// Sets the size of the XMA context input buffer 0
inline HRESULT
SetShapeXmaInputBuffer0Size
(
    _Inout_ SHAPE_XMA_CONTEXT* context,
    // Context to modify

    UINT32 size
    // Size in bytes (must be multiple of 2048 bytes)
    )
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (size > SHAPE_XMA_MAX_INPUT_BUFFER_SIZE) || 
       (size & SHAPE_XMA_INPUT_BUFFER_SIZE_MASK))
    {
        return E_INVALIDARG;
    }
#endif

    context->sizeRead0 = size >> SHAPE_XMA_INPUT_BUFFER_SIZE_BITS;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the size (in bytes) of the XMA context input buffer 0
inline UINT32
GetShapeXmaInputBuffer0Size
(
    _In_ const SHAPE_XMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->sizeRead0 << SHAPE_XMA_INPUT_BUFFER_SIZE_BITS;
}

//------------------------------------------------------------------------------
// Sets the size of the XMA context input buffer 1
inline HRESULT
SetShapeXmaInputBuffer1Size
(
    _Inout_ SHAPE_XMA_CONTEXT* context,
    // Context to modify
    
    UINT32 size
    // Size in bytes (must be multiple of 2048 bytes)
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (size > SHAPE_XMA_MAX_INPUT_BUFFER_SIZE) || 
       (size & SHAPE_XMA_INPUT_BUFFER_SIZE_MASK))
    {
        return E_INVALIDARG;
    }
#endif

    context->sizeRead1 = size >> SHAPE_XMA_INPUT_BUFFER_SIZE_BITS;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the size of the XMA context input buffer 1
//------------------------------------------------------------------------------
inline UINT32
GetShapeXmaInputBuffer1Size(
    const SHAPE_XMA_CONTEXT* context   // Context
    )
{
    SHAPE_ASSERT(context != nullptr);
    return context->sizeRead1 << SHAPE_XMA_INPUT_BUFFER_SIZE_BITS;
}

//------------------------------------------------------------------------------
// Sets the number of XMA context loops
inline HRESULT
SetShapeXmaNumLoops
(
    _Inout_ SHAPE_XMA_CONTEXT* context,
    // Context to modify
    
    UINT32 numLoops
    // Number of loops [0, SHAPE_XMA_MAX_LOOP_COUNT] or SHAPE_XMA_INFINITE_LOOP_COUNT
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       ((numLoops > SHAPE_XMA_MAX_LOOP_COUNT) && 
        (numLoops != SHAPE_XMA_INFINITE_LOOP_COUNT)))
    {
        return E_INVALIDARG;
    }
#endif

    context->numLoops = numLoops;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the number of XMA context loops
inline UINT32
GetShapeXmaNumLoops
(
    _In_ const SHAPE_XMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->numLoops;
}

//------------------------------------------------------------------------------
// Sets the XMA context valid buffer flag for both buffers
inline HRESULT
SetShapeXmaInputBufferValid
(
    _Inout_ SHAPE_XMA_CONTEXT* context,
    // Context to modify
    
    UINT32 valid
    // Valid bufer bits (binary: 00 = No valid buffer, 01 = buffer 0 valid, 10 = buffer 1 valid, 11 = both buffers valid)
    )
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) || 
       (valid > 3))
    {
        return E_INVALIDARG;
    }
#endif

    context->validBuffer = valid;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the XMA context valid buffer flag for both buffers
// Valid bufer bits (binary):
// 00 = No valid buffer
// 01 = buffer 0 valid
// 10 = buffer 1 valid
// 11 = both buffers valid
inline UINT32
GetShapeXmaInputBufferValid
(
    _In_ const SHAPE_XMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->validBuffer;
}

//------------------------------------------------------------------------------
// Sets the XMA context valid buffer flag for buffer 0
inline HRESULT
SetShapeXmaInputBuffer0Valid
(
    _Inout_ SHAPE_XMA_CONTEXT* context,
    // Context to modify
    
    bool valid
    // True if the buffer is valid, False otherwise
    )
{
    SHAPE_ASSERT(context != nullptr);
    context->validBuffer = (context->validBuffer & 2) | (valid ? 1 : 0);
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the XMA context valid buffer flag for buffer 0
inline bool
GetShapeXmaInputBuffer0Valid
(
    _In_ const SHAPE_XMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (context->validBuffer & 1) != 0;
}

//------------------------------------------------------------------------------
// Sets the XMA context valid buffer flag for buffer 1
inline HRESULT
SetShapeXmaInputBuffer1Valid
(
    _Inout_ SHAPE_XMA_CONTEXT* context,
    // Context to modify 
    
    bool valid
    // True if the buffer is valid, False otherwise
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if(context == nullptr)
    {
        return E_INVALIDARG;
    }
#endif

    context->validBuffer = (context->validBuffer & 1) | (valid ? 2 : 0);
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the XMA context valid buffer flag for buffer 1
inline bool
GetShapeXmaInputBuffer1Valid
(
    _In_ const SHAPE_XMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return (context->validBuffer & 2) != 0;
}

//------------------------------------------------------------------------------
// Sets the XMA context output buffer size in bytes
inline HRESULT
SetShapeXmaOutputBufferSize
(
    _Inout_ SHAPE_XMA_CONTEXT* context,
    // Context to modify
    
    UINT32 size
    // Size of output buffer in bytes (must multiple of 256 bytes)
    )
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (size > SHAPE_XMA_MAX_OUTPUT_BUFFER_SIZE) || 
       (size & SHAPE_XMA_OUTPUT_BUFFER_SIZE_MASK))
    {
        return E_INVALIDARG;
    }
#endif

    context->sizeWrite = size >> SHAPE_XMA_OUTPUT_BUFFER_SIZE_BITS;
    return S_OK;
}

//------------------------------------------------------------------------------
// Get the XMA context output buffer size (in bytes)
inline UINT32
GetShapeXmaOutputBufferSize
( 
    _In_ const SHAPE_XMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->sizeWrite << SHAPE_XMA_OUTPUT_BUFFER_SIZE_BITS;
}

//------------------------------------------------------------------------------
// Gets the XMA context output buffer write offset (in bytes)
inline UINT32
GetShapeXmaOutputBufferWriteOffset
(
    _In_ const SHAPE_XMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->offsetWrite << SHAPE_XMA_OUTPUT_BUFFER_SIZE_BITS;
}

//------------------------------------------------------------------------------
// Sets the sub-frame number of loop end point, inclusive
inline HRESULT
SetShapeXmaLoopSubframeEnd
(
    _Inout_ SHAPE_XMA_CONTEXT* context,
    // Context to modify

    UINT32 subframeNumber
    // Sub-frame number of loop end, inclusive
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (subframeNumber > SHAPE_XMA_MAX_LOOP_SUBFRAME_END))
    {
        return E_INVALIDARG;
    }
#endif

    context->loopSubframeEnd = subframeNumber;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the sub-frame number of loop end point, inclusive
inline UINT32
GetShapeXmaLoopSubframeEnd
(
    _In_ const SHAPE_XMA_CONTEXT* context
    // Context to query
    )
{
    SHAPE_ASSERT(context != nullptr);
    return context->loopSubframeEnd;
}

//------------------------------------------------------------------------------
// Sets the XMA context sub-frame skip (number of frames to skip before decoding)
inline HRESULT 
SetShapeXmaLoopSubframeSkip
(
    _Inout_ SHAPE_XMA_CONTEXT* context,
    // Context to modify

    UINT32 numSubframes
    // Number of frames to skip before decoding and outputing data atht the loop start point
    // must be one of the following values: SHAPE_XMA_VALID_LOOPSUBFRAMESKIP  { 0, 1, 2, 3, 4 }
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION

    if(context == nullptr)
    {
        return E_INVALIDARG;
    }
    UINT32 validLoopSubframeSkip[] = SHAPE_XMA_VALID_LOOPSUBFRAMESKIP;
    for(size_t i = 0; i < sizeof(validLoopSubframeSkip) / sizeof(validLoopSubframeSkip[0]); ++i)
    {
        if(numSubframes == validLoopSubframeSkip[i])
        {
            context->loopSubframeSkip = numSubframes;
            return S_OK;
        }
    }
    return E_INVALIDARG;

#else

    context->loopSubframeSkip = numSubframes;
    return S_OK;

#endif
}

//------------------------------------------------------------------------------
// Gets the XMA context sub-frame skip (number of frames to skip before decoding)
inline UINT32
GetShapeXmaLoopSubframeSkip
(
    _In_ const SHAPE_XMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->loopSubframeSkip;
}

//------------------------------------------------------------------------------
// Sets the number of sub-frames to decode each pass
inline HRESULT 
SetShapeXmaNumSubframesToDecode
(
    _Inout_ SHAPE_XMA_CONTEXT* context,
    // Context to modify

    UINT32 numSubframes
    // Number of sub-frames to decode each pass
    // Must be one of the following values: SHAPE_XMA_VALID_NUMSUBFRAMEDECODE { 1, 2, 4, 8 }
    )
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION

    if(context == nullptr)
    {
        return E_INVALIDARG;
    }
    UINT32 validNumSubframesToDecode[] = SHAPE_XMA_VALID_NUMSUBFRAMEDECODE;
    for(size_t i = 0; i < sizeof(validNumSubframesToDecode) / sizeof(validNumSubframesToDecode[0]); ++i)
    {
        if(numSubframes == validNumSubframesToDecode[i])
        {
            context->numSubframesToDecode = numSubframes;
            return S_OK;
        }
    }
    return E_INVALIDARG;

#else

    context->numSubframesToDecode = numSubframes;
    return S_OK;

#endif
}

//------------------------------------------------------------------------------
// Gets the number of sub-frames to decode each pass
inline UINT32
GetShapeXmaNumSubframesToDecode
(
    _In_ const SHAPE_XMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->numSubframesToDecode;
}

//------------------------------------------------------------------------------
// Sets the number of sub-frames to skip each pass
inline HRESULT
SetShapeXmaNumSubframesToSkip
(
    _Inout_ SHAPE_XMA_CONTEXT* context,
    // Context to modify

    UINT32 numSubframes
    // Number of sub-frames to skip each pass
    // Must be one of the following values: SHAPE_XMA_VALID_NUMSUBFRAMESKIP   { 0, 1, 2, 4 }
    )
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION

    if(context == nullptr)
    {
        return E_INVALIDARG;
    }
    UINT32 validNumSubframesToSkip[] = SHAPE_XMA_VALID_NUMSUBFRAMESKIP;
    for(size_t i = 0; i < sizeof(validNumSubframesToSkip) / sizeof(validNumSubframesToSkip[0]); ++i)
    {
        if(numSubframes == validNumSubframesToSkip[i])
        {
            context->numSubframesToSkip = numSubframes;
            return S_OK;
        }
    }
    return E_INVALIDARG;

#else

    context->numSubframesToSkip = numSubframes;
    return S_OK;

#endif
}

//------------------------------------------------------------------------------
// Gets the number of sub-frames to skip each pass
inline UINT32
GetShapeXmaNumSubframesToSkip
(
    _In_ const SHAPE_XMA_CONTEXT* context
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->numSubframesToSkip;
}

//------------------------------------------------------------------------------
// Sets the XMA context sample rate
inline HRESULT
SetShapeXmaSampleRate
(
    _Inout_ SHAPE_XMA_CONTEXT* context,
    // Context to modify
    
    SHAPE_XMA_SAMPLE_RATE sampleRate
    // Sample rate
    )
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if(context == nullptr)
    {
        return E_INVALIDARG;
    }
#endif

    context->sampleRate = (UINT32)sampleRate;
    return S_OK;
}

//------------------------------------------------------------------------------
// Sets the XMA context sample rate
inline HRESULT
SetShapeXmaSampleRate
(
    _Inout_ SHAPE_XMA_CONTEXT* context,
    // Context to modify
    
    UINT32 sampleRate
    // Sample rate
    )
{
    if(context == nullptr)
    {
        return E_INVALIDARG;
    }
    if(sampleRate <= 24000)
    {
        context->sampleRate = SHAPE_XMA_SAMPLE_RATE_24K;
    }
    else if(sampleRate <= 32000)
    {
        context->sampleRate = SHAPE_XMA_SAMPLE_RATE_32K;
    }
    else if(sampleRate <= 44100)
    {
        context->sampleRate = SHAPE_XMA_SAMPLE_RATE_44_1K;
    }
    else
    {
        context->sampleRate = SHAPE_XMA_SAMPLE_RATE_48K;
    }
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the XMA context sample rate
inline SHAPE_XMA_SAMPLE_RATE
GetShapeXmaSampleRate
(
    _In_ const SHAPE_XMA_CONTEXT* context
    // Context to query
)
{
    return (SHAPE_XMA_SAMPLE_RATE)context->sampleRate;
}

//------------------------------------------------------------------------------
// Sets the XMA context number of channels
inline HRESULT
SetShapeXmaNumChannels
(
    _Inout_ SHAPE_XMA_CONTEXT* context,
    // Context to modify
    
    UINT32 numChannels
    // Number of channels
    )
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (numChannels > SHAPE_XMA_MAX_NUM_CHANNELS))
    {
        return E_INVALIDARG;
    }
#endif

    context->numChannels = numChannels - 1;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the XMA context number of channels
inline UINT32
GetShapeXmaNumChannels
(
    _In_ const SHAPE_XMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->numChannels + 1;
}

//------------------------------------------------------------------------------
// Sets the XMA context valid output buffer flag
inline HRESULT
SetShapeXmaOutputBufferValid
(
    _Inout_ SHAPE_XMA_CONTEXT* context,
    // Context to modify
    
    bool valid
    // True if valid, false otherwise
    )
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if(context == nullptr)
    {
        return E_INVALIDARG;
    }
#endif

    context->validWrite = valid ? 1u : 0u;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the XMA contest output buffer valid flag
inline bool
GetShapeXmaOutputBufferValid
(
    _In_ const SHAPE_XMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->validWrite != 0;
}

//------------------------------------------------------------------------------
// Sets the XMA context input buffer read offset
inline HRESULT
SetShapeXmaInputBufferReadOffset
(
    _Inout_ SHAPE_XMA_CONTEXT* context, 
    // Context to modify

    UINT32 offsetInBits
    // Offset in bits
    )
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (offsetInBits > SHAPE_XMA_MAX_INPUT_BUFFER_READ_OFFSET))
    {
        return E_INVALIDARG;
    }
#endif

    context->offsetRead = offsetInBits;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the XMA context input buffer read offset (in bits)
inline UINT32
GetShapeXmaInputBufferReadOffset
(
    _In_ const SHAPE_XMA_CONTEXT* context
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->offsetRead;
}

//------------------------------------------------------------------------------
// Gets the XMA context error status (see XmaErrorStatus_* for flags)
inline UINT32
GetShapeXmaErrorStatus
(
    _In_ const SHAPE_XMA_CONTEXT* context
    // Context to query
    )
{
    SHAPE_ASSERT(context != nullptr);
    return context->errorStatus;
}

//------------------------------------------------------------------------------
// Gets a flag the indicates if an error has been set
// If true, call GetShapeXmaErrorStatus for the error code(s)
//------------------------------------------------------------------------------
inline bool
GetShapeXmaErrorSet
(
    _In_ const SHAPE_XMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->errorSet != 0;
}

//------------------------------------------------------------------------------
// Sets the XMA context loop start offset
inline HRESULT
SetShapeXmaLoopStartOffset
(
    _Inout_ SHAPE_XMA_CONTEXT* context,
    // Context to modify
    
    UINT32 offset
    // Offset in bits
    )
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (offset > SHAPE_XMA_MAX_LOOP_START_OFFSET))
    {
        return E_INVALIDARG;
    }
#endif

    context->loopStartOffset = offset;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the XMA context loop start offset in bits
inline UINT32
GetShapeXmaLoopStartOffset
(
    _In_ const SHAPE_XMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->loopStartOffset;
}

//------------------------------------------------------------------------------
// Gets the XMA context parser error flag
// If true, call GetShapeXmaParserErrorStatus
inline bool
GetShapeXmaParserErrorSet
(
    _In_ const SHAPE_XMA_CONTEXT* context
    // Context to query
    )
{
    SHAPE_ASSERT(context != nullptr);
    return context->parserErrorSet != 0;
}

//------------------------------------------------------------------------------
// Gets the XMA context parser error status
// Parser error status (see XmaParserErrorStatus_*)
inline UINT32
GetShapeXmaParserErrorStatus
(
    _In_ const SHAPE_XMA_CONTEXT* context
    // Context to query
    )
{
    SHAPE_ASSERT(context != nullptr);
    return context->parserErrorStatus;
}

//------------------------------------------------------------------------------
// Sets the XMA context loop end offset
inline HRESULT
SetShapeXmaLoopEndOffset
(
    _Inout_ SHAPE_XMA_CONTEXT* context,
    // Context to modify

    UINT32 offset
    // Offset in bits
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (offset > SHAPE_XMA_MAX_LOOP_END_OFFSET))
    {
        return E_INVALIDARG;
    }
#endif

    context->loopEndOffset = offset;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the XMA context loop end offset in bits
inline UINT32
GetShapeXmaLoopEndOffset
(
    _In_ const SHAPE_XMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->loopEndOffset;
}

//------------------------------------------------------------------------------
// Sets the XMA context packet meta data
inline HRESULT
SetShapeXmaPacketMetadata
(
    _Inout_ SHAPE_XMA_CONTEXT* context, 
    // Context to modify

    UINT32 metadata
    // Meta data
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (metadata > SHAPE_XMA_MAX_METADATA))
    {
        return E_INVALIDARG;
    }
#endif

    context->packetMetaData = metadata;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the XMA context packet meta data
inline UINT32
GetShapeXmaPacketMetadata
(
    _In_ const SHAPE_XMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->packetMetaData;
}

//------------------------------------------------------------------------------
// Sets the XMA context current input buffer
inline HRESULT 
SetShapeXmaCurrentInputBuffer
(
    _Inout_ SHAPE_XMA_CONTEXT* context,
    // Context to modify
    
    UINT32 currentBuffer
    // Current buffer (0 or 1)
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (currentBuffer > 1))
    {
        return E_INVALIDARG;
    }
#endif

    context->currentBuffer = currentBuffer;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the XMA context current input buffer
inline UINT32
GetShapeXmaCurrentInputBuffer
(
    _In_ const SHAPE_XMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->currentBuffer;
}

//------------------------------------------------------------------------------
// Sets the XMA context input buffer 0
inline HRESULT
SetShapeXmaInputBuffer0
(
    _Inout_ SHAPE_XMA_CONTEXT* context, 
    // Context to modify

    _In_ const void* buffer
    // Audio buffer (must be 2048 byte aligned - lower 11 bits are 0)
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       ((buffer != nullptr) && 
        !ApuIsVirtualAddressValid(buffer, SHAPE_XMA_INPUT_BUFFER_ALIGNMENT)))
    {
        return E_INVALIDARG;
    }
#endif

    context->ptrRead0 = ApuMapVirtualAddress(buffer);
    return S_OK;
}

//------------------------------------------------------------------------------
// Sets the XMA context input buffer 0
inline HRESULT
SetShapeXmaInputBuffer0
(
    _Inout_ SHAPE_XMA_CONTEXT* context, 
    // Context to modify

    _In_ APU_ADDRESS buffer
    // Audio buffer (must be 2048 byte aligned - lower 11 bits are 0)
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) || ((buffer & (SHAPE_XMA_INPUT_BUFFER_ALIGNMENT - 1)) != 0))
    {
        return E_INVALIDARG;
    }
#endif

    context->ptrRead0 = (UINT32)buffer;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the XMA context input buffer 0
inline void*
GetShapeXmaInputBuffer0
(
    _In_ const SHAPE_XMA_CONTEXT* context
    // Context to query
    )
{
    SHAPE_ASSERT(context != nullptr);
    return ApuMapApuAddress(context->ptrRead0);
}

//------------------------------------------------------------------------------
// Sets the XMA context input buffer 1
inline HRESULT
SetShapeXmaInputBuffer1
(
    _Inout_ SHAPE_XMA_CONTEXT* context,
    // Context to modify

    _In_ const void* buffer
    // Audio buffer (must be 2048 byte aligned - lower 11 bits are 0)
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       ((buffer != nullptr) && 
       !ApuIsVirtualAddressValid(buffer, SHAPE_XMA_INPUT_BUFFER_ALIGNMENT)))
    {
        return E_INVALIDARG;
    }
#endif

    context->ptrRead1 = ApuMapVirtualAddress(buffer);
    return S_OK;
}

//------------------------------------------------------------------------------
// Sets the XMA context input buffer 1
inline HRESULT
SetShapeXmaInputBuffer1
(
    _Inout_ SHAPE_XMA_CONTEXT* context,
    // Context to modify

    _In_ APU_ADDRESS buffer
    // Audio buffer (must be 2048 byte aligned - lower 11 bits are 0)
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) || ((buffer & (SHAPE_XMA_INPUT_BUFFER_ALIGNMENT - 1)) != 0))
    {
        return E_INVALIDARG;
    }
#endif

    context->ptrRead1 = (UINT32)buffer;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the XMA context input buffer 1
inline void*
GetShapeXmaInputBuffer1
(
    _In_ const SHAPE_XMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return ApuMapApuAddress(context->ptrRead1);
}

//------------------------------------------------------------------------------
// Sets the XMA context output buffer
inline HRESULT
SetShapeXmaOutputBuffer
(
    _Inout_ SHAPE_XMA_CONTEXT* context,
    // Context to modify
    
    _In_ void* buffer
    // Output buffer (must be 64 byte aligned)
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) || (buffer == nullptr) ||
       !ApuIsVirtualAddressValid(buffer, SHAPE_XMA_OUTPUT_BUFFER_ALIGNMENT))
    {
        return E_INVALIDARG;
    }
#endif

    context->ptrWrite = ApuMapVirtualAddress(buffer);
    return S_OK;
}

//------------------------------------------------------------------------------
// Sets the XMA context output buffer
inline HRESULT
SetShapeXmaOutputBuffer
(
    _Inout_ SHAPE_XMA_CONTEXT* context,
    // Context to modify
    
    _In_ APU_ADDRESS buffer
    // Output buffer (must be 64 byte aligned)
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) || (buffer == 0) || ((buffer & (SHAPE_XMA_OUTPUT_BUFFER_ALIGNMENT - 1)) != 0))
    {
        return E_INVALIDARG;
    }
#endif

    context->ptrWrite = (UINT32)buffer;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the XMA context output buffer
inline void*
GetShapeXmaOutputBuffer
(
    _In_ const SHAPE_XMA_CONTEXT* context   
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return ApuMapApuAddress(context->ptrWrite);
}

//------------------------------------------------------------------------------
// Sets the XMA context overlap add buffer
inline HRESULT
SetShapeXmaOverlapAddBuffer
(
    _Inout_ SHAPE_XMA_CONTEXT* context,
    // Context to modify
    
    _In_ void* buffer
    // Overlap add buffer (128 byte aligned - lower 7 bits are 0)
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) || (buffer == nullptr) ||
       !ApuIsVirtualAddressValid(buffer, SHAPE_XMA_OVERLAP_ADD_BUFFER_ALIGNMENT))
    {
        return E_INVALIDARG;
    }
#endif

    context->ptrOverlapAdd = ApuMapVirtualAddress(buffer);
    return S_OK;
}

//------------------------------------------------------------------------------
// Sets the XMA context overlap add buffer
inline HRESULT
SetShapeXmaOverlapAddBuffer
(
    _Inout_ SHAPE_XMA_CONTEXT* context,
    // Context to modify
    
    _In_ APU_ADDRESS buffer
    // Overlap add buffer (128 byte aligned - lower 7 bits are 0)
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) || (buffer == 0) || ((buffer & (SHAPE_XMA_OVERLAP_ADD_BUFFER_ALIGNMENT - 1)) != 0))
    {
        return E_INVALIDARG;
    }
#endif

    context->ptrOverlapAdd = (UINT32)buffer;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the XMA context overlap add buffer
inline void*
GetShapeXmaOverlapAddBuffer
(
    _In_ const SHAPE_XMA_CONTEXT* context   // Context
)
{
    SHAPE_ASSERT(context != nullptr);
    return ApuMapApuAddress(context->ptrOverlapAdd);
}

//------------------------------------------------------------------------------
// Sets the XMA context read offset into the output buffer
inline HRESULT
SetShapeXmaOutputBufferReadOffset
(
    _Inout_ SHAPE_XMA_CONTEXT* context,
    // Context to modify
    
    UINT32 offset
    // Offset in bytes (must be a multiple of 256 bytes)
)
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if((context == nullptr) ||
       (offset & SHAPE_XMA_OUTPUT_BUFFER_READ_OFFSET_MASK))
    {
        return E_INVALIDARG;
    }
#endif

    context->writeBufferOffsetRead = offset >> SHAPE_XMA_OUTPUT_BUFFER_READ_OFFSET_BITS;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the XMA context read offset into the output buffer
inline UINT32
GetShapeXmaOutputBufferReadOffset
(
    _In_ const SHAPE_XMA_CONTEXT* context
)
{
    return context->writeBufferOffsetRead << SHAPE_XMA_OUTPUT_BUFFER_READ_OFFSET_BITS;
}

//------------------------------------------------------------------------------
// Sets the XMA context stop when done flag
inline HRESULT 
SetShapeXmaStopWhenDone
(
    _Inout_ SHAPE_XMA_CONTEXT* context,
    // Context to modify 

    bool stopWhenDone
    // True to stop when done, false otherwise
    )
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if(context == nullptr)
    {
        return E_INVALIDARG;
    }
#endif

    context->stopWhenDone = stopWhenDone ? 1u : 0u;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the XMA context stop when done flag
inline bool
GetShapeXmaStopWhenDone
(
    _In_ const SHAPE_XMA_CONTEXT* context   
    // Context to modify
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->stopWhenDone;
}

//------------------------------------------------------------------------------
// Sets the XMA context interrupt when done flag
inline HRESULT
SetShapeXmaInterruptWhenDone
(
    _Inout_ SHAPE_XMA_CONTEXT* context,
    // Context to modify

    bool interruptWhenDone
    // True to interrupt when done, false otherwise
    )
{
#ifndef NO_SHAPE_CONTEXT_VALIDATION
    if(context == nullptr)
    {
        return E_INVALIDARG;
    }
#endif

    context->interruptWhenDone = interruptWhenDone ? 1u : 0u;
    return S_OK;
}

//------------------------------------------------------------------------------
// Gets the XMA context interrupt when done flag
inline bool
GetShapeXmaInterruptWhenDone
(
    _In_ const SHAPE_XMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);
    return context->interruptWhenDone != 0;
}

//------------------------------------------------------------------------------
// Get number of bytes available for reading in the output buffer
inline UINT32
GetShapeXmaOutputBufferNumBytesAvailable
( 
    _In_ const SHAPE_XMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);

    UINT32 readOffset = GetShapeXmaOutputBufferReadOffset(context);
    UINT32 writeOffset = GetShapeXmaOutputBufferWriteOffset(context);

    if(readOffset > writeOffset)
    {
        return writeOffset + (GetShapeXmaOutputBufferSize(context) - readOffset);
    }
    else if(writeOffset > readOffset)
    {
        return writeOffset - readOffset;
    }
    else if(!GetShapeXmaOutputBufferValid(context))
    {
        return GetShapeXmaOutputBufferSize(context);
    }

    return 0;
}

//------------------------------------------------------------------------------
// Get number of frames available for reading in the output buffer
inline UINT32
GetShapeXmaOutputBufferNumFramesAvailable
( 
    _In_ const SHAPE_XMA_CONTEXT* context
    // Context to query
)
{
    SHAPE_ASSERT(context != nullptr);

    UINT32 readOffset = context->writeBufferOffsetRead;
    UINT32 writeOffset = context->offsetWrite;

    if(readOffset > writeOffset)
    {
        return writeOffset + (context->sizeWrite - readOffset);
    }
    else if(writeOffset > readOffset)
    {
        return writeOffset - readOffset;
    }
    else if(!GetShapeXmaOutputBufferValid(context))
    {
        return context->sizeWrite;
    }

    return 0;
}

#endif // #ifndef SHAPE_XMA_CONTEXT_H
