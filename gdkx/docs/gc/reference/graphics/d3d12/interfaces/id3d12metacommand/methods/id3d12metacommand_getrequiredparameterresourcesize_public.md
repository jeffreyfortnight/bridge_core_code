---
author: sdgmiller
title: "GetRequiredParameterResourceSize"
description: "Retrieves the amount of memory required for the specified runtime parameter resource for a meta command, for the specified stage."
kindex: ID3D12MetaCommand::GetRequiredParameterResourceSize
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12metacommand-getrequiredparameterresourcesize.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12MetaCommand::GetRequiredParameterResourceSize


Retrieves the amount of memory required for the  specified  runtime parameter resource for a meta command, for the specified stage.


## Syntax

```cpp
UINT64 GetRequiredParameterResourceSize(
    D3D12_META_COMMAND_PARAMETER_STAGE Stage,
    UINT ParameterIndex
)
```

### Parameters
*Stage [in]*  
Type: D3D12_META_COMMAND_PARAMETER_STAGE

A <b>D3D12_META_COMMAND_PARAMETER_STAGE</b> specifying the stage to which the parameter belongs.


*ParameterIndex [in]*  
Type: UINT

The zero-based index of the parameter within the stage.


### Return value
Type: UINT64

The number of bytes required for the  specified  runtime parameter resource.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12MetaCommand](../gc\reference\graphics\d3d12\interfaces\id3d12metacommand/id3d12metacommand_public.md)

