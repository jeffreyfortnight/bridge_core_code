---
author: sdgmiller
title: "EnableShaderInstrumentation"
description: "This method enables tools such as PIX to instrument shaders."
kindex: ID3D12Tools::EnableShaderInstrumentation
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 76216716ea0b4912c8905eaa4aa1b0c91c33d0a9
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12tools-enableshaderinstrumentation.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Tools::EnableShaderInstrumentation


This method enables tools such as PIX to instrument shaders.


## Syntax

```cpp
void EnableShaderInstrumentation(
    BOOL bEnable
)
```

### Parameters
*bEnable*  
Type: BOOL

TRUE to enable shader instrumentation; otherwise, FALSE.


### Return value
Type: void

None.

## Remarks

Do not use this interface in your application, it's not intended or supported for any scenario other than to enable tooling such as PIX.

Developer Mode must be enabled for this interface to respond.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Tools](../gc\reference\graphics\d3d12\interfaces\id3d12tools/id3d12tools_public.md)

