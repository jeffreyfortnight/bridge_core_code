---
author: sdgmiller
title: "D3D12_CACHED_PIPELINE_STATE"
description: "Stores a pipeline state."
kindex: D3D12_CACHED_PIPELINE_STATE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: f3d5e3cfc0672b0dd5344f6950619799ac5f0f23
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_cached_pipeline_state.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_CACHED_PIPELINE_STATE


Stores a pipeline state.



## Syntax

```cpp
typedef struct D3D12_CACHED_PIPELINE_STATE
{
    const void  pCachedBlob;
    SIZE_T CachedBlobSizeInBytes;
} D3D12_CACHED_PIPELINE_STATE
```

### Members
*pCachedBlob*  
Type: const void *

Specifies pointer that references the memory location of the cache.


*CachedBlobSizeInBytes*  
Type: SIZE_T

Specifies the size of the cache in bytes.


## Remarks

This structure is used by the [D3D12_GRAPHICS_PIPELINE_STATE_DESC](../../d3d12_x/structs/d3d12_graphics_pipeline_state_desc.md) structure, and the [D3D12_COMPUTE_PIPELINE_STATE_DESC](./d3d12_compute_pipeline_state_desc_public.md) structure.

This structure is intended to be filled with the data retrieved from [ID3D12PipelineState::GetCachedBlob](../interfaces/id3d12pipelinestate/methods/id3d12pipelinestate_getcachedblob_public.md). This cached PSO contains data specific to the hardware, driver, and machine that it was retrieved from. Compilation using this data should be faster than compilation without. The rest of the data in the PSO needs to still be valid, and needs to match the cached PSO, otherwise E_INVALIDARG might be returned.

If the driver has been upgraded to a D3D12 driver after the PSO was cached, you might see a D3D12_ERROR_DRIVER_VERSION_MISMATCH return code, or if you're running on a different GPU, the D3D12_ERROR_ADAPTER_NOT_FOUND return code.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

