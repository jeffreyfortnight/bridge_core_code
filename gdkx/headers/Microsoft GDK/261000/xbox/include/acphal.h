/*++

Copyright (C) Microsoft Corporation.  All rights reserved.

Module Name:
    AcpHal.h

Abstract:

    ACP public and private interfaces, functions, data types

    ACP, or Audio Control Processor, is the core that manages the 
    SHAPE (Scalable Hardware Audio Processing Engine) and XMA (Xbox Media Audio)
    hardware.

--*/

#pragma once
#ifndef ACP_HAL_H
#define ACP_HAL_H

#include <sal.h>
#include <basetyps.h>

#include "Apu.h"
#include "ShapeContexts.h"
#include "ShapeSrcContext.h"
#include "ShapeEqCompContext.h"
#include "ShapeFiltVolContext.h"
#include "ShapeDmaContext.h"
#include "ShapePcmContext.h"
#include "ShapeXmaContext.h"
#include "ShapeFlowgraph.h"

#pragma pack(push)
#pragma pack(1)

////////////////////////////////////////////////////////////////////////////////
// ACP Errors
////////////////////////////////////////////////////////////////////////////////

#define FACILITY_ACP 0xAC8
#define ACPERROR(n) MAKE_HRESULT(SEVERITY_ERROR, FACILITY_ACP, n)

#define ACP_E_ALREADY_ALLOCATED             ACPERROR(0x001) // The data was already allocated
#define ACP_E_NOT_ALLOCATED                 ACPERROR(0x002) // The data was not allocated
#define ACP_E_QUEUE_FULL                    ACPERROR(0x003) // The queue is full
#define ACP_E_INVALID_COMMAND               ACPERROR(0x004) // The command is invalid
#define ACP_E_MESSAGE_ALREADY_REGISTERED    ACPERROR(0x005) // The message is already registered
#define ACP_E_MESSAGE_NOT_REGISTERED        ACPERROR(0x006) // The message is not registered
#define ACP_E_INVALID_FLOWGRAPH             ACPERROR(0x007) // The flowgraph is invalid
#define ACP_E_INVALID_CONTEXT_DATA          ACPERROR(0x008) // The context data is invalid
#define ACP_E_ALREADY_CONNECTED             ACPERROR(0x009) // Already connected to the ACP
#define ACP_E_NOT_CONNECTED                 ACPERROR(0x00a) // Not connected to the ACP
#define ACP_E_INVALID_MESSAGE_TYPE          ACPERROR(0x00b) // Invalid message type
#define ACP_E_INVALID_XMA_CONTEXT           ACPERROR(0x00c) // Invalid XMA context index
#define ACP_E_ALREADY_REGISTERED            ACPERROR(0x00d) // Already registered
#define ACP_E_NOT_REGISTERED                ACPERROR(0x00e) // Not registered
#define ACP_E_XMA_PARSER_ERROR              ACPERROR(0x00f) // XMA parser error (additional data contains XMA context index)
#define ACP_E_STILL_CONNECTED               ACPERROR(0x010) // An operation was attempted that cannot be made with connected to the ACP
#define ACP_E_INVALID_COMMAND_TYPE          ACPERROR(0x011) // The command type is not valid
#define ACP_E_CORE_UNHANDLED_EXCEPTION      ACPERROR(0x012) // The core has crashed due to an unhandled exception


////////////////////////////////////////////////////////////////////////////////
// ACP Enumerations
////////////////////////////////////////////////////////////////////////////////

// Command sent from CPU to ACP
enum ACP_COMMAND_TYPE
{
    ACP_COMMAND_TYPE_LOAD_SHAPE_FLOWGRAPH = 1,    // Load a new flow graph and process it (data: ACP_COMMAND_LOAD_SHAPE_FLOWGRAPH)
    ACP_COMMAND_TYPE_REGISTER_MESSAGE,            // Registers for one or more messages (data: ACP_COMMAND_MESSAGE)
    ACP_COMMAND_TYPE_UNREGISTER_MESSAGE,          // Unregisters one or more messages (data: ACP_COMMAND_MESSAGE)
    ACP_COMMAND_TYPE_START_FLOWGRAPH,             // Start processing the flowgraph (data: none)
    ACP_COMMAND_TYPE_ENABLE_XMA_CONTEXT,          // Enables an XMA context (data: ACP_COMMAND_ENABLE_OR_DISABLE_XMA_CONTEXT)
    ACP_COMMAND_TYPE_ENABLE_XMA_CONTEXTS,         // Enables a block XMA of contexts (data: ACP_COMMAND_ENABLE_OR_DISABLE_XMA_CONTEXTS)
    ACP_COMMAND_TYPE_DISABLE_XMA_CONTEXT,         // Disables an XMA context (data: ACP_COMMAND_ENABLE_OR_DISABLE_XMA_CONTEXT)
    ACP_COMMAND_TYPE_DISABLE_XMA_CONTEXTS,        // Disables a block of XMA contexts (data: ACP_COMMAND_ENABLE_OR_DISABLE_XMA_CONTEXTS)
    ACP_COMMAND_TYPE_UPDATE_SRC_CONTEXT,          // Updates a SRC context (data: ACP_COMMAND_UPDATE_XMA_CONTEXT)
    ACP_COMMAND_TYPE_UPDATE_EQCOMP_CONTEXT,       // Updates an EQ/Comp context (data: ACP_COMMAND_UPDATE_EQCOMP_CONTEXT)
    ACP_COMMAND_TYPE_UPDATE_FILTVOL_CONTEXT,      // Updates a Filt/Vol context (data: ACP_COMMAND_UPDATE_FILTVOL_CONTEXT)
    ACP_COMMAND_TYPE_UPDATE_DMA_CONTEXT,          // Updates a DMA context (data: ACP_COMMAND_UPDATE_DMA_CONTEXT)
    ACP_COMMAND_TYPE_UPDATE_PCM_CONTEXT,          // Updates a PCM context (data: ACP_COMMAND_UPDATE_PCM_CONTEXT)
    ACP_COMMAND_TYPE_UPDATE_XMA_CONTEXT,          // Updates a XMA context (data: ACP_COMMAND_UPDATE_XMA_CONTEXT)
    ACP_COMMAND_TYPE_INCREMENT_DMA_WRITE_POINTER, // Update a DMA write pointer (data: ACP_COMMAND_INCREMENT_DMA_POINTER)
    ACP_COMMAND_TYPE_INCREMENT_DMA_READ_POINTER,  // Updates a DMA read pointer (data: ACP_COMMAND_INCREMENT_PCM_WRITE_POINTER)
    ACP_COMMAND_TYPE_INCREMENT_PCM_WRITE_POINTER, // Updates a PCM context write pointer (data: ACP_COMMAND_INCREMENT_XMA_WRITE_BUFFER_OFFSET_READ)
    ACP_COMMAND_TYPE_INCREMENT_XMA_WRITE_BUFFER_OFFSET_READ, // Updates the read offset in an XMA context write buffer (data: ACP_COMMAND_INCREMENT_XMA_WRITE_BUFFER_OFFSET_READ)
    ACP_COMMAND_TYPE_UPDATE_XMA_READ_BUFFER,      // Updates a PCM context write pointer (data: ACP_COMMAND_UPDATE_XMA_READ_BUFFER)
    ACP_COMMAND_TYPE_UPDATE_ALL_CONTEXTS,         // Updates blocks of contexts (data: ACP_COMMAND_UPDATE_ALL_CONTEXTS)
    ACP_COMMAND_TYPE_UPDATE_SRC_CONTEXTS,         // Updates a block of SRC contexts (data: ACP_COMMAND_UPDATE_CONTEXTS)
    ACP_COMMAND_TYPE_UPDATE_EQCOMP_CONTEXTS,      // Updates a block of EQ/Comp contexts (data: ACP_COMMAND_UPDATE_CONTEXTS)
    ACP_COMMAND_TYPE_UPDATE_FILTVOL_CONTEXTS,     // Updates a block of Filt/Vol contexts (data: ACP_COMMAND_UPDATE_CONTEXTS)
    ACP_COMMAND_TYPE_UPDATE_DMA_READ_CONTEXTS,    // Updates a block of DMA read contexts (data: ACP_COMMAND_UPDATE_CONTEXTS)
    ACP_COMMAND_TYPE_UPDATE_DMA_WRITE_CONTEXTS,   // Updates a block of DMA write contexts (data: ACP_COMMAND_UPDATE_CONTEXTS)
    ACP_COMMAND_TYPE_UPDATE_PCM_CONTEXTS,         // Updates a block of PCM contexts (data: ACP_COMMAND_UPDATE_CONTEXTS)
    ACP_COMMAND_TYPE_UPDATE_XMA_CONTEXTS,         // Updates a block of XMA contexts (data: ACP_COMMAND_UPDATE_CONTEXTS)

