---
author: sdgmiller
title: "D3D12_BUFFER_BARRIER (Xbox Series consoles)"
description: "Describes a buffer memory access barrier. Used by buffer barriers to indicate when resource memory must be made visible for a specific access type."
kindex: D3D12_BUFFER_BARRIER
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 9c22aebb05e071adc7efd0a3a715b0f9ef04588f
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_buffer_barrier.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_BUFFER_BARRIER (Xbox Series consoles)  


Describes a buffer memory access barrier. Used by buffer barriers to indicate when resource memory must be made visible for a specific access type.



## Syntax

```cpp
typedef struct D3D12_BUFFER_BARRIER
{
    D3D12_BARRIER_SYNC SyncBefore;
    D3D12_BARRIER_SYNC SyncAfter;
    D3D12_BARRIER_ACCESS AccessBefore;
    D3D12_BARRIER_ACCESS AccessAfter;
    ID3D12Resource  pResource;
    UINT64 Offset;
    UINT64 Size;
} D3D12_BUFFER_BARRIER
```

### Members
*SyncBefore*  
Type: D3D12_BARRIER_SYNC

Synchronization scope of all preceding GPU work that must be completed before executing the barrier.


*SyncAfter*  
Type: D3D12_BARRIER_SYNC

Synchronization scope of all subsequent GPU work that must wait until the barrier execution is finished.


*AccessBefore*  
Type: D3D12_BARRIER_ACCESS

Access bits corresponding with resource usage since the preceding barrier, or the start of **ExecuteCommandLists** scope.


*AccessAfter*  
Type: D3D12_BARRIER_ACCESS

Access bits corresponding with resource usage after the barrier completes.


*pResource*  
Type: ID3D12Resource *

Pointer to the buffer resource being using the barrier.


*Offset*  
Type: UINT64

Must be 0.


*Size*  
Type: UINT64

Must be either **UINT64_MAX** or the size of the buffer in bytes.


## Remarks

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also