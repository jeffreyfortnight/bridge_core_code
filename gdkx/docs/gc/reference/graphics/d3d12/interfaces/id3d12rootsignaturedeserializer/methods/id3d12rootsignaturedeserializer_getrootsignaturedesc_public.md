---
author: sdgmiller
title: "GetRootSignatureDesc"
description: "Gets the layout of the root signature."
kindex: ID3D12RootSignatureDeserializer::GetRootSignatureDesc
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 1b5d0bcdd134b975a1f3733162ce79e3c37e1754
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12rootsignaturedeserializer-getrootsignaturedesc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12RootSignatureDeserializer::GetRootSignatureDesc


Gets the layout of the root signature.




## Syntax

```cpp
const GetRootSignatureDesc(
)
```

### Parameters
### Return value
Type: const

This method returns a deserialized root signature in a [D3D12_ROOT_SIGNATURE_DESC](../../../structs/d3d12_root_signature_desc_public.md) structure that describes the layout of the root signature.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12RootSignatureDeserializer](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12RootSignature/id3d12rootsignature.md)


