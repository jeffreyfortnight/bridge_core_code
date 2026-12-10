/*==========================================================================;
 *
 *  Copyright (C) Microsoft Corporation.  All Rights Reserved.
 *
 *  File:       PIXMemory.h
 *  Content:    PIX include file
 *
 ****************************************************************************/

#pragma once

#ifndef __cplusplus
#error "Only C++ files can include pixmemory.h. C is not supported."
#endif

#ifdef USE_PIX

extern "C" void WINAPI PIXRecordMemoryAllocationEvent
    (USHORT allocatorId, void* baseAddress, size_t size, UINT64 metadata);

extern "C" void WINAPI PIXRecordMemoryFreeEvent
    (USHORT allocatorId, void* baseAddress, size_t size, UINT64 metadata);

__declspec(deprecated)
inline void PIXRecordTimingCaptureBlob
    (unsigned int /* numBytes */, BYTE* /* blob */)
{
}

__declspec(deprecated)
inline void PIXRecordTimingCaptureHeader
    (unsigned int /* xdkVersion */, unsigned int /* numBytes */, BYTE* /* blob */)
{
}

#else

inline void PIXRecordMemoryAllocationEvent(USHORT, void*, size_t, UINT64) {}
inline void PIXRecordMemoryFreeEvent(USHORT, void*, size_t, UINT64) {}

#endif