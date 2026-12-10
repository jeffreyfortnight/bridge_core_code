/*++

Copyright (C) Microsoft Corporation.  All rights reserved.

Module Name:

    ShapeFlowgraph.h

Abstract:

    SHAPE flowgraph array definitions

--*/

#pragma once
#ifndef SHAPE_FLOWGRAPH_H
#define SHAPE_FLOWGRAPH_H

#include "ShapeContexts.h"

#pragma pack(push, 1)

////////////////////////////////////////////////////////////////////////////////
// Flowgraph command enumerations
////////////////////////////////////////////////////////////////////////////////

enum SHAPE_FLOWGRAPH_COMMAND_TYPE
{
    SHAPE_FLOWGRAPH_COMMAND_TYPE_ALLOCMIXBUFFER = 0x01,
    SHAPE_FLOWGRAPH_COMMAND_TYPE_SRC            = 0x02,
    SHAPE_FLOWGRAPH_COMMAND_TYPE_EQCOMP         = 0x04,
    SHAPE_FLOWGRAPH_COMMAND_TYPE_FILTVOL        = 0x08,
    SHAPE_FLOWGRAPH_COMMAND_TYPE_DMA            = 0x10
};

// dB attenuation applied to a mix buffer (for allocation)
enum SHAPE_MIXBUFFER_ATTENUATION
{
    SHAPE_MIXBUFFER_ATTENUATION_0_DB,
    SHAPE_MIXBUFFER_ATTENUATION_6_DB,
    SHAPE_MIXBUFFER_ATTENUATION_12_DB,
    SHAPE_MIXBUFFER_ATTENUATION_18_DB,
    SHAPE_MIXBUFFER_ATTENUATION_24_DB,
    SHAPE_MIXBUFFER_ATTENUATION_30_DB,
    SHAPE_MIXBUFFER_ATTENUATION_36_DB,
    SHAPE_MIXBUFFER_ATTENUATION_42_DB
};

////////////////////////////////////////////////////////////////////////////////
// Flowgraph Constants
////////////////////////////////////////////////////////////////////////////////

static const UINT32 SHAPE_FLOWGRAPH_MAX_MIXBUFFER_VIRTUALID = 8191;
static const UINT32 SHAPE_FLOWGRAPH_NUM_VIRTUAL_MIXBUFFERS = 8192;
static const UINT32 SHAPE_FLOWGRAPH_MAX_NUMIN = 1023;
static const UINT32 SHAPE_FLOWGRAPH_MAX_NUMOUT = 1023;
static const UINT32 SHAPE_FLOWGRAPH_MAX_CONTEXTID = 4095;
static const UINT32 SHAPE_FLOWGRAPH_MAX_COMMAND_COUNT = 8192;

////////////////////////////////////////////////////////////////////////////////
// Flowgraph command structures
////////////////////////////////////////////////////////////////////////////////

struct SHAPE_FLOWGRAPH_COMMAND_HEADER
{
    UINT64 command : 5;             // SHAPE_FLOWGRAPH_COMMAND_TYPE
    UINT64 queued : 1;              // Set to 1 when the ACP queues the command. The ACP will never clear this bit.
    UINT64 disabled : 1;            // Disabled flag: 1 == disabled (don't process), 0 == enabled (process normally)
    UINT64 error : 1;               // Command is invalid (set by ACP)
    UINT64 : 5;
    UINT64 : 51;
};

struct SHAPE_FLOWGRAPH_ALLOC_MIXBUFFER_COMMAND
{
    UINT64 command : 5;             // SHAPE_FLOWGRAPH_COMMAND_TYPE_ALLOCMIXBUFFER
    UINT64 queued : 1;              // Set to 1 when the ACP queues the command. The ACP will never clear this bit.
    UINT64 disabled : 1;            // Disabled flag: 1 == disabled (don't process), 0 == enabled (process normally)
    UINT64 error : 1;               // Command is invalid (set by ACP)
    UINT64 : 5;                     
    
    UINT64 numIn : 10;              // Number of inputs (MixBuffer will not "output" until all inputs have completed)
    UINT64 numOut : 10;             // Number of outputs (MixBuffer will not be released until all outputs have completed)
    UINT64 virtualId : 13;          // Virtual ID [0, 8191]
    UINT64 attenuate : 3;           // Attenuation: 0 = none, all other values indicate the number of bits to shift input data (see SHAPE_MIXBUFFER_ATTENUATION)
    UINT64 : 15;
};