    ACP_COMMAND_TYPE_COUNT = ACP_COMMAND_TYPE_UPDATE_XMA_CONTEXTS // Count of command types (not an actual command)
};

enum ACP_SUBMIT_COMMAND_TYPE
{
    ACP_COMMAND_IGNORE_COMPLETION = 0,
    ACP_COMMAND_WAIT_FOR_COMPLETION = 1
};


// Message sent from ACP to CPU
enum ACP_MESSAGE_TYPE
{
    ACP_MESSAGE_TYPE_AUDIO_FRAME_START    = 0x01, // Start of an audio frame (message: ACP_MESSAGE::audioFrameStart - ACP_MESSAGE_AUDIO_FRAME_START)
    ACP_MESSAGE_TYPE_FLOWGRAPH_COMPLETED  = 0x02, // Current flowgraph has completed (message: ACP_MESSAGE::flowgraphCompleted - ACP_MESSAGE_FLOWGRAPH_COMPLETED)
    ACP_MESSAGE_TYPE_SRC_BLOCKED          = 0x04, // SRC context is blocked waiting for source data (message: ACP_MESSAGE::shapeCommandBlocked - ACP_MESSAGE_SHAPE_COMMAND_BLOCKED)
    ACP_MESSAGE_TYPE_DMA_BLOCKED          = 0x08, // DMA context is blocked waiting for source data (or a full output buffer) (message: ACP_MESSAGE::shapeCommandBlocked - ACP_MESSAGE_SHAPE_COMMAND_BLOCKED)
    ACP_MESSAGE_TYPE_COMMAND_COMPLETED    = 0x10, // An ACP command completed (will only notify for commands with non-zero CommandIds) (message: ACP_MESSAGE::commandCompleted - ACP_MESSAGE_COMMAND_COMPLETED)
    ACP_MESSAGE_TYPE_FLOWGRAPH_TERMINATED = 0x20, // The current flowgraph was terminated (message: ACP_MESSAGE::flowgraphTerminated - ACP_MESSAGE_FLOWGRAPH_TERMINATED)
    ACP_MESSAGE_TYPE_ERROR                = 0x40, // An error occurred (message: ACP_MESSAGE::flowgraphTerminated - ACP_MESSAGE_FLOWGRAPH_TERMINATED)
    ACP_MESSAGE_TYPE_DISCONNECTED         = 0x80, // Disconnected from the ACP (no data associated with this message) (message: none)

    ACP_MESSAGE_TYPE_MASK                 = 0xff  // Mask of all messages (not an actual message)
};


// Reasons a flowgraph was terminated before completing
enum ACP_FLOWGRAPH_TERMINATED_REASON
{
    ACP_FLOWGRAPH_TERMINATED_REASON_INVALID_GRAPH,  // The graph was invalid
    ACP_FLOWGRAPH_TERMINATED_TIME_EXCEEDED,         // A persistent graph did not completed before the end of the audio frame
    ACP_FLOWGRAPH_TERMINATED_DISCONNECT             // The client disconnected before the graph could complete
};

////////////////////////////////////////////////////////////////////////////////
// ACP Command structures
////////////////////////////////////////////////////////////////////////////////

// Command to load a flowgraph
// Used by the following commands:
//    ACP_COMMAND_TYPE_LOAD_SHAPE_FLOWGRAPH
struct ACP_COMMAND_LOAD_SHAPE_FLOWGRAPH
{
    UINT32      numCommands;    // Number of commands in the flowgraph
    APU_ADDRESS flowgraph;      // Flowgraph to load
    UINT32      persist;        // 1 == persist over multiple frames, 0 == process once and discard
    UINT32      waitForStart;   // 1 == wait for a start command before processing, 0 == process immediately
};

// Command to register or unregister a message
// Used by the following commands: 
//    ACP_COMMAND_TYPE_REGISTER_MESSAGE
//    ACP_COMMAND_TYPE_UNREGISTER_MESSAGE
struct ACP_COMMAND_MESSAGE
{
    UINT32 message; // ACP_MESSAGE_TYPE - Message type to register or unregister
};

