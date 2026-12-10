/*++

Copyright (C) Microsoft Corporation.  All rights reserved.

Module Name:

    Apu.h

Abstract:

    APU (Audio Processing Unit) public interfaces, functions, data types

--*/

#pragma once
#ifndef APU_H
#define APU_H

#include <windows.h>
#include <sal.h>

////////////////////////////////////////////////////////////////////////////////
// APU Types
////////////////////////////////////////////////////////////////////////////////

typedef UINT32 APU_ADDRESS;

////////////////////////////////////////////////////////////////////////////////
// APU Errors
////////////////////////////////////////////////////////////////////////////////

#define FACILITY_APU 0xACA
#define APUERROR(n) MAKE_HRESULT(SEVERITY_ERROR, FACILITY_APU, n)

#define APU_E_HEAP_ALREADY_ALLOCATED    APUERROR(0x001) // The APU heap has already been allocated
#define APU_E_HEAP_NOT_ALLOCATED        APUERROR(0x002) // The APU heap has not been allocated

////////////////////////////////////////////////////////////////////////////////
// APU Flags
////////////////////////////////////////////////////////////////////////////////

static const UINT32 APU_ALLOC_CACHED    = 0x00000001;
static const UINT32 APU_ALLOC_NONCACHED = 0x00000002;

////////////////////////////////////////////////////////////////////////////////
// APU Structures
////////////////////////////////////////////////////////////////////////////////

struct ApuHeapState
{
    UINT32 bytesFree;                 // Size of all unallocated regions
    UINT32 bytesAllocated;            // Size of all allocated regions as visible to the title
    UINT32 bytesLost;                 // Size of all memory lost to alignment requests and fragmented blocks too small to allocate
    UINT32 maximumBlockSizeAvailable; // Largest block available (actual space available can be less due to alignment requirements)
    UINT32 allocationCount;           // Count all allocated blocks 
};

////////////////////////////////////////////////////////////////////////////////
// APU Methods
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
// Creates the APU heap.
//
// Only a single APU heap can be created that will persist over the 
// life of the process. It will only be released when the process terminates.
//
// If any ACP HAL (AcpHal.h) or APU methods are called before this method, 
// a cached heap of 64MB, and a non-cached heap of ~1MB will be allocated
// and subsequent calls to this method will fail with APU_E_HEAP_ALREADY_ALLOCATED.
//
// To ensure that a heap is allocated to your specific requirements, call this 
// method before any other ACP HAL / APU methods. 
// 
// Cached memory is used for all waves assets and command & message queues
// Non-cached memory is used for SHAPE contexts and notifications
//
// This method can return the following, in addition to other error codes:
//    S_OK                          Success
//    E_INVALIDARG                  size == 0
//    E_OUTOFMEMORY                 Memory allocation failure
//    APU_E_HEAP_ALREADY_ALLOCATED  The heap has already been allocated
//
STDAPI 
ApuCreateHeap(
    
    _In_ UINT32 cachedSizeInBytes,
    // Size of cached memory allocation in bytes

    _In_opt_ UINT32 nonCachedSizeInBytes = 0
    // Size of non-cached allocation in bytes
    // If 0, use the default allocation of ~1MB
    );

//------------------------------------------------------------------------------
// APU physical memory allocation
// 
// This method can return the following:
//    S_OK          Success
//    E_INVALIDARG  virtualAddress == nullptr, size == 0, alignment == 0, 
//                  (alignment & 0x3) != 0, (alignment & (alignment-1)) != 0,
//                  invalid flags value
//    E_OUTOFMEMORY Memory allocation failure
//
// The virtual and physical addresses returned represent different views of
// the same address space. Freeing one invalidates the other.
STDAPI 
ApuAlloc(
    
    _Result_nullonfailure_ _Outptr_result_bytebuffer_(sizeInBytes) void** virtualAddress, 
    // Virtual address returned
    
    _Result_zeroonfailure_ _Out_opt_ APU_ADDRESS* physicalAddress, 
    // APU_ADDRESS returned (for use with the APU)

    _In_ UINT32 sizeInBytes, 
    // Size of allocation in bytes

    _In_ UINT32 alignmentInBytes = 4,
    // Alignment in bytes (must be power of two, greater than or equal to four)

    UINT32 flags = APU_ALLOC_CACHED
    // Allocation flag:
    // APU_ALLOC_CACHED or APU_ALLOC_NONCACHED
    );
    
//------------------------------------------------------------------------------
// APU physical memory free
// 
// Freeing the virtual address invalidates the physical address
STDAPI_(void) 
ApuFree(
    
    _In_ void* virtualAddress 
    // Virtual address to free

    );

//------------------------------------------------------------------------------
// Returns the APU physical address associated with the virtual address
//
// This method will return 0 if the virtual address is invalid, or was
// not allocated with ApuAlloc
STDAPI_(APU_ADDRESS) 
ApuMapVirtualAddress(
    
    _In_ const void* virtualAddress
    // Address to map
    // This address must reside with a buffer allocated by ApuAlloc

    );

//------------------------------------------------------------------------------
// Returns a virtual address associated with the APU physical address
//
// This method will return nullptr if the physical address is invalid, or was
// not allocated with ApuAlloc
STDAPI_(void*) 
ApuMapApuAddress(
    
    APU_ADDRESS apuPhysicalAddress
    // APU address to map

    );

//------------------------------------------------------------------------------
// Verifies that the virtual address specified was allocated with ApuAlloc, is
// valid and that the corresponding APU physical address has the specified 
// alignment
//
// Returns true if the virtual address is valid, false otherwise
STDAPI_(bool) 
ApuIsVirtualAddressValid(
        
    _In_ const void* virtualAddress, 
    // Virtual address to verify

    UINT32 physicalAlignmentInBytes
    // Expected alignment of physical address

    );

//------------------------------------------------------------------------------
// Queries the current state of the APU physical heap
//
// This method can return the following:
//   S_OK                       Success
//   APU_E_HEAP_NOT_ALLOCATED   The APU heap has not been allocated (see ApuHeapCreate)
//   E_INVALIDARG               Invalid arguments
STDAPI
ApuHeapGetState(
        
    _Out_ ApuHeapState* apuHeapState,
    // Current state of the heap

    UINT32 flags = APU_ALLOC_CACHED
    // Heap to query
    // APU_ALLOC_CACHED for the cached heap, or
    // APU_ALLOC_NONCACHED for the non-cached heap

    );

#endif // #ifndef APU_H
