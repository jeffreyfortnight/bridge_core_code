---
author: sdgmiller
title: "D3D12_TEXTURE_BARRIER (Xbox Series consoles)"
description: "Expresses an access transition for a texture."
kindex: D3D12_TEXTURE_BARRIER
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 9c22aebb05e071adc7efd0a3a715b0f9ef04588f
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_texture_barrier.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_TEXTURE_BARRIER (Xbox Series consoles)  


Describes a texture memory access barrier. Used by texture barriers to indicate when resource memory must be made visible for a specific access type. Layout transitions are needed only for textures.



## Syntax

```cpp
typedef struct D3D12_TEXTURE_BARRIER
{
    D3D12_BARRIER_SYNC SyncBefore;
    D3D12_BARRIER_SYNC SyncAfter;
    D3D12_BARRIER_ACCESS AccessBefore;
    D3D12_BARRIER_ACCESS AccessAfter;
    D3D12_BARRIER_LAYOUT LayoutBefore;
    D3D12_BARRIER_LAYOUT LayoutAfter;
    ID3D12Resource  pResource;
    D3D12_BARRIER_SUBRESOURCE_RANGE Subresources;
    D3D12_TEXTURE_BARRIER_FLAGS Flags;
} D3D12_TEXTURE_BARRIER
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

Access bits corresponding with resource usage since the preceding barrier or the start of **ExecuteCommandLists** scope.


*AccessAfter*  
Type: D3D12_BARRIER_ACCESS

Access bits corresponding with resource usage after the barrier completes.


*LayoutBefore*  
Type: D3D12_BARRIER_LAYOUT

Layout of texture preceding the barrier execution.


*LayoutAfter*  
Type: D3D12_BARRIER_LAYOUT

Layout of texture upon completion of barrier execution.


*pResource*  
Type: ID3D12Resource *

Pointer to the buffer resource being using the barrier.


*Subresources*  
Type: D3D12_BARRIER_SUBRESOURCE_RANGE

Range of texture subresources being barriered.


*Flags*  
Type: D3D12_TEXTURE_BARRIER_FLAGS

Optional flags values.


## Remarks

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also