// Command to update an SRC context
// Used by the following commands: 
//    ACP_COMMAND_TYPE_UPDATE_SRC_CONTEXT
struct ACP_COMMAND_UPDATE_SRC_CONTEXT
{
    UINT32      contextIndex;  // Index of context to update
    UINT32      updateMask;    // Update mask (see SHAPE_SRC_UPDATE_* in ShapeSrcContext.h)
    APU_ADDRESS contextData;   // Context data to use for update
};

// Command to update a XMA context
// Used by the following commands: 
//    ACP_COMMAND_TYPE_UPDATE_XMA_CONTEXT
struct ACP_COMMAND_UPDATE_XMA_CONTEXT
{
    UINT32      contextIndex;  // Index of context to update
    UINT32      updateMask;    // Update mask (see SHAPE_XMA_UPDATE_* in ShapeXmaContext.h)
    APU_ADDRESS contextData;   // Context data to use for update
};

// Command to enable a XMA context
// Used by the following commands: 
//    ACP_COMMAND_TYPE_ENABLE_XMA_CONTEXT
//    ACP_COMMAND_TYPE_DISABLE_XMA_CONTEXT
struct ACP_COMMAND_ENABLE_OR_DISABLE_XMA_CONTEXT
{
    UINT32 contextIndex;
};

// Command to enable / disable a series of XMA contexts-
// Used by the following commands: 
//    ACP_COMMAND_TYPE_ENABLE_XMA_CONTEXTS
//    ACP_COMMAND_TYPE_DISABLE_XMA_CONTEXTS
static const UINT32 SHAPE_NUM_XMA_CONTEXT_BITFIELDS = SHAPE_NUM_XMA_HW_CONTEXTS / 32;
static const UINT32 SHAPE_XMA_CONTEXT_INDEX_SHIFT   = 5;
static const UINT32 SHAPE_XMA_CONTEXT_BIT_MASK      = 0x0000001f;
struct ACP_COMMAND_ENABLE_OR_DISABLE_XMA_CONTEXTS
{
    UINT32 context[SHAPE_NUM_XMA_CONTEXT_BITFIELDS]; // Bit field of contexts: 
                                                     // array index = contextIndex >> SHAPE_XMA_CONTEXT_INDEX_SHIFT
                                                     // bit field mask = 1 << (contextIndex & SHAPE_XMA_CONTEXT_BIT_MASK)

    // If the entire array is initialized to zero, you can set the bit for each context index using the following:
    // context[contextIndex >> SHAPE_XMA_CONTEXT_INDEX_SHIFT] |= 1 << (contextIndex & SHAPE_XMA_CONTEXT_BIT_MASK);
};

// Command to update a PCM context
// Used by the following commands: 
//    ACP_COMMAND_TYPE_UPDATE_PCM_CONTEXT
struct ACP_COMMAND_UPDATE_PCM_CONTEXT
{
    UINT32      contextIndex;  // Index of context to update
    UINT32      updateMask;    // Update mask (see SHAPE_PCM_UPDATE_* in ShapePcmContext.h)
    APU_ADDRESS contextData;   // Context data to use for update
};

// Command to update an EQ/Comp context
// Used by the following commands: 
//    ACP_COMMAND_TYPE_UPDATE_EQCOMP_CONTEXT
struct ACP_COMMAND_UPDATE_EQCOMP_CONTEXT
{
    UINT32      contextIndex;   // Index of context to update
    UINT32      updateMask;     // Update mask (see SHAPE_EQCOMP_UPDATE_* in ShapeEqCompContext.h)
    APU_ADDRESS contextData;    // Context data to use for update
};

// Command to update a Filt/Vol context
// Used by the following commands: 
//    ACP_COMMAND_TYPE_UPDATE_FILTVOL_CONTEXT
struct ACP_COMMAND_UPDATE_FILTVOL_CONTEXT
{
    UINT32      contextIndex; // Index of context to update
    UINT32      updateMask;   // Update mask (see SHAPE_FILTVOL_UPDATE_* in ShapeFiltVolContext.h)
    APU_ADDRESS contextData;   // Context data to use for update
};

// Command to update a DMA context
// Used by the following commands: 
//    ACP_COMMAND_TYPE_UPDATE_DMA_CONTEXT
struct ACP_COMMAND_UPDATE_DMA_CONTEXT
{
    UINT32      contextIndex;  // Index of context to update
    UINT32      updateMask;    // Update mask (see SHAPE_DMA_UPDATE_* in ShapeDmaContext.h)
    APU_ADDRESS contextData;   // Context data to use for update
};

// Command to update a DMA pointer
// Used by the following commands: 
//    ACP_COMMAND_TYPE_INCREMENT_DMA_WRITE_POINTER
//    ACP_COMMAND_TYPE_INCREMENT_DMA_READ_POINTER
struct ACP_COMMAND_INCREMENT_DMA_POINTER
{
    UINT32 contextIndex;    // Index of context to update
    UINT32 increment;       // Amount to increment the pointer
};

// Command to update a PCM write pointer
// Used by the following commands: 
//    ACP_COMMAND_TYPE_INCREMENT_PCM_WRITE_POINTER
struct ACP_COMMAND_INCREMENT_PCM_WRITE_POINTER
{
    UINT32 contextIndex;    // Index of context to update
    UINT32 increment;       // Amount to increment the pointer
};

// Command to Update the read offset in an XMA context write buffer
// Used by the following commands: 
//    ACP_COMMAND_TYPE_INCREMENT_XMA_WRITE_BUFFER_OFFSET_READ
struct ACP_COMMAND_INCREMENT_XMA_WRITE_BUFFER_OFFSET_READ
{
    UINT32 contextIndex;    // Index of context to update
    UINT32 increment;       // Amount to increment the pointer
};

// Command to update a XMA read buffer
// Used by the following commands: 
//    ACP_COMMAND_TYPE_UPDATE_XMA_READ_BUFFER
struct ACP_COMMAND_UPDATE_XMA_READ_BUFFER
{
    UINT32      contextIndex;   // Index of context to update
    UINT32      bufferIndex;    // 0 == input buffer 0, 1 == input buffer 1
    UINT32      bufferSize;     // Size of buffer in 2KB blocks
    UINT32      changeSize;     // 0 == keep original size, 1 == use new size
    UINT32      changeAddress;  // 0 == keep original buffer address, 1 == use new buffer address
    APU_ADDRESS bufferAddress;  // 2KB aligned
};

