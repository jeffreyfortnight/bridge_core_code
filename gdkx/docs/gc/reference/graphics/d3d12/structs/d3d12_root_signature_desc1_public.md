---
author: sdgmiller
title: "D3D12_ROOT_SIGNATURE_DESC1"
description: "Describes the layout of a root signature version 1.1."
kindex: D3D12_ROOT_SIGNATURE_DESC1
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_root_signature_desc1.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_ROOT_SIGNATURE_DESC1


Describes the layout of a root signature version 1.1.



## Syntax

```cpp
typedef struct D3D12_ROOT_SIGNATURE_DESC1
{
    UINT NumParameters;
    const D3D12_ROOT_PARAMETER1  pParameters;
    UINT NumStaticSamplers;
    const D3D12_STATIC_SAMPLER_DESC  pStaticSamplers;
    D3D12_ROOT_SIGNATURE_FLAGS Flags;
} D3D12_ROOT_SIGNATURE_DESC1
```

### Members
*NumParameters*  
Type: UINT

The number of slots in the root signature. This number is also the number of elements in the <i>pParameters</i> array.


*pParameters*  
Type: const D3D12_ROOT_PARAMETER1 *

An array of [D3D12_ROOT_PARAMETER1](./d3d12_root_parameter1_public.md) structures for the slots in the root signature.


*NumStaticSamplers*  
Type: UINT

Specifies the number of static samplers.


*pStaticSamplers*  
Type: const D3D12_STATIC_SAMPLER_DESC *

Pointer to one or more [D3D12_STATIC_SAMPLER_DESC](./d3d12_static_sampler_desc_public.md) structures.


*Flags*  
Type: D3D12_ROOT_SIGNATURE_FLAGS

Specifies the [D3D12_ROOT_SIGNATURE_FLAGS](../../d3d12_xs/enums/d3d12_root_signature_flags_xs.md) that determine the data volatility.


## Remarks

Use this structure with the [D3D12_VERSIONED_ROOT_SIGNATURE_DESC](./d3d12_versioned_root_signature_desc_public.md) structure.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)



[D3D12_ROOT_SIGNATURE_DESC](./d3d12_root_signature_desc_public.md)



[Root Signature Version 1.1](https://learn.microsoft.com/windows/desktop/direct3d12/root-signature-version-1-1)

