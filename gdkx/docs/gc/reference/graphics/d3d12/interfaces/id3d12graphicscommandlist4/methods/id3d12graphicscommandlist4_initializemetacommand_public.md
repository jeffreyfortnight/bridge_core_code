---
author: sdgmiller
title: "InitializeMetaCommand (Xbox Series consoles)"
description: "Initializes the specified meta command."
kindex: ID3D12GraphicsCommandList4::InitializeMetaCommand
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: f44f0efc2871deb1c4c244f1bd5b5b782360f48b
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12graphicscommandlist4-initializemetacommand.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12GraphicsCommandList4::InitializeMetaCommand (Xbox Series consoles)  


Initializes the specified meta command.

You must initialize a meta command at least once prior (on the GPU's timeline) to executing it. Initializing gives the  implementation the chance to perform any work necessary to accelerate the invocation of the meta command. You must supply the sufficient resource parameters, including the persistent cache resource.


## Syntax

```cpp
void InitializeMetaCommand(
    ID3D12MetaCommand  pMetaCommand,
    const void  pInitializationParametersData,
    SIZE_T InitializationParametersDataSizeInBytes
)
```

### Parameters
*pMetaCommand [in]*  
Type: ID3D12MetaCommand *

A pointer to an [ID3D12MetaCommand](../../id3d12metacommand/id3d12metacommand_public.md) representing the meta command to initialize.


*pInitializationParametersData [in, optional]*  
Type: const void *

An optional pointer to a constant structure containing the values of the parameters for initializing the meta command.


*InitializationParametersDataSizeInBytes [in]*  
Type: SIZE_T

A [SIZE_T](https://learn.microsoft.com/windows/desktop/WinProg/windows-data-types) containing the size of the structure pointed to by <i>pInitializationParametersData</i>, if set, otherwise 0.


### Return value
Type: void

If this method succeeds, it returns <b>S_OK</b>. Otherwise, it returns an <b>HRESULT</b> error code.


## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

[ID3D12GraphicsCommandList4](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12GraphicsCommandList4/id3d12graphicscommandlist4.md)

