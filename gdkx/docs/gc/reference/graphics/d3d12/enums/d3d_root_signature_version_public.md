---
author: sdgmiller
title: "D3D_ROOT_SIGNATURE_VERSION"
description: "Specifies the version of root signature layout."
kindex: D3D_ROOT_SIGNATURE_VERSION
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d_root_signature_version.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D_ROOT_SIGNATURE_VERSION


Specifies the version of root signature layout.



## Syntax

```cpp
typedef enum D3D_ROOT_SIGNATURE_VERSION
{
    D3D_ROOT_SIGNATURE_VERSION_1 = 1,
    D3D_ROOT_SIGNATURE_VERSION_1_0 = 1,
    D3D_ROOT_SIGNATURE_VERSION_1_1 = 2
} D3D_ROOT_SIGNATURE_VERSION
```

## Constants

| Constant | Description |
| --- | --- |
| D3D_ROOT_SIGNATURE_VERSION_1 | Version one of root signature layout.  |
| D3D_ROOT_SIGNATURE_VERSION_1_0 | Version one of root signature layout.  |
| D3D_ROOT_SIGNATURE_VERSION_1_1 | Version 1.1  of root signature layout. Refer to [Root Signature Version 1.1](https://learn.microsoft.com/windows/desktop/direct3d12/root-signature-version-1-1).  |

## Remarks

This enum is used by the following structures and methods.

* [D3D12_VERSIONED_ROOT_SIGNATURE_DESC](../structs/d3d12_versioned_root_signature_desc_public.md)
* [D3D12_FEATURE_DATA_ROOT_SIGNATURE](../structs/d3d12_feature_data_root_signature_public.md)
* [GetRootSignatureDescAtVersion](../interfaces/id3d12versionedrootsignaturedeserializer/methods/id3d12versionedrootsignaturedeserializer_getrootsignaturedescatversion_public.md)
* [D3D12SerializeRootSignature](../functions/d3d12serializerootsignature_public.md)

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
