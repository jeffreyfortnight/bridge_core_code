---
author: sdgmiller
title: "GetUnconvertedRootSignatureDesc"
description: "Gets the layout of the root signature, without converting between root signature versions."
kindex: ID3D12VersionedRootSignatureDeserializer::GetUnconvertedRootSignatureDesc
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 1b5d0bcdd134b975a1f3733162ce79e3c37e1754
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12versionedrootsignaturedeserializer-getunconvertedrootsignaturedesc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12VersionedRootSignatureDeserializer::GetUnconvertedRootSignatureDesc


Gets the layout of the root signature, without converting between root signature versions.




## Syntax

```cpp
const GetUnconvertedRootSignatureDesc(
)
```

### Parameters
### Return value
Type: const

This method returns a deserialized root signature in a [D3D12_VERSIONED_ROOT_SIGNATURE_DESC](../../../structs/d3d12_versioned_root_signature_desc_public.md) structure that describes the layout of the root signature.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12VersionedRootSignatureDeserializer](../gc\reference\graphics\d3d12\interfaces\id3d12versionedrootsignaturedeserializer/id3d12versionedrootsignaturedeserializer_public.md)



[Root Signature Version 1.1](https://learn.microsoft.com/windows/desktop/direct3d12/root-signature-version-1-1)

