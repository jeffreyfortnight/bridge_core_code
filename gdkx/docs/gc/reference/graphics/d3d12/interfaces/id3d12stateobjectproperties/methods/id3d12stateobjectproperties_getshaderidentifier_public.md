---
author: sdgmiller
title: "GetShaderIdentifier (Xbox Series consoles)"
description: "Retrieves the unique identifier for a shader that can be used in a shader record."
kindex: ID3D12StateObjectProperties::GetShaderIdentifier
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: b35e195314350c27fcd0c24b3a71f2d9b9e458d3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12stateobjectproperties-getshaderidentifier.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12StateObjectProperties::GetShaderIdentifier (Xbox Series consoles)  


Retrieves the unique identifier for a shader that can be used in a shader record.


## Syntax

```cpp
const GetShaderIdentifier(
    LPCWSTR pExportName
)
```

### Parameters
*pExportName*  
Type: LPCWSTR

Entrypoint in the state object for which to retrieve an identifier.


### Return value
Type: const

A pointer to the shader identifier.

The data referenced by this pointer is valid as long as the state object it came from is valid.  The size of the data returned is [D3D12_SHADER_IDENTIFIER_SIZE_IN_BYTES](https://learn.microsoft.com/windows/desktop/direct3d12/constants).  Applications should copy and cache this data to avoid the cost of searching for it in the state object if it will need to be retrieved many times.  The identifier is used in shader records within shader tables in GPU memory, which the app must populate.

The data itself globally identifies the shader, so even if the shader appears in a different state object with same associations, like any root signatures, it will have the same identifier.

If the shader isn't fully resolved in the state object, the return value is <b>nullptr</b>.


## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

[ID3D12StateObjectProperties](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12StateObjectProperties/id3d12stateobjectproperties.md)