struct SHAPE_FLOWGRAPH_SRC_COMMAND
{
    UINT64 command : 5;             // SHAPE_FLOWGRAPH_COMMAND_TYPE_SRC
    UINT64 queued : 1;              // Set to 1 when the ACP queues the command. The ACP will never clear this bit.
    UINT64 disabled : 1;            // Disabled flag: 1 == disabled (don't process), 0 == enabled (process normally)
    UINT64 error : 1;               // Command is invalid (set by ACP)
    UINT64 : 5;
    
    UINT64 contextId : 12;          // Context ID
    UINT64 mixBuffer0 : 13;         // Output MixBuffer for channel 0 (normally left / mono)
    UINT64 mixBuffer1 : 13;         // Output MixBuffer for channel 1 (normally right)
    UINT64 : 13;
};

struct SHAPE_FLOWGRAPH_EQCOMP_COMMAND
{
    UINT64 command : 5;             // SHAPE_FLOWGRAPH_COMMAND_TYPE_EQCOMP
    UINT64 queued : 1;              // Set to 1 when the ACP queues the command. The ACP will never clear this bit.
    UINT64 disabled : 1;            // Disabled flag: 1 == disabled (don't process), 0 == enabled (process normally)
    UINT64 error : 1;               // Command is invalid (set by ACP)
    UINT64 : 5;

    UINT64 contextId : 12;          // Context ID
    UINT64 inputMixBuffer : 13;     // Output MixBuffer for channel 0 (normally left / mono)
    UINT64 sideChainMixBuffer : 13; // Output MixBuffer for channel 1 (normally right)
    UINT64 outputMixBuffer : 13;    // Output MixBuffer for channel 0 (normally left / mono)
};

struct SHAPE_FLOWGRAPH_FILTVOL_COMMAND
{
    UINT64 command : 5;             // SHAPE_FLOWGRAPH_COMMAND_TYPE_FILTVOL
    UINT64 queued : 1;              // Set to 1 when the ACP queues the command. The ACP will never clear this bit.
    UINT64 disabled : 1;            // Disabled flag: 1 == disabled (don't process), 0 == enabled (process normally)
    UINT64 error : 1;               // Command is invalid (set by ACP)
    UINT64 : 5;
    
    UINT64 contextId : 12;          // Context ID
    UINT64 inputMixBuffer : 13;     // Output MixBuffer for channel 0 (normally left / mono)
    UINT64 outputMixBuffer : 13;    // Output MixBuffer for channel 0 (normally left / mono)
    UINT64 : 13;
};

struct SHAPE_FLOWGRAPH_DMA_COMMAND
{
    UINT64 command : 5;             // SHAPE_FLOWGRAPH_COMMAND_TYPE_DMA
    UINT64 queued : 1;              // Set to 1 when the ACP queues the command. The ACP will never clear this bit.
    UINT64 disabled : 1;            // Disabled flag: 1 == disabled (don't process), 0 == enabled (process normally)
    UINT64 error : 1;               // Command is invalid (set by ACP)
    UINT64 : 5;
    
    UINT64 write : 1;               // 1 == write to the mix buffer, 0 == read from the mix buffer
    UINT64 mixBuffer : 13;          // Input / output MixBuffer
    UINT64 contextId : 12;          // Context ID
    UINT64 : 25;
};

union SHAPE_FLOWGRAPH_COMMAND
{
    UINT64                                  entry;
    SHAPE_FLOWGRAPH_COMMAND_HEADER          header;
    SHAPE_FLOWGRAPH_ALLOC_MIXBUFFER_COMMAND allocMixBuffer;
    SHAPE_FLOWGRAPH_SRC_COMMAND             src;
    SHAPE_FLOWGRAPH_EQCOMP_COMMAND          eqComp;
    SHAPE_FLOWGRAPH_FILTVOL_COMMAND         filtVol;
    SHAPE_FLOWGRAPH_DMA_COMMAND             dma;
};

#pragma pack(pop)

