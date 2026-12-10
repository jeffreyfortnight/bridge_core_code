---
author: sdgmiller
title: "CreateRootSignature"
description: "Creates a root signature layout."
kindex: ID3D12Device::CreateRootSignature
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 853cad16578c3a1fcfd7118e9bc2afe836df1a36
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device-createrootsignature.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device::CreateRootSignature


Creates a root signature layout.


## Syntax

```cpp
HRESULT CreateRootSignature(
    UINT nodeMask,
    const void  pBlobWithRootSignature,
    SIZE_T blobLengthInBytes,
    const IID & riid,
    void  ppvRootSignature
)
```

### Parameters
*nodeMask [in]*  
Type: UINT

For single GPU operation, set this to zero. If there are multiple GPU nodes, set bits to identify the nodes (the  device's physical adapters) to which the root signature is to apply.
Each bit in the mask corresponds to a single node.
Refer to [Multi-adapter systems](https://learn.microsoft.com/windows/win32/direct3d12/multi-engine).


*pBlobWithRootSignature [in]*  
Type: const void *

A pointer to the source data for the serialized signature.


*blobLengthInBytes [in]*  
Type: <b>[SIZE_T](https://learn.microsoft.com/windows/win32/WinProg/windows-data-types)</b>

The size, in bytes, of the block of memory that <i>pBlobWithRootSignature</i> points to.


*riid*  
Type: const IID &

The globally unique identifier (<b>GUID</b>) for the root signature interface. See Remarks.
An input parameter.


*ppvRootSignature [out]*  
Type: void **

A pointer to a memory block that receives a pointer to the root signature.


### Return value
Type: HRESULT

Returns <b>S_OK</b> if successful; otherwise, returns one of the [Direct3D 12 Return Codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).


This method returns <b>E_INVALIDARG</b> if the blob that <i>pBlobWithRootSignature</i> points to is invalid.


## Remarks

If an application procedurally generates a [D3D12_ROOT_SIGNATURE_DESC](../../../structs/d3d12_root_signature_desc_public.md) data structure, it must pass a pointer to this <b>D3D12_ROOT_SIGNATURE_DESC</b> in a call to [D3D12SerializeRootSignature](../../../functions/d3d12serializerootsignature_public.md) to make the serialized form.
The application then passes the serialized form to <i>pBlobWithRootSignature</i> in a call to <b>ID3D12Device::CreateRootSignature</b>.


The <b>REFIID</b>, or <b>GUID</b>, of the interface to the root signature layout can be obtained by using the __uuidof() macro.
For example, __uuidof([ID3D12RootSignature](../../id3d12rootsignature/id3d12rootsignature_public.md)) will get the <b>GUID</b> of the interface to a root signature.



#### Examples

The [D3D12HelloTriangle](https://learn.microsoft.com/windows/win32/direct3d12/working-samples) sample uses <b>ID3D12Device::CreateRootSignature</b> as follows:


Create an empty root signature.


```cpp
CD3DX12_ROOT_SIGNATURE_DESC rootSignatureDesc;
rootSignatureDesc.Init(0, nullptr, 0, nullptr, D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT);

ComPtr<ID3DBlob> signature;
ComPtr<ID3DBlob> error;
ThrowIfFailed(D3D12SerializeRootSignature(&rootSignatureDesc, D3D_ROOT_SIGNATURE_VERSION_1, &signature, &error));
ThrowIfFailed(m_device->CreateRootSignature(0, signature->GetBufferPointer(), signature->GetBufferSize(), IID_PPV_ARGS(&m_rootSignature)));

```

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Device](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)

