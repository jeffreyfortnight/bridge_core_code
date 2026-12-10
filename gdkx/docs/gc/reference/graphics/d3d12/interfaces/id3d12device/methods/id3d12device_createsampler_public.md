---
author: sdgmiller
title: "CreateSampler"
description: "Create a sampler object that encapsulates sampling information for a texture."
kindex: ID3D12Device::CreateSampler
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device-createsampler.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device::CreateSampler


Create a sampler object that encapsulates sampling information for a texture.


## Syntax

```cpp
void CreateSampler(
    const D3D12_SAMPLER_DESC  pDesc,
    D3D12_CPU_DESCRIPTOR_HANDLE DestDescriptor
)
```

### Parameters
*pDesc [in]*  
Type: const D3D12_SAMPLER_DESC *

A pointer to a [D3D12_SAMPLER_DESC](../../../structs/d3d12_sampler_desc_public.md) structure that describes the sampler.


*DestDescriptor [in]*  
Type: D3D12_CPU_DESCRIPTOR_HANDLE

Describes the CPU descriptor handle that represents the start of the heap that holds the sampler.


### Return value
Type: void

None.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Device](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)