////////////////////////////////////////////////////////////////////////////////
// Flowgraph command utilities
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
// Allocates a virtual mix buffer
//
// All mix buffers are single channel (mono) and must be allocated before use.
// 
// Though there are a total of 128 physical mix buffers, there are 8191 virtual
// mix buffers available.
//
// Physical mix buffers will be reused, but virtual mix buffers can't.
inline HRESULT 
SetShapeAllocMixBufferCommand
(
    _Inout_ SHAPE_FLOWGRAPH_COMMAND* command, 
    // The SHAPE flowgraph command to be initialized

    UINT32 virtualId, 
    // Virtual ID of the mix buffer: [0, 8191]
    // All allocated mix buffers must have a unique virtual ID

    UINT32 numIn, 
    // Number of inputs to the mix buffer
    // This value specifies the number of SHAPE blocks that will output to
    // this mix buffer.

    UINT32 numOut, 
    // Number of outputs from the mix buffer
    // This value specifies the number of SHAPE blocks that will read
    // from this mix buffer

    SHAPE_MIXBUFFER_ATTENUATION attenuation
    // Mix buffers attenuation
    // This value specifies the dB attenuation applied to all inputs
    // to this mix buffer
)
{
    if((command == nullptr) || 
       (virtualId > SHAPE_FLOWGRAPH_MAX_MIXBUFFER_VIRTUALID) ||
       (numIn > SHAPE_FLOWGRAPH_MAX_NUMIN) || 
       (numOut > SHAPE_FLOWGRAPH_MAX_NUMOUT))
    {
        return E_INVALIDARG;
    }

    ZeroMemory(command, sizeof(SHAPE_FLOWGRAPH_COMMAND));
    command->allocMixBuffer.command = SHAPE_FLOWGRAPH_COMMAND_TYPE_ALLOCMIXBUFFER;
    command->allocMixBuffer.numIn = numIn;
    command->allocMixBuffer.numOut = numOut;
    command->allocMixBuffer.virtualId = virtualId;
    command->allocMixBuffer.attenuate = attenuation;

    return S_OK;
}

//------------------------------------------------------------------------------
// Initializes a SHAPE SRC command
inline HRESULT 
SetShapeSrcCommand
(
    _Inout_ SHAPE_FLOWGRAPH_COMMAND* command, 
    // The SHAPE flowgraph command to be initialized

    UINT32 contextId, 
    // SRC context ID (index) this command will reference.
    // Context IDs from [0, numXmaContextsAllocated) will process XMA content
    // Context IDs from [numXmaContextsAllocated, numSrcContextAllocated) will process PCM content
    // 
    // For contextId in [0, numXmaContextsAllocated)
    // xmaContextId used by this SRC context == srcContextId
    //
    // For contextId in [numXmaContextsAllocated, numSrcContextAllocated)
    // pcmContextId used by this SRC context == srcContextId - numXmaContextsAllocated
    //
    // Note that numSrcContextsAllocated must be equal to numXmaContextsAllocated + numPcmContextsAllocated

    UINT32 leftorMonoMixBuffer, 
    // The left or mono virtual mix buffer ID (output of the SRC)

    UINT32 rightMixBuffer
    // If the XMA content is stereo, this specifies the right virtual mix buffer ID
    // (output of the SRC). For mono XMA content, this parameter is ignored.
)
{
    if((command == nullptr) || 
       (leftorMonoMixBuffer > SHAPE_FLOWGRAPH_MAX_MIXBUFFER_VIRTUALID) ||
       (rightMixBuffer > SHAPE_FLOWGRAPH_MAX_MIXBUFFER_VIRTUALID) ||
       (contextId > SHAPE_FLOWGRAPH_MAX_CONTEXTID))
    {
        return E_INVALIDARG;
    }

    ZeroMemory(command, sizeof(SHAPE_FLOWGRAPH_COMMAND));
    command->src.command = SHAPE_FLOWGRAPH_COMMAND_TYPE_SRC;
    command->src.contextId = contextId;
    command->src.mixBuffer0 = leftorMonoMixBuffer;
    command->src.mixBuffer1 = rightMixBuffer;

    return S_OK;
}

