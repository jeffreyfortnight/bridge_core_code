---
author: sdgmiller
title: "D3D12CreateVersionedRootSignatureDeserializer"
description: "Generates an interface that can return the deserialized data structure, via GetUnconvertedRootSignatureDesc."
kindex: D3D12CreateVersionedRootSignatureDeserializer
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 76216716ea0b4912c8905eaa4aa1b0c91c33d0a9
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-d3d12createversionedrootsignaturedeserializer.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12CreateVersionedRootSignatureDeserializer


Generates an interface that can return the deserialized data structure, via [GetUnconvertedRootSignatureDesc](../interfaces/id3d12versionedrootsignaturedeserializer/methods/id3d12versionedrootsignaturedeserializer_getunconvertedrootsignaturedesc_public.md).


## Syntax

```cpp
HRESULT D3D12CreateVersionedRootSignatureDeserializer(
    LPCVOID pSrcData,
    SIZE_T SrcDataSizeInBytes,
    const IID & pRootSignatureDeserializerInterface,
    void  ppRootSignatureDeserializer
)
```

### Parameters
*pSrcData [in]*  
Type: LPCVOID

A pointer to the source data for the serialized root signature.


*SrcDataSizeInBytes [in]*  
Type: SIZE_T

The size, in bytes, of the block of memory that <i>pSrcData</i> points to.


*pRootSignatureDeserializerInterface [in]*  
Type: const IID &

The globally unique identifier (<b>GUID</b>) for the root signature deserializer interface. See remarks.


*ppRootSignatureDeserializer [out]*  
Type: void **

A pointer to a memory block that receives a pointer to the root signature deserializer.


### Return value
Type: HRESULT

Returns <b>S_OK</b> if successful; otherwise, returns one of the [Direct3D 12 Return Codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).


## Remarks

If an application has a serialized root signature already or has a compiled shader that contains a root signature and wants to determine the layout definition, it can call <b>D3D12CreateVersionedRootSignatureDeserializer</b> to generate a [ID3D12VersionedRootSignatureDeserializer](../interfaces/id3d12versionedrootsignaturedeserializer/id3d12versionedrootsignaturedeserializer_public.md) interface. [ID3D12VersionedRootSignatureDeserializer::GetRootSignatureDescAtVersion](../interfaces/id3d12versionedrootsignaturedeserializer/methods/id3d12versionedrootsignaturedeserializer_getrootsignaturedescatversion_public.md) can return the deserialized data structure
([D3D12_ROOT_SIGNATURE_DESC1](../structs/d3d12_root_signature_desc1_public.md)).
<b>ID3D12VersionedRootSignatureDeserializer</b> just owns the lifetime of the memory for the deserialized data structure.


The <b>REFIID</b>, or <b>GUID</b>, of the interface to the root signature deserializer can be obtained by using the __uuidof() macro. For example, __uuidof([ID3D12VersionedRootSignatureDeserializer](../interfaces/id3d12versionedrootsignaturedeserializer/id3d12versionedrootsignaturedeserializer_public.md)) will get the <b>GUID</b> of the interface to a root signature deserializer.


The function signature PFN_D3D12_CREATE_ROOT_SIGNATURE_DESERIALIZER is provided as a typedef, so that you can use dynamic linking techniques ([GetProcAddress](https://learn.microsoft.com/windows/desktop/api/libloaderapi/nf-libloaderapi-getprocaddress)) instead of statically linking.


This function supercedes [D3D12CreateRootSignatureDeserializer](./d3d12createrootsignaturedeserializer_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Functions](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-functions)



[Creating a Root Signature](https://learn.microsoft.com/windows/desktop/direct3d12/creating-a-root-signature)



[Root Signature Version 1.1](https://learn.microsoft.com/windows/desktop/direct3d12/root-signature-version-1-1)