// Command to update arrays of all SHAPE context types
// Used by the following commands: 
//    ACP_COMMAND_TYPE_UPDATE_ALL_CONTEXTS
//
// This structure can be defined in one of two ways:
// 1. Direct
//
//    xEntryCount > 0
//    xIndexCount == 0
//    xIndices == <ignored>
//    xEntries == valid physical address (of length entryCount)
//
//    operation:
//        for(i = 0; i < entryCount; ++i)
//        {
//            UpdateContextX(xEntries[i]);
//        }
//
// 2. Indirect
//
//    xEntryCount > 0
//    xIndexCount > 0
//    xEntries == valid physical address (of length max(indices) + 1)
//    xIndices = valid physical address (of length entryCount)
//
//    operation:
//        for(int i = 0; i < indexCount; ++i)
//        {
//            UpdateContextX(xEntries[xIndices[i]]);
//        }
//
struct ACP_COMMAND_UPDATE_ALL_CONTEXTS
{
    UINT32      srcEntryCount;      // Count of SRC entries 
    UINT32      eqCompEntryCount;   // Count of EQ/Comp entries 
    UINT32      filtVolEntryCount;  // Count of Filt/Vol entries 
    UINT32      dmaReadEntryCount;  // Count of DMA read entries
    UINT32      dmaWriteEntryCount; // Count of DMA write entries
    UINT32      pcmEntryCount;      // Count of PCM entries 
    UINT32      xmaEntryCount;      // Count of XMA entries 

    APU_ADDRESS srcEntries;         // Array of ACP_COMMAND_UPDATE_SRC_CONTEXT_ENTRY
    APU_ADDRESS eqCompEntries;      // Array of ACP_COMMAND_UPDATE_EQCOMP_CONTEXT_ENTRY
    APU_ADDRESS filtVolEntries;     // Array of ACP_COMMAND_UPDATE_FILTVOL_CONTEXT_ENTRY
    APU_ADDRESS dmaReadEntries;     // Array of ACP_COMMAND_UPDATE_DMA_READ_CONTEXT_ENTRY
    APU_ADDRESS dmaWriteEntries;    // Array of ACP_COMMAND_UPDATE_DMA_WRITE_CONTEXT_ENTRY
    APU_ADDRESS pcmEntries;         // Array of ACP_COMMAND_UPDATE_PCM_CONTEXT_ENTRY
    APU_ADDRESS xmaEntries;         // Array of ACP_COMMAND_UPDATE_XMA_CONTEXT_ENTRY

    UINT32      srcIndexCount;      // Count of SRC indices
    UINT32      eqCompIndexCount;   // Count of EQ/Comp indices
    UINT32      filtVolIndexCount;  // Count of Filt/Vol indices
    UINT32      dmaReadIndexCount;  // Count of DMA read indices
    UINT32      dmaWriteIndexCount; // Count of DMA write indices
    UINT32      pcmIndexCount;      // Count of PCM indices
    UINT32      xmaIndexCount;      // Count of XMA indices

    APU_ADDRESS srcIndices;         // Array of unsigned 16bit indices into SRC entries
    APU_ADDRESS eqCompIndices;      // Array of unsigned 16bit indices into EQ/Comp entries
    APU_ADDRESS filtVolIndices;     // Array of unsigned 16bit indices into Filt/Vol entries
    APU_ADDRESS dmaReadIndices;     // Array of unsigned 16bit indices into DMA read entries
    APU_ADDRESS dmaWriteIndices;    // Array of unsigned 16bit indices into DMA write entries
    APU_ADDRESS pcmIndices;         // Array of unsigned 16bit indices into PCM entries
    APU_ADDRESS xmaIndices;         // Array of unsigned 16bit indices into XMA entries
};

// Command to update an array of a single SHAPE context type
// Used by the following commands:
//    ACP_COMMAND_TYPE_UPDATE_SRC_CONTEXTS
//    ACP_COMMAND_TYPE_UPDATE_EQCOMP_CONTEXTS
//    ACP_COMMAND_TYPE_UPDATE_FILTVOL_CONTEXTS
//    ACP_COMMAND_TYPE_UPDATE_DMA_READ_CONTEXTS
//    ACP_COMMAND_TYPE_UPDATE_DMA_WRITE_CONTEXTS
//    ACP_COMMAND_TYPE_UPDATE_PCM_CONTEXTS
//    ACP_COMMAND_TYPE_UPDATE_XMA_CONTEXTS
//
// This structure can be defined in one of two ways:
// 1. Direct
//
//    entryCount > 0
//    indexCount == 0
//    indices == <ignored>
//    entries == valid physical address (of length entryCount)
//
//    operation:
//        for(i = 0; i < entryCount; ++i)
//        {
//            UpdateContext(entries[i]);
//        }
//
// 2. Indirect
//
//    entryCount > 0
//    indexCount > 0
//    entries == valid physical address (of length max(indices) + 1)
//    indices = valid physical address (of length entryCount)
//
//    operation:
//        for(int i = 0; i < indexCount; ++i)
//        {
//            UpdateContext(entries[indices[i]]);
//        }
//
struct ACP_COMMAND_UPDATE_CONTEXTS
{
    UINT32      entryCount; // Count of entries
    APU_ADDRESS entries;    // Array of ACP_COMMAND_UPDATE_*_CONTEXT_ENTRY

    UINT32      indexCount; // Count of indices
    APU_ADDRESS indices;    // Array of unsigned 16bit indices into entries
};

// Entry to update SHAPE_SRC_CONTEXT
// Used by ACP_COMMAND_UPDATE_CONTEXTS and ACP_COMMAND_UPDATE_ALL_CONTEXTS
struct ACP_COMMAND_UPDATE_SRC_CONTEXT_ENTRY
{
    UINT32 contextIndex;            // [0, ACP_MAX_NUM_EQCOMP_CONTEXTS)

    UINT32 samplingIncrementTarget; // Replaces existing value (raw 21bit SHAPE_SRC_CONTEXT::samplingIncrement)

    inline void SetPitchTarget(float pitchTarget) // [SHAPE_SRC_MIN_PITCH, SHAPE_SRC_MAX_PITCH]
    {
        samplingIncrementTarget = PitchToShapeSrcSamplingIncrement(pitchTarget);
    }
};