//------------------------------------------------------------------------------
// Initializes a SHAPE EQ/Comp command
inline HRESULT
SetShapeEqCompCommand
(
    _Inout_ SHAPE_FLOWGRAPH_COMMAND* command, 
    // The SHAPE flowgraph command to be initialized

    UINT32 contextId, 
    // EQ/Comp context ID (index) this command will reference.

    UINT32 inputMixBuffer, 
    // Input mix buffer

    UINT32 sidechainMixBuffer, 
    // Side-chain mix buffer. This parameter is only used for external side-chains.
    // For normal and internal side-chains, this parameter is ignored.
    // See SHAPE_EQCOMP_SIDECHAIN_MODE in ShapeEqCompContext.h for more information.

    UINT32 outputMixBuffer
    // Output mix buffer
)
{
    if((command == nullptr) ||
       (inputMixBuffer > SHAPE_FLOWGRAPH_MAX_MIXBUFFER_VIRTUALID) ||
       (sidechainMixBuffer > SHAPE_FLOWGRAPH_MAX_MIXBUFFER_VIRTUALID) ||
       (outputMixBuffer > SHAPE_FLOWGRAPH_MAX_MIXBUFFER_VIRTUALID) ||
       (contextId > SHAPE_FLOWGRAPH_MAX_CONTEXTID))
    {
        return E_INVALIDARG;
    }

    ZeroMemory(command, sizeof(SHAPE_FLOWGRAPH_COMMAND));
    command->eqComp.command = SHAPE_FLOWGRAPH_COMMAND_TYPE_EQCOMP;
    command->eqComp.contextId = contextId;
    command->eqComp.inputMixBuffer = inputMixBuffer;
    command->eqComp.sideChainMixBuffer = sidechainMixBuffer;
    command->eqComp.outputMixBuffer = outputMixBuffer;
    
    return S_OK;
}

//------------------------------------------------------------------------------
// Initializes a SHAPE Filt/Vol command
inline HRESULT
SetShapeFiltVolCommand
(
    _Inout_ SHAPE_FLOWGRAPH_COMMAND* command, 
    // The SHAPE flowgraph command to be initialized

    UINT32 contextId, 
    // Filt/Vol context ID (index) this command will reference.

    UINT32 inputMixBuffer, 
    // Input mix buffer

    UINT32 outputMixBuffer
    // Output mix buffer
)
{
    if((command == nullptr) ||
       (inputMixBuffer > SHAPE_FLOWGRAPH_MAX_MIXBUFFER_VIRTUALID) ||
       (outputMixBuffer > SHAPE_FLOWGRAPH_MAX_MIXBUFFER_VIRTUALID) ||
       (contextId > SHAPE_FLOWGRAPH_MAX_CONTEXTID))
    {
        return E_INVALIDARG;
    }

    ZeroMemory(command, sizeof(SHAPE_FLOWGRAPH_COMMAND));
    command->filtVol.command = SHAPE_FLOWGRAPH_COMMAND_TYPE_FILTVOL;
    command->filtVol.contextId = contextId;
    command->filtVol.inputMixBuffer = inputMixBuffer;
    command->filtVol.outputMixBuffer = outputMixBuffer;

    return S_OK;
}

//------------------------------------------------------------------------------
// Initializes a SHAPE DMA command
inline HRESULT 
SetShapeDmaCommand
(
    _Inout_ SHAPE_FLOWGRAPH_COMMAND* command, 
    // The SHAPE flowgraph command to be initialized

    UINT32 contextId, 
    // DMA context ID (index) this command will reference.

    UINT32 mixBuffer, 
    // Input mix buffer for a "read" mix buffer,
    // Output mix buffer for a "write" mix buffer

    bool writeToMixBuffer
    // true if the DMA command should write to the specified mix buffer,
    // false if the DMA command should read from the specified mix buffer
)
{
    if((command == nullptr) ||
       (mixBuffer > SHAPE_FLOWGRAPH_MAX_MIXBUFFER_VIRTUALID) ||
       (contextId > SHAPE_FLOWGRAPH_MAX_CONTEXTID))
    {
        return E_INVALIDARG;
    }

    ZeroMemory(command, sizeof(SHAPE_FLOWGRAPH_COMMAND));
    command->dma.command = SHAPE_FLOWGRAPH_COMMAND_TYPE_DMA;
    command->dma.write = writeToMixBuffer ? 1u : 0u;
    command->dma.mixBuffer = mixBuffer;
    command->dma.contextId = contextId;

    return S_OK;
}

#endif // #ifndef SHAPE_FLOWGRAPH_H
