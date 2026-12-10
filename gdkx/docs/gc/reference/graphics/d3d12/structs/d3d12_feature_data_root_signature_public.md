---
author: sdgmiller
title: "D3D12_FEATURE_DATA_ROOT_SIGNATURE"
description: "Indicates root signature version support."
kindex: D3D12_FEATURE_DATA_ROOT_SIGNATURE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_feature_data_root_signature.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_FEATURE_DATA_ROOT_SIGNATURE


Indicates root signature version support.



## Syntax

```cpp
typedef struct D3D12_FEATURE_DATA_ROOT_SIGNATURE
{
    D3D_ROOT_SIGNATURE_VERSION HighestVersion;
} D3D12_FEATURE_DATA_ROOT_SIGNATURE
```

### Members
*HighestVersion*  
Type: D3D_ROOT_SIGNATURE_VERSION

On input, specifies the highest version [D3D_ROOT_SIGNATURE_VERSION](../enums/d3d_root_signature_version_public.md) to check for. On output specifies the highest version, up to the input version specified, actually available.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)



[D3D12_FEATURE](../enums/d3d12_feature_public.md)



[Root Signature Version 1.1](https://learn.microsoft.com/windows/desktop/direct3d12/root-signature-version-1-1)
