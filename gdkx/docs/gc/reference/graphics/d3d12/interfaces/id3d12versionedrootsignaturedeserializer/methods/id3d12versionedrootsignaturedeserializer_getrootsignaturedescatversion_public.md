---
author: sdgmiller
title: "GetRootSignatureDescAtVersion"
description: "Converts root signature description structures to a requested version."
kindex: ID3D12VersionedRootSignatureDeserializer::GetRootSignatureDescAtVersion
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12versionedrootsignaturedeserializer-getrootsignaturedescatversion.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12VersionedRootSignatureDeserializer::GetRootSignatureDescAtVersion


Converts root signature description structures to a requested version.


## Syntax

```cpp
HRESULT GetRootSignatureDescAtVersion(
    D3D_ROOT_SIGNATURE_VERSION convertToVersion,
    const D3D12_VERSIONED_ROOT_SIGNATURE_DESC  ppDesc
)
```

### Parameters
*convertToVersion*  
Type: <b>[D3D_ROOT_SIGNATURE_VERSION](../../../enums/d3d_root_signature_version_public.md)</b>

Specifies the required [D3D_ROOT_SIGNATURE_VERSION](../../../enums/d3d_root_signature_version_public.md).


*ppDesc [out]*  
Type: const D3D12_VERSIONED_ROOT_SIGNATURE_DESC **

Contains the deserialized root signature in a  [D3D12_VERSIONED_ROOT_SIGNATURE_DESC](../../../structs/d3d12_versioned_root_signature_desc_public.md) structure.


### Return value
Type: HRESULT

This method returns an HRESULT success or error code. The method can fail with E_OUTOFMEMORY.


## Remarks

This method allocates additional storage if needed for the converted root signature (memory owned by the deserializer interface).  If conversion is done, the deserializer interface doesn't free the original deserialized root signature memory - all versions the interface has been asked to convert to are available until the deserializer is destroyed.

Converting a root signature from 1.1 to 1.0 will drop all [D3D12_DESCRIPTOR_RANGE_FLAGS](../../../enums/d3d12_descriptor_range_flags_public.md) and [D3D12_ROOT_DESCRIPTOR_FLAGS](../../../enums/d3d12_root_descriptor_flags_public.md) can be useful for generating compatible root signatures that need to run on old operating systems, though does lose optimization opportunities.  For instance, multiple root signature versions can be serialized and stored with application assets, with the appropriate version used at runtime based on the operating system capabilities.

Converting a root signature from 1.0 to 1.1 just adds the appropriate flags to match 1.0 semantics.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12VersionedRootSignatureDeserializer](../gc\reference\graphics\d3d12\interfaces\id3d12versionedrootsignaturedeserializer/id3d12versionedrootsignaturedeserializer_public.md)



[Root Signature Version 1.1](https://learn.microsoft.com/windows/desktop/direct3d12/root-signature-version-1-1)

