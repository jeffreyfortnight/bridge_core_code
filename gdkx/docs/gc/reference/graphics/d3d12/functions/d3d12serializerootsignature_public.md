---
author: sdgmiller
title: "D3D12SerializeRootSignature"
description: "Serializes a root signature version 1.0 that can be passed to ID3D12Device::CreateRootSignature."
kindex: D3D12SerializeRootSignature
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 1244cc2ddfa253e1c15a9ebab0b79ba50e4a4ca6
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-d3d12serializerootsignature.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12SerializeRootSignature


Serializes a root signature version 1.0 that can be passed to [ID3D12Device::CreateRootSignature](../interfaces/id3d12device/methods/id3d12device_createrootsignature_public.md).


## Syntax

```cpp
HRESULT D3D12SerializeRootSignature(
    const D3D12_ROOT_SIGNATURE_DESC  pRootSignature,
    D3D_ROOT_SIGNATURE_VERSION Version,
    ID3DBlob  ppBlob,
    ID3DBlob  ppErrorBlob
)
```

### Parameters
*pRootSignature [in]*  
Type: const D3D12_ROOT_SIGNATURE_DESC *

The description of the root signature, as a pointer to a [D3D12_ROOT_SIGNATURE_DESC](../structs/d3d12_root_signature_desc_public.md) structure.


*Version [in]*  
Type: D3D_ROOT_SIGNATURE_VERSION

A [D3D_ROOT_SIGNATURE_VERSION](../enums/d3d_root_signature_version_public.md)-typed value that specifies the version of root signature.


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

This function has been superceded by [D3D12SerializeVersionedRootSignature](./d3d12serializeversionedrootsignature_public.md) as of the Windows 10 Anniversary Update (14393).

If an application procedurally generates a [D3D12_ROOT_SIGNATURE_DESC](../structs/d3d12_root_signature_desc_public.md) data structure, it must pass a pointer to this <b>D3D12_ROOT_SIGNATURE_DESC</b> in a call to <b>D3D12SerializeRootSignature</b> to make the serialized form.
The application then passes the serialized form to which <i>ppBlob</i> points into [ID3D12Device::CreateRootSignature](../interfaces/id3d12device/methods/id3d12device_createrootsignature_public.md).


If a shader has been authored with a root signature in it, the compiled shader will contain a serialized root signature in it already. In this case, pass the compiled shader blob to [ID3D12Device::CreateRootSignature](../interfaces/id3d12device/methods/id3d12device_createrootsignature_public.md) to obtain the runtime root signature object.


The function signature PFN_D3D12_SERIALIZE_ROOT_SIGNATURE is provided as a typedef, so that you can use dynamic linking techniques ([GetProcAddress](https://learn.microsoft.com/windows/desktop/api/libloaderapi/nf-libloaderapi-getprocaddress)) instead of statically linking.



#### Examples

Create an empty root signature.


```cpp
CD3DX12_ROOT_SIGNATURE_DESC rootSignatureDesc;
rootSignatureDesc.Init(0, nullptr, 0, nullptr, D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT);

ComPtr<ID3DBlob> signature;
ComPtr<ID3DBlob> error;
ThrowIfFailed(D3D12SerializeRootSignature(&rootSignatureDesc, D3D_ROOT_SIGNATURE_VERSION_1, &signature, &error));
ThrowIfFailed(m_device->CreateRootSignature(0, signature->GetBufferPointer(), signature->GetBufferSize(), IID_PPV_ARGS(&m_rootSignature)));

```


Refer to the [Example Code in the D3D12 Reference](https://learn.microsoft.com/windows/desktop/direct3d12/notes-on-example-code).

<div class="code"></div>

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Functions](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-functions)



[Creating a Root Signature](https://learn.microsoft.com/windows/desktop/direct3d12/creating-a-root-signature)

