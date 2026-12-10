---
author: sdgmiller
title: "D3D12SerializeVersionedRootSignature"
description: "Serializes a root signature of any version that can be passed to ID3D12Device::CreateRootSignature."
kindex: D3D12SerializeVersionedRootSignature
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 9fbed10150fdf57343900051ddf4fccfb9dafce6
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-d3d12serializeversionedrootsignature.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12SerializeVersionedRootSignature


Serializes a root signature of any version that can be passed to [ID3D12Device::CreateRootSignature](../interfaces/id3d12device/methods/id3d12device_createrootsignature_public.md).


## Syntax

```cpp
HRESULT D3D12SerializeVersionedRootSignature(
    const D3D12_VERSIONED_ROOT_SIGNATURE_DESC  pRootSignature,
    ID3DBlob  ppBlob,
    ID3DBlob  ppErrorBlob
)
```

### Parameters
*pRootSignature [in]*  
Type: const D3D12_VERSIONED_ROOT_SIGNATURE_DESC *

Specifies a [D3D12_VERSIONED_ROOT_SIGNATURE_DESC](../structs/d3d12_versioned_root_signature_desc_public.md) that contains a description of any version of a root signature.


*ppBlob [out]*  
Type: ID3DBlob **

A pointer to a memory block that receives a pointer to the **ID3DBlob** interface that you can use to access the serialized root signature.


*ppErrorBlob [out, optional]*  
Type: ID3DBlob **

A pointer to a memory block that receives a pointer to the **ID3DBlob** interface that you can use to access serializer error messages, or <b>NULL</b> if there are no errors.


### Return value
Type: HRESULT

Returns <b>S_OK</b> if successful; otherwise, returns one of the [Direct3D 12 Return Codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).


## Remarks

If an application procedurally generates a [D3D12_ROOT_SIGNATURE_DESC1](../structs/d3d12_root_signature_desc1_public.md) data structure, it must pass a pointer to this <b>D3D12_ROOT_SIGNATURE_DESC1</b> in a call to <b>D3D12SerializeVersionedRootSignature</b> to make the serialized form.
The application then passes the serialized form to which <i>ppBlob</i> points into [ID3D12Device::CreateRootSignature](../interfaces/id3d12device/methods/id3d12device_createrootsignature_public.md).


If a shader has been authored with a root signature in it, the compiled shader will contain a serialized root signature in it already. In this case, pass the compiled shader blob to [ID3D12Device::CreateRootSignature](../interfaces/id3d12device/methods/id3d12device_createrootsignature_public.md) to obtain the runtime root signature object.

> Note that for Xbox developers, use of HLSL-authored root signatures is strongly recommended.


The function signature PFN_D3D12_SERIALIZE_VERSIONED_ROOT_SIGNATURE is provided as a typedef, so that you can use dynamic linking techniques ([GetProcAddress](https://learn.microsoft.com/windows/desktop/api/libloaderapi/nf-libloaderapi-getprocaddress)) instead of statically linking.


This function was released with the Windows 10 Anniversary Update (14393) and supersedes [D3D12SerializeRootSignature](./d3d12serializerootsignature_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Functions](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-functions)



[Creating a Root Signature](https://learn.microsoft.com/windows/desktop/direct3d12/creating-a-root-signature)



[D3DX12SerializeVersionedRootSignature](https://learn.microsoft.com/windows/desktop/direct3d12/d3dx12serializeversionedrootsignature)



[Root Signature Version 1.1](https://learn.microsoft.com/windows/desktop/direct3d12/root-signature-version-1-1)