// Entry to update SHAPE_EQCOMP_CONTEXT
// Used by ACP_COMMAND_UPDATE_CONTEXTS and ACP_COMMAND_UPDATE_ALL_CONTEXTS
struct ACP_COMMAND_UPDATE_EQCOMP_CONTEXT_ENTRY
{
    UINT32 contextIndex;            // [0, ACP_MAX_NUM_EQCOMP_CONTEXTS)

    UINT32 eqAB0Target       : 24;  // Replaces existing value (raw 24bit SHAPE_EQCOMP_CONTEXT::eqAB0Target)
    UINT32 eqAB1Target_L     : 8;   // Replaces existing value (raw 8bit SHAPE_EQCOMP_CONTEXT::eqAB1Target_L)

    UINT32 eqAB1Target_H     : 16;  // Replaces existing value (raw 16bit SHAPE_EQCOMP_CONTEXT::eqAB1Target_H)
    UINT32 eqAB2Target_L     : 16;  // Replaces existing value (raw 16bit SHAPE_EQCOMP_CONTEXT::eqAB2Target_L)

    UINT32 eqAB2Target_H     : 8;   // Replaces existing value (raw 8bit SHAPE_EQCOMP_CONTEXT::eqAB2Target_H)
    UINT32 eqAA1Target       : 24;  // Replaces existing value (raw 24bit SHAPE_EQCOMP_CONTEXT::eqAA1Target)

    UINT32 eqAA2Target       : 24;  // Replaces existing value (raw 24bit SHAPE_EQCOMP_CONTEXT::eqAA2Target)
    UINT32 eqBB0Target_L     : 8;   // Replaces existing value (raw 8bit SHAPE_EQCOMP_CONTEXT::eqBB0Target_L)

    UINT32 eqBB0Target_H     : 16;  // Replaces existing value (raw 16bit SHAPE_EQCOMP_CONTEXT::eqBB0Target_H)
    UINT32 eqBB1Target_L     : 16;  // Replaces existing value (raw 16bit SHAPE_EQCOMP_CONTEXT::eqBB1Target_L)

    UINT32 eqBB1Target_H     : 8;   // Replaces existing value (raw 8bit SHAPE_EQCOMP_CONTEXT::eqBB1Target_H)
    UINT32 eqBB2Target       : 24;  // Replaces existing value (raw 24bit SHAPE_EQCOMP_CONTEXT::eqBB2Target)

    UINT32 eqBA1Target       : 24;  // Replaces existing value (raw 24bit SHAPE_EQCOMP_CONTEXT::eqBA1Target)
    UINT32 eqBA2Target_L     : 8;   // Replaces existing value (raw 8bit SHAPE_EQCOMP_CONTEXT::eqBA2Target_L)

    UINT32 eqBA2Target_H     : 16;  // Replaces existing value (raw 16bit SHAPE_EQCOMP_CONTEXT::eqBA2Target_H)
    UINT32 eqCB0Target_L     : 16;  // Replaces existing value (raw 16bit SHAPE_EQCOMP_CONTEXT::eqCB0Target_L)

    UINT32 eqCB0Target_H     : 8;   // Replaces existing value (raw 8bit SHAPE_EQCOMP_CONTEXT::eqCB0Target_H)
    UINT32 eqCB1Target       : 24;  // Replaces existing value (raw 24bit SHAPE_EQCOMP_CONTEXT::eqCB1Target)

    UINT32 eqCB2Target       : 24;  // Replaces existing value (raw 24bit SHAPE_EQCOMP_CONTEXT::eqCB2Target)
    UINT32 eqCA1Target_L     : 8;   // Replaces existing value (raw 8bit SHAPE_EQCOMP_CONTEXT::eqCA1Target_L)

    UINT32 eqCA1Target_H     : 16;  // Replaces existing value (raw 16bit SHAPE_EQCOMP_CONTEXT::eqCA1Target_H)
    UINT32 eqCA2Target_L     : 16;  // Replaces existing value (raw 16bit SHAPE_EQCOMP_CONTEXT::eqCA2Target_L)

    UINT32 eqCA2Target_H     : 8;   // Replaces existing value (raw 8bit SHAPE_EQCOMP_CONTEXT::eqCA2Target_H)
    UINT32                   : 24;
    
    UINT32 compGainTarget;          // Replaces existing value (raw 16bit SHAPE_EQCOMP_CONTEXT::compGainTarget)

    inline void SetRawFilterATargetCoefficients(INT32 a1, INT32 a2, INT32 b0, INT32 b1, INT32 b2)
    {
        eqAA1Target   = ShapeSignedToU24(a1);
        eqAA2Target   = ShapeSignedToU24(a2);
        eqAB0Target   = ShapeSignedToU24(b0);
        eqAB1Target_L = ShapeSignedToLowU8(b1);
        eqAB1Target_H = ShapeSignedToHighU16(b1);
        eqAB2Target_L = ShapeSignedToLowU16(b2);
        eqAB2Target_H = ShapeSignedToHighU8(b2);
    }

    inline void SetRawFilterBTargetCoefficients(INT32 a1, INT32 a2, INT32 b0, INT32 b1, INT32 b2)
    {
        eqBA1Target   = ShapeSignedToU24(a1);
        eqBA2Target_L = ShapeSignedToLowU8(a2);
        eqBA2Target_H = ShapeSignedToHighU16(a2);
        eqBB0Target_L = ShapeSignedToLowU8(b0);
        eqBB0Target_H = ShapeSignedToHighU16(b0);
        eqBB1Target_L = ShapeSignedToLowU16(b1);
        eqBB1Target_H = ShapeSignedToHighU8(b1);
        eqBB2Target   = ShapeSignedToU24(b2);
    }

    inline void SetRawFilterCTargetCoefficients(INT32 a1, INT32 a2, INT32 b0, INT32 b1, INT32 b2)
    {
        eqCA1Target_L = ShapeSignedToLowU8(a1);
        eqCA1Target_H = ShapeSignedToHighU16(a1);
        eqCA2Target_L = ShapeSignedToLowU16(a2);
        eqCA2Target_H = ShapeSignedToHighU8(a2);
        eqCB0Target_L = ShapeSignedToLowU16(b0);
        eqCB0Target_H = ShapeSignedToHighU8(b0);
        eqCB1Target   = ShapeSignedToU24(b1);
        eqCB2Target   = ShapeSignedToU24(b2);
    };

