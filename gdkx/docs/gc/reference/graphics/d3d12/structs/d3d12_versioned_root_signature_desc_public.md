---
author: sdgmiller
title: "D3D12_VERSIONED_ROOT_SIGNATURE_DESC"
description: "Holds any version of a root signature description, and is designed to be used with serialization/deserialization functions."
kindex: D3D12_VERSIONED_ROOT_SIGNATURE_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_versioned_root_signature_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_VERSIONED_ROOT_SIGNATURE_DESC


Holds any version of a root signature description, and is designed to be used with serialization/deserialization functions.



## Syntax

```cpp
typedef struct D3D12_VERSIONED_ROOT_SIGNATURE_DESC
{
    D3D_ROOT_SIGNATURE_VERSION Version;
    D3D12_ROOT_SIGNATURE_DESC Desc_1_0;
    D3D12_ROOT_SIGNATURE_DESC1 Desc_1_1;
} D3D12_VERSIONED_ROOT_SIGNATURE_DESC
```

### Members
*Version*  
Type: D3D_ROOT_SIGNATURE_VERSION

Specifies one member of D3D_ROOT_SIGNATURE_VERSION that determines the contents of the union.


*Desc_1_0*  
Type: D3D12_ROOT_SIGNATURE_DESC

Specifies a [D3D12_ROOT_SIGNATURE_DESC](./d3d12_root_signature_desc_public.md) (version 1.0).


*Desc_1_1*  
Type: D3D12_ROOT_SIGNATURE_DESC1

Specifies a [D3D12_ROOT_SIGNATURE_DESC1](./d3d12_root_signature_desc1_public.md) (version 1.1).


## Remarks

Use this structure with the following methods.

<ul>
<li>
[GetRootSignatureDescAtVersion](../interfaces/id3d12versionedrootsignaturedeserializer/methods/id3d12versionedrootsignaturedeserializer_getrootsignaturedescatversion_public.md)
</li>
<li>
[GetUnconvertedRootSignatureDesc](../interfaces/id3d12versionedrootsignaturedeserializer/methods/id3d12versionedrootsignaturedeserializer_getunconvertedrootsignaturedesc_public.md)
</li>
<li>
[D3D12SerializeVersionedRootSignature](../functions/d3d12serializeversionedrootsignature_public.md)
</li>
</ul>
Refer to the helper structure [CD3DX12_VERSIONED_ROOT_SIGNATURE_DESC](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-versioned-root-signature-desc).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)



[Root Signature Version 1.1](https://learn.microsoft.com/windows/desktop/direct3d12/root-signature-version-1-1)

