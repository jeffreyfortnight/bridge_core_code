//-------------------------------------------------------------------------------------
// BCPack.h
//  
// BCPack texture compression codec API
//
// Copyright (c) Microsoft Corporation. All rights reserved.
//
//-------------------------------------------------------------------------------------

#pragma once

//-------------------------------------------------------------------------------------------------
// Compress a stream using BCPack compression.
//
// Provide a pre-allocated output buffer with a pessimistic size (usually same as input buffer size).
//
// Returns S_OK on success and populates 'pPackedSize' with resultant compressed stream size.
// Returns E_INVALIDARG if parameters are incorrect.
// Returns E_FAIL, when packed size exceeds outputBufferSize; *pPackedSize = ~0ull.

extern "C" HRESULT __cdecl BCPackCompress(
    _In_  size_t        bcIndex,            // BCn format of blocks (1 - 7)
    _Out_ size_t*       pPackedSize,        // Resultant compressed stream size. ~0ULL on failure.
    _Out_ void*         outputBuffer,       // Destination for compressed stream
    _In_  size_t        outputBufferSize,   // Available space for compressed stream (pessimistic)
    _In_reads_bytes_(inputBufferSize)
          const void*   inputBuffer,        // Input block data stream
    _In_  size_t        inputBufferSize);   // Input size in bytes

//-------------------------------------------------------------------------------------------------
// Decompress a stream encoded using BCPack compression.
//
// Provide a pre-allocated destination buffer of size 'outputSize'.  This must be the same as
// 'inputBufferSize' fed to BCPackCompress().
//
// Returns S_OK if stream decompressed correctly.
// Returns E_INVALIDARG if parameters are incorrect.
// Returns E_FAIL for internal error.

extern "C" HRESULT __cdecl BCPackDecompress(
    _In_  size_t        bcIndex,            // BCn format of blocks (1 - 7)
    _Out_writes_bytes_(outputSize)
          void*         outputBuffer,       // Output decompressed block data
    _In_  size_t        outputSize,         // Expected size in bytes
    _In_reads_bytes_(packedSize)
          const void*   packedStream,       // Input compressed stream
    _In_  size_t        packedSize);        // Size in bytes of compressed stream