    inline void SetGainTarget(float gainTarget) // Gain target (amplitude, not dB)
    {
        compGainTarget = ShapeUnsignedToU16((UINT32)(gainTarget * SHAPE_Q13));
    }
};

// Entry to update SHAPE_FILTVOL_CONTEXT
// Used by ACP_COMMAND_UPDATE_CONTEXTS and ACP_COMMAND_UPDATE_ALL_CONTEXTS
struct ACP_COMMAND_UPDATE_FILTVOL_CONTEXT_ENTRY
{
    UINT32 contextIndex;    // [0, ACP_MAX_NUM_FILTVOL_CONTEXTS)

    UINT32 gainTarget;      // Replaces existing value (raw 16bit SHAPE_FILTVOL_CONTEXT::gainTarget)
    UINT32 qRecipTarget;    // Replaces existing value (raw 24bit SHAPE_FILTVOL_CONTEXT::qRecipTarget)
    UINT32 fcTarget;        // Replaces existing value (raw 24bit SHAPE_FILTVOL_CONTEXT::fcTarget)

    inline void SetOutputGainTarget(float outputGainTarget) // Output gain target [-2.0, 2.00) amplitude, not dB
    {
        gainTarget = (UINT32)((INT32)(outputGainTarget * SHAPE_Q14)) & 0x0000ffff;
    }

    inline void SetQTarget(float qTarget) // Bandwidth target
    {
        qRecipTarget = (UINT32)((INT32)((1.0f / qTarget) * SHAPE_Q23)) & 0x00ffffff;
    }

    inline void SetFrequencyTarget(float frequencyTarget) // Frequency target [0, 8000] Hz
    {        
        fcTarget = (UINT32)((INT32)(2.0f * (float)sin(M_PI * frequencyTarget / SHAPE_SAMPLE_RATE) * SHAPE_Q24)) & 0x00ffffff;
    }
};

// Entry to update SHAPE_DMA_CONTEXT that reads from a mix buffer
// Used by ACP_COMMAND_UPDATE_CONTEXTS and ACP_COMMAND_UPDATE_ALL_CONTEXTS
struct ACP_COMMAND_UPDATE_DMA_READ_CONTEXT_ENTRY
{
    UINT32 contextIndex;    // [0, ACP_MAX_NUM_DMA_CONTEXTS)

    UINT32 readPointer;     // Replaces existing value (raw 5bit SHAPE_DMA_CONTEXT::readPointer)
};

// Entry to update SHAPE_DMA_CONTEXT that writes to a mix buffer
// Used by ACP_COMMAND_UPDATE_CONTEXTS and ACP_COMMAND_UPDATE_ALL_CONTEXTS
struct ACP_COMMAND_UPDATE_DMA_WRITE_CONTEXT_ENTRY
{
    UINT32 contextIndex;    // [0, ACP_MAX_NUM_DMA_CONTEXTS)

    UINT32 writePointer;    // Replaces existing value (raw 5bit SHAPE_DMA_CONTEXT::writePointer)
};

// Entry to update SHAPE_PCM_CONTEXT
// Used by ACP_COMMAND_UPDATE_CONTEXTS and ACP_COMMAND_UPDATE_ALL_CONTEXTS
struct ACP_COMMAND_UPDATE_PCM_CONTEXT_ENTRY
{
    UINT32 contextIndex;            // [0, ACP_MAX_NUM_PCM_CONTEXTS)

    UINT32 loopStartWritePointer;   // Replaces existing loopStartWritePointer (raw 21bit SHAPE_PCM_CONTEXT::loopStartWritePointer)
};

// Entry to update SHAPE_XMA_CONTEXT
// Used by ACP_COMMAND_UPDATE_CONTEXTS and ACP_COMMAND_UPDATE_ALL_CONTEXTS
struct ACP_COMMAND_UPDATE_XMA_CONTEXT_ENTRY
{
    UINT32      contextIndex;           // [0, ACP_MAX_NUM_XMA_CONTEXTS)

    APU_ADDRESS ptrRead0;               // Replaces existing value  (raw 32bit SHAPE_XMA_CONTEXT::ptrRead0)
    APU_ADDRESS ptrRead1;               // Replaces existing value  (raw 32bit SHAPE_XMA_CONTEXT::ptrRead1)
    UINT16      sizeRead0;              // Replaces existing value  (raw 12bit SHAPE_XMA_CONTEXT::sizeRead0)
    UINT16      sizeRead1;              // Replaces existing value  (raw 12bit SHAPE_XMA_CONTEXT::sizeRead1)
    UINT16      writeBufferOffsetRead;  // Replaces existing value  (raw 5bit SHAPE_XMA_CONTEXT::writeBufferOffsetRead)
    UINT16      validBuffer;            // OR'd with existing value (raw 2bit SHAPE_XMA_CONTEXT::validBuffer)
};

////////////////////////////////////////////////////////////////////////////////
// ACP Message structures
////////////////////////////////////////////////////////////////////////////////

// Audio frame start message
// Used by the following messages:
//     ACP_MESSAGE_TYPE_AUDIO_FRAME_START
struct ACP_MESSAGE_AUDIO_FRAME_START
{
    UINT32 audioFrame;  // Audio frame index
};

// Flowgraph completed message
// Used by the following messages:
//    ACP_MESSAGE_TYPE_FLOWGRAPH_COMPLETED
struct ACP_MESSAGE_FLOWGRAPH_COMPLETED
{
    APU_ADDRESS flowgraph; // Flowgraph that completed
};

// SHAPE command is blocked
// Used by the following messages:
//    ACP_MESSAGE_TYPE_SRC_BLOCKED
//    ACP_MESSAGE_TYPE_DMA_BLOCKED
struct ACP_MESSAGE_SHAPE_COMMAND_BLOCKED
{
    UINT32      contextIndex;   // Index of context that was blocked
    APU_ADDRESS flowgraph;      // Flowgraph with blocked context
};

// An ACP command has completed
//
// Command completed messages will only be sent for commands submitted with a non-zero commandId.
// (see IAcpHal::SubmitCommand)
// Used by the following messages:
//    ACP_MESSAGE_TYPE_COMMAND_COMPLETED
struct ACP_MESSAGE_COMMAND_COMPLETED
{
    UINT32 commandType; // Command type that completed
    UINT64 commandId;   // Command ID of completed command
    UINT32 audioFrame;  // Audio frame when command completed
};

