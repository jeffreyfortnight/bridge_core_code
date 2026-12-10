---
author: sdgmiller
title: "D3D12_ROOT_SIGNATURE_DESC"
description: "Describes the layout of a root signature version 1.0."
kindex: D3D12_ROOT_SIGNATURE_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: b5c677c5046ebe7fea49bc57d3c0795a0bd14430
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_root_signature_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_ROOT_SIGNATURE_DESC


Describes the layout of a root signature version 1.0.



## Syntax

```cpp
typedef struct D3D12_ROOT_SIGNATURE_DESC
{
    UINT NumParameters;
    const D3D12_ROOT_PARAMETER  pParameters;
    UINT NumStaticSamplers;
    const D3D12_STATIC_SAMPLER_DESC  pStaticSamplers;
    D3D12_ROOT_SIGNATURE_FLAGS Flags;
} D3D12_ROOT_SIGNATURE_DESC
```

### Members
*NumParameters*  
Type: UINT

The number of slots in the root signature. This number is also the number of elements in the <i>pParameters</i> array.


*pParameters*  
Type: const D3D12_ROOT_PARAMETER *

An array of [D3D12_ROOT_PARAMETER](./d3d12_root_parameter_public.md) structures for the slots in the root signature.


*NumStaticSamplers*  
Type: UINT

Specifies the number of static samplers.


*pStaticSamplers*  
Type: const D3D12_STATIC_SAMPLER_DESC *

Pointer to one or more [D3D12_STATIC_SAMPLER_DESC](./d3d12_static_sampler_desc_public.md) structures.


*Flags*  
Type: D3D12_ROOT_SIGNATURE_FLAGS

A combination of [D3D12_ROOT_SIGNATURE_FLAGS](../../d3d12_xs/enums/d3d12_root_signature_flags_xs.md)-typed values that are combined by using a bitwise OR operation.
The resulting value specifies options for the root signature layout.


## Remarks

This structure is used by the [D3D12SerializeRootSignature](../functions/d3d12serializerootsignature_public.md) function
and is returned by the [ID3D12RootSignatureDeserializer::GetRootSignatureDesc](../interfaces/id3d12rootsignaturedeserializer/methods/id3d12rootsignaturedeserializer_getrootsignaturedesc_public.md) method.


There is one graphics root signature, and one compute root signature.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_ROOT_SIGNATURE_DESC](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-root-signature-desc)



[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)



[Creating a Root Signature](https://learn.microsoft.com/windows/desktop/direct3d12/creating-a-root-signature)



[D3D12_ROOT_PARAMETER_TYPE](../enums/d3d12_root_parameter_type_public.md)



[D3D12_ROOT_SIGNATURE_DESC1](./d3d12_root_signature_desc1_public.md)



[D3D12_VERSIONED_ROOT_SIGNATURE_DESC](./d3d12_versioned_root_signature_desc_public.md)



[Using constants directly in the root signature](https://learn.microsoft.com/windows/desktop/direct3d12/using-constants-directly-in-the-root-signature)



[Using descriptors directly in the root signature](https://learn.microsoft.com/windows/desktop/direct3d12/using-descriptors-directly-in-the-root-signature)

