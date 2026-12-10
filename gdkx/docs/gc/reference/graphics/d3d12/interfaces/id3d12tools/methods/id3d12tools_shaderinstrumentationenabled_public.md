---
author: sdgmiller
title: "ShaderInstrumentationEnabled"
description: "Determines whether shader instrumentation is enabled."
kindex: ID3D12Tools::ShaderInstrumentationEnabled
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 9ae255c36e6dbcbd143439a2d6306c06030e2fa3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12tools-shaderinstrumentationenabled.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Tools::ShaderInstrumentationEnabled


Determines whether shader instrumentation is enabled.




## Syntax

```cpp
BOOL ShaderInstrumentationEnabled(
)
```

### Parameters
### Return value
Type: BOOL

Returns TRUE if shader instrumentation is enabled; otherwise FALSE.


## Remarks

Do not use this interface in your application, it's not intended or supported for any scenario other than to enable tooling such as PIX.

Developer Mode must be enabled for this interface to respond.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Tools](../gc\reference\graphics\d3d12\interfaces\id3d12tools/id3d12tools_public.md)