// Flowgraph was terminated
// Used by the following messages:
//    ACP_MESSAGE_TYPE_FLOWGRAPH_TERMINATED
struct ACP_MESSAGE_FLOWGRAPH_TERMINATED
{
    APU_ADDRESS  flowgraph;             // Flowgraph 
    UINT32       numCommandsCompleted;  // Number of flowgraph commands completed or queued before time ran out
    UINT32       reason;                // Reason the flowgraph was terminated
};

// Error message
// Used by the following messages:
//     ACP_MESSAGE_TYPE_ERROR
//
// errorCode                            additionalData
// -----------------------------------  ------------------------------------------
// ACP_E_INVALID_FLOWGRAPH              Flowgraph APU_ADDRESS
//   The specified flowgraph is invalid. Examine the flowgraph entry headers. 
//   Invalid entries will have the error bit set.
// 
// ACP_E_INVALID_COMMAND               'commandId' from IAcpHal::SubmitCommand()
//   The command submitted is invalid.
// 
// ACP_E_MESSAGE_ALREADY_REGISTERED    ACP_MESSAGE_TYPE_*
//   An attempt was made to register for a message type that has already been registered.
// 
// ACP_E_MESSAGE_NOT_REGISTERED        ACP_MESSAGE_TYPE_*
//   An attempt was made to unregister a message type that has not been registered.
// 
// ACP_E_INVALID_COMMAND_TYPE          ACP_COMMAND_TYPE_*
//   A submitted command is not of a valid type.
// 
// ACP_E_NOT_ALLOCATED                 'commandId' from IAcpHal::SubmitCommand()
//   A request was made to update a SHAPE flowgraph context that has not been allocated.
// 
// ACP_E_XMA_PARSER_ERROR              XMA context index
//   The specified XMA context generated a parser error.
//
// ACP_E_CORE_UNHANDLED_EXCEPTION
//   The core has encountered an unhandled exception and has now crashed/hung.
//
struct ACP_MESSAGE_ERROR
{
    HRESULT errorCode;       // Error code
    UINT32  additionalData;  // Additional data relevant to the error
};

// Message from the ACP
struct ACP_MESSAGE
{
    UINT32 type;                // Message type
    UINT32 droppedMessageCount; // Count of dropped messages prior to this message
    UINT32 usec;                // time when this message is constructed
    union                       // Message data
    {
        ACP_MESSAGE_AUDIO_FRAME_START     audioFrameStart;
        ACP_MESSAGE_FLOWGRAPH_COMPLETED   flowgraphCompleted;
        ACP_MESSAGE_SHAPE_COMMAND_BLOCKED shapeCommandBlocked;
        ACP_MESSAGE_COMMAND_COMPLETED     commandCompleted;
        ACP_MESSAGE_FLOWGRAPH_TERMINATED  flowgraphTerminated;
        ACP_MESSAGE_ERROR                 error;
    };
};

////////////////////////////////////////////////////////////////////////////////
// SHAPE context data
////////////////////////////////////////////////////////////////////////////////

static const UINT32 ACP_MAX_NUM_XMA_CONTEXTS = 512;
static const UINT32 ACP_MAX_NUM_PCM_CONTEXTS = 3584;
static const UINT32 ACP_MAX_NUM_SRC_CONTEXTS = 4096;
static const UINT32 ACP_MAX_NUM_EQCOMP_CONTEXTS = 4096;
static const UINT32 ACP_MAX_NUM_FILTVOL_CONTEXTS = 4096;
static const UINT32 ACP_MAX_NUM_DMA_CONTEXTS = 4096;

struct SHAPE_CONTEXTS
{
    UINT32                 numSrcContexts;         // Number of SRC contexts to allocate 
                                                   //     If non-zero, or numPcmContexts is non-zero,
                                                   //     then this must be equal to numXmaContexts + numPcmContexts
    UINT32                 numEqCompContexts;      // Number of EQ/Comp contexts to allocate
    UINT32                 numFiltVolContexts;     // Number of Filt/Vol contexts to allocate
    UINT32                 numDmaContexts;         // Number of DMA contexts to allocate
    UINT32                 numXmaContexts;         // Number of XMA contexts to allocate
    UINT32                 numPcmContexts;         // Number of PCM contexts to allocate

    SHAPE_SRC_CONTEXT*     srcContextArray;        // SRC context array
    SHAPE_EQCOMP_CONTEXT*  eqCompContextArray;     // EQ/Comp context array
    SHAPE_FILTVOL_CONTEXT* filtVolContextArray;    // Filt/Vol context array
    SHAPE_DMA_CONTEXT*     dmaContextArray;        // DMA context array
    SHAPE_XMA_CONTEXT*     xmaContextArray;        // XMA context array
    SHAPE_PCM_CONTEXT*     pcmContextArray;        // PCM context array

    APU_ADDRESS            apuSrcContextArray;     // SRC context array
    APU_ADDRESS            apuEqCompContextArray;  // EQ/Comp context array
    APU_ADDRESS            apuFiltVolContextArray; // Filt/Vol context array
    APU_ADDRESS            apuDmaContextArray;     // DMA context array
    APU_ADDRESS            apuXmaContextArray;     // XMA context array
    APU_ADDRESS            apuPcmContextArray;     // PCM context array
};

struct SHARED_SHAPE_CONTEXTS
{
    SHAPE_CONTEXTS* shapeContexts;    // Pointer to shared shape context arrays

    UINT32 sharedSrcContextIndex;     // Starting index of shared SRC contexts
    UINT32 sharedEqCompContextIndex;  // Starting index of shared EQ/Comp contexts
    UINT32 sharedFiltVolContextIndex; // Starting index of shared Filt/Vol contexts
    UINT32 sharedDmaContextIndex;     // Starting index of shared DMA contexts
    UINT32 sharedXmaContextIndex;     // Starting index of shared XMA contexts
    UINT32 sharedPcmContextIndex;     // Starting index of shared PCM contexts

    UINT32 numSharedSrcContexts;      // Number of SRC contexts to share
    UINT32 numSharedEqCompContexts;   // Number of EQ/Comp contexts to share
    UINT32 numSharedFiltVolContexts;  // Number of Filt/Vol contexts to share
    UINT32 numSharedDmaContexts;      // Number of DMA contexts to share
    UINT32 numSharedXmaContexts;      // Number of XMA contexts to share
    UINT32 numSharedPcmContexts;      // Number of PCM contexts to share
};

