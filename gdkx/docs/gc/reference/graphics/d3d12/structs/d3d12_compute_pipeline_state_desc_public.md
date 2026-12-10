---
author: sdgmiller
title: "D3D12_COMPUTE_PIPELINE_STATE_DESC"
description: "Describes a compute pipeline state object."
kindex: D3D12_COMPUTE_PIPELINE_STATE_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 865d3ba4d23bf4cf8ad44007c14d4495075a74a4
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_compute_pipeline_state_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_COMPUTE_PIPELINE_STATE_DESC


Describes a compute pipeline state object.



## Syntax

```cpp
typedef struct D3D12_COMPUTE_PIPELINE_STATE_DESC
{
    ID3D12RootSignature  pRootSignature;
    D3D12_SHADER_BYTECODE CS;
    UINT NodeMask;
    D3D12_CACHED_PIPELINE_STATE CachedPSO;
    D3D12_PIPELINE_STATE_FLAGS Flags;
} D3D12_COMPUTE_PIPELINE_STATE_DESC
```

### Members
*pRootSignature*  
Type: ID3D12RootSignature *

A pointer to the [ID3D12RootSignature](../interfaces/id3d12rootsignature/id3d12rootsignature_public.md) object.


*CS*  
Type: D3D12_SHADER_BYTECODE

A [D3D12_SHADER_BYTECODE](./d3d12_shader_bytecode_public.md) structure that describes the compute shader.


*NodeMask*  
Type: UINT

For single GPU operation, set this to zero. If there are multiple GPU nodes, set bits to identify the nodes (the  device's physical adapters) for which the compute pipeline state is to apply.
Each bit in the mask corresponds to a single node.
Refer to [Multi-adapter systems](https://learn.microsoft.com/windows/win32/direct3d12/multi-engine).


*CachedPSO*  
Type: D3D12_CACHED_PIPELINE_STATE

A cached pipeline state object, as a [D3D12_CACHED_PIPELINE_STATE](./d3d12_cached_pipeline_state_public.md) structure. pCachedBlob and CachedBlobSizeInBytes may be set to NULL and 0 respectively.


*Flags*  
Type: D3D12_PIPELINE_STATE_FLAGS

A [D3D12_PIPELINE_STATE_FLAGS](../../d3d12_xs/enums/d3d12_pipeline_state_flags_xs.md) enumeration constant such as for "tool debug".


## Remarks

This structure is used by [CreateComputePipelineState](../interfaces/id3d12device/methods/id3d12device_createcomputepipelinestate_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/win32/direct3d12/direct3d-12-structures)

