---
author: sdgmiller
title: "EnumerateMetaCommandParameters (Xbox Series consoles)"
description: "Queries reflection metadata about the parameters of the specified meta command."
kindex: ID3D12Device5::EnumerateMetaCommandParameters
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: f44f0efc2871deb1c4c244f1bd5b5b782360f48b
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device5-enumeratemetacommandparameters.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device5::EnumerateMetaCommandParameters (Xbox Series consoles)  


Queries reflection metadata about the parameters of the specified meta command.


## Syntax

```cpp
HRESULT EnumerateMetaCommandParameters(
    const GUID & CommandId,
    D3D12_META_COMMAND_PARAMETER_STAGE Stage,
    UINT  pTotalStructureSizeInBytes,
    UINT  pParameterCount,
    D3D12_META_COMMAND_PARAMETER_DESC  pParameterDescs
)
```

### Parameters
*CommandId [in]*  
Type: const GUID &

A reference to the globally unique identifier (GUID) of the meta command whose parameters you wish to be returned in <i>pParameterDescs</i>.


*Stage [in]*  
Type: D3D12_META_COMMAND_PARAMETER_STAGE

A [D3D12_META_COMMAND_PARAMETER_STAGE](../../../enums/d3d12_meta_command_parameter_stage_public.md) specifying the stage of the parameters that you wish to be included in the query.


*pTotalStructureSizeInBytes [out, optional]*  
Type: UINT *

An optional pointer to a [UINT](https://learn.microsoft.com/windows/desktop/WinProg/windows-data-types) containing the size of the structure containing the parameter values, which you pass when creating/initializing/executing the meta command, as appropriate.


*pParameterCount [in, out]*  
Type: UINT *

A pointer to a [UINT](https://learn.microsoft.com/windows/desktop/WinProg/windows-data-types) containing the number of parameters to query for. This field determines the size of the <i>pParameterDescs</i> array, unless <i>pParameterDescs</i> is <b>nullptr</b>.


*pParameterDescs [out, optional]*  
Type: D3D12_META_COMMAND_PARAMETER_DESC *

An optional pointer to an array of  [D3D12_META_COMMAND_PARAMETER_DESC](../../../structs/d3d12_meta_command_parameter_desc_public.md) containing the descriptions of the parameters. Pass <b>nullptr</b> to have the parameter count returned in <i>pParameterCount</i>.


### Return value
Type: HRESULT

If this method succeeds, it returns <b>S_OK</b>. Otherwise, it returns an <b>HRESULT</b> error code.


## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

[ID3D12Device5](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)