//------------------------------------------------------------------------------
// When submitting commands, you can specify the audio frame the command
// should be processed on. The following defines are special values:
//
// ACP_SUBMIT_PROCESS_COMMAND_ASAP
// the command will be processed as soon as possible during the current 
// audio frame.
//
// ACP_SUBMIT_PROCESS_COMMAND_NEXT_FRAME
// the command will be processed at the beginning of the next audio frame.
//
// Any other values specify the actual audio frame to process the command.
// 
//
#define ACP_SUBMIT_PROCESS_COMMAND_ASAP       0xffffffff
#define ACP_SUBMIT_PROCESS_COMMAND_NEXT_FRAME 0

////////////////////////////////////////////////////////////////////////////////
// ACP HAL Interface
////////////////////////////////////////////////////////////////////////////////

#undef INTERFACE
#define INTERFACE IAcpHal
DECLARE_INTERFACE(IAcpHal)
{
    //------------------------------------------------------------------------------
    // Connects to the ACP
    //
    // This method must be called before any other methods in this interface.
    //
    // This method can return the following:
    //     S_OK             Success
    //     E_INVALIDARG     numCommands is 0
    //     E_OUTOFMEMORY    Memory allocation failures
    STDMETHOD(Connect)(THIS_

        UINT32 numCommands,                        
        // Specifies the number of commands to allocate in the ACP command queue
        // This value must be > 0
        // These commands will be allocated from the cached ACP physical heap (see ApuCreateHeap in Apu.h)

        UINT32 numMessages
        // Specifies the number of messages to allocate in the ACP message queue
        // This value can be 0 if the title is not interested in receiving messages
        // These messages will be allocated from the cached ACP physical heap (see ApuCreateHeap in Apu.h)

        ) PURE;

    //------------------------------------------------------------------------------
    // Disconnects from the ACP.
    //
    // The only method that can be called after this is PopMessage() or Connect().
    // If a message queue was created during the Connect() call, 
    // and the message type ACP_MESSAGE_TYPE_DISCONNECTED was registered for,
    // it will be the last message sent by the ACP. When the disconnected
    // message is received, the ACP will not longer reference any resources
    // allocated by this instance.
    //
    // This method can return the following:
    //     S_OK                 Success
    //     ACP_E_NOT_CONNECTED  This instance is not connected to the ACP
    STDMETHOD(Disconnect)(THIS) PURE;

    //------------------------------------------------------------------------------
    // Submits a command to the ACP
    //
    // This is the only API that allows a title to communicate with the 
    // ACP, SHAPE & XMA.
    //
    // This method can return the following:
    //     S_OK             Success
    //     E_INVALIDARG     One or more of the arguments are invalid
    //     ACP_E_QUEUE_FULL The command queue is full
    STDMETHOD(SubmitCommand)(THIS_
                
        ACP_COMMAND_TYPE command,  
        // Command

        UINT64 commandId,      
        // Optional arbitrary identifier for the command
        // this will be returned with specific messages

        UINT32 audioFrame,     
        // Audio frame to process the command:
        // ACP_SUBMIT_PROCESS_COMMAND_ASAP          process as soon as possible
        // ACP_SUBMIT_PROCESS_COMMAND_NEXT_FRAME    process at the beginning of the next audio frame
        // any other value                          process at the beginning of the specified audio frame

        _In_opt_ const void* data = nullptr,
        // Optional data associated with the command.
        // Most commands will have a data structure required

        _In_opt_ APU_ADDRESS notification = 0
        // Optional physical address of UINT32 element that will be set to a non-zero
        // value when the command completes
        // The corresponding pointer to the virtual address should be declared volatile.

        ) PURE;

    //------------------------------------------------------------------------------
    // Returns the oldest message in the message queue (and removes the message 
    // from the queue)
    //
    // The message is copied to the memory pointed to by the parameter "message"
    //
    // This method can return the following:
    //     true     A message is available and was returned
    //     false    No messages are available
    _Success_(return) STDMETHOD_(bool, PopMessage)(THIS_

        _Out_ ACP_MESSAGE* message  
        // A copy of the oldest message in the queue

        ) PURE;

    //------------------------------------------------------------------------------
    // Returns the number of message in the message queue
    //
    // The value returned is an snapshot of number of messages in the queue at that
    // instantaneous point in time, and will likely only be accurate for a brief
    // period. The caller is guaranteed that the number of messages in the queue 
    // will never be less than value returned.
    STDMETHOD_(UINT32, GetNumMessages)(THIS) PURE;

    //------------------------------------------------------------------------------
    // Releases this instance.
    STDMETHOD_(void, Release)(THIS) PURE;

};

//------------------------------------------------------------------------------
// Creates an instance of the ACP interface
//
// This method can return the following:
//     S_OK             Success
//     E_OUTOFMEMORY    Memory allocation failures
STDAPI AcpHalCreate(

    _Outptr_ IAcpHal** acp
    // ACP interface instance
    
    );

//------------------------------------------------------------------------------
// Allocates context arrays for SHAPE and XMA
//
// This allocation, which can only be made once without a subsequent call to 
// AcpHalReleaseShapeContexts(), allocates from the non-cached physical heap
// see ApuHeapCreate() in Apu.h for more information.
//
// The default non-cached physical heap size is sufficiently large to allocate 
// the maximum number of each context type
//
// This method can return the following:
//     S_OK                     Success
//     E_INVALIDARG             Invalid count / contextArrays structure pointer
//     E_OUTOFMEMORY            Memory allocation failures
//     ACP_E_ALREADY_ALLOCATED  The context arrays have already been allocated
STDAPI AcpHalAllocateShapeContexts(

    _Inout_ SHAPE_CONTEXTS* contextArrays
    // The requested size and allocated context arrays

    );

//------------------------------------------------------------------------------
// Releases SHAPE and XMA context arrays
//
// This can't be called if a connection still exists with the ACP
//
// This method can return the following:
//     S_OK                  Success
//     ACP_E_NOT_ALLOCATED   The context arrays have not been allocated
//     ACP_E_STILL_CONNECTED A connection still exists with the ACP
STDAPI AcpHalReleaseShapeContexts(void);

#pragma pack(pop)


#endif // #ifndef ACP_HAL_H

