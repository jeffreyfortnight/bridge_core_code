---
author: M-Stahl
title: "XALLOC_ALLOCATOR_IDS"
description: "Defines the range for the set of IDs for different types of allocators used by memory allocation routines."
kindex: XALLOC_ALLOCATOR_IDS
ms.author: dannych
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: private
---

# XALLOC_ALLOCATOR_IDS  

Defines the range for the set of IDs for different types of allocators used by memory allocation routines.  

## Syntax  
  
```cpp
typedef enum _XALLOC_ALLOCATOR_IDS    
{  
    eXALLOCAllocatorId_GameMin = 0,  
    eXALLOCAllocatorId_GameMax = 127,  
    eXALLOCAllocatorId_PlatformReservedMin = 128,  
    eXALLOCAllocatorId_D3D = 128,  
    eXALLOCAllocatorId_Audio = 129,  
    eXALLOCAllocatorId_Video = 130,  
    eXALLOCAllocatorId_ApplicationClip = 131,  
    eXALLOCAllocatorId_SmartGlass = 132,  
    eXALLOCAllocatorId_Networking = 133,  
    eXALLOCAllocatorId_AppPlatform = 134,  
    eXALLOCAllocatorId_Input = 135,  
    eXALLOCAllocatorId_ShellAPI = 136,  
    eXALLOCAllocatorId_MultimediaControl = 137,  
    eXALLOCAllocatorId_COM = 138,  
    eXALLOCAllocatorId_CpuProfilers = 139,  
    eXALLOCAllocatorId_WinRT = 140,  
    eXALLOCAllocatorId_RPC = 141,  
    eXALLOCAllocatorId_PIX = 142,  
    eXALLOCAllocatorId_XMem = 143,  
    eXALLOCAllocatorId_PlatformReservedMax = 191,  
    eXALLOCAllocatorId_MiddlewareReservedMin = 192,  
    eXALLOCAllocatorId_MiddlewareReservedMax = 255  
} XALLOC_ALLOCATOR_IDS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| eXALLOCAllocatorId_GameMin | Start of the range of allocator IDs available to titles for allocation. |  
| eXALLOCAllocatorId_GameMax | End of the range of allocator IDs available to titles for allocation. |  
| eXALLOCAllocatorId_PlatformReservedMin | Start of the range of allocator IDs used by the system. |  
| eXALLOCAllocatorId_D3D | Allocator ID for Direct 3D. |  
| eXALLOCAllocatorId_Audio | Allocator ID for audio. |  
| eXALLOCAllocatorId_Video | Allocator ID for video. |  
| eXALLOCAllocatorId_ApplicationClip | Allocator ID for application clips. |  
| eXALLOCAllocatorId_SmartGlass | Allocator ID for SmartGlass. |  
| eXALLOCAllocatorId_Networking | Allocator ID for networking. |  
| eXALLOCAllocatorId_AppPlatform | Allocator ID for application platform. |  
| eXALLOCAllocatorId_Input | Allocator ID for input. |  
| eXALLOCAllocatorId_ShellAPI | Allocator ID for shell API. |  
| eXALLOCAllocatorId_MultimediaControl | Allocator ID for multimedia control. |  
| eXALLOCAllocatorId_COM | Allocator ID for COM. |  
| eXALLOCAllocatorId_CpuProfilers | Allocator ID for CPU profilers. |  
| eXALLOCAllocatorId_WinRT | Allocator ID for WinRT. |  
| eXALLOCAllocatorId_RPC | Allocator ID for RPC. |  
| eXALLOCAllocatorId_PIX | Allocator ID for PIX. |  
| eXALLOCAllocatorId_XMem | Allocator ID for XMem. |  
| eXALLOCAllocatorId_PlatformReservedMax | End of the range of allocator IDs used by the system. |  
| eXALLOCAllocatorId_MiddlewareReservedMin | Start of the range of allocator IDs reserved for middleware. |  
| eXALLOCAllocatorId_MiddlewareReservedMax | End of the range of allocator IDs reserved for middleware. |  
  
## Remarks  
  
The **XALLOC_ALLOCATOR_IDS** constants are used by the *AllocatorId* member of the [XALLOC_ATTRIBUTES](../structs/xalloc_attributes.md) union. Each allocation is associated with an allocator ID, which identifies the subsystem which is requesting the allocation (or free). There are three potential sources of allocations; Title (game), Platform (OS), and Middleware components.  
  
Title developers should feel free to use any of the values in the range **eXALLOCAllocatorId_GameMin** to **eXALLOCAllocatorId_GameMax** to identify which of their subsystems are performing allocations.  
  
If you are a middleware vendor and would like to reserve an allocator ID, please contact your developer account manager.  
  
## Requirements  
  
**Header:** xmem.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[XMem reference](../reference\system\xmem/xmem_members.md)  
[XALLOC_ATTRIBUTES](../structs/xalloc_attributes.md)  
[XMEMALLOC_ROUTINE](../functions/xmemalloc_routine.md)  
[XMEMFREE_ROUTINE](../functions/xmemfree_routine.md)  
  
  

