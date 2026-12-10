---
author: sdgmiller
title: "CreateCommandSignature"
description: "This method creates a command signature."
kindex: ID3D12Device::CreateCommandSignature
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device-createcommandsignature.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device::CreateCommandSignature


This method creates a command signature.


## Syntax

```cpp
HRESULT CreateCommandSignature(
    const D3D12_COMMAND_SIGNATURE_DESC  pDesc,
    ID3D12RootSignature  pRootSignature,
    const IID & riid,
    void  ppvCommandSignature
)
```

### Parameters
*pDesc [in]*  
Type: const D3D12_COMMAND_SIGNATURE_DESC *

Describes the command signature to be created with the [D3D12_COMMAND_SIGNATURE_DESC](../../../structs/d3d12_command_signature_desc_public.md) structure.


*pRootSignature [in, optional]*  
Type: ID3D12RootSignature *

Specifies the  [ID3D12RootSignature](../../id3d12rootsignature/id3d12rootsignature_public.md) that the command signature applies to.


The root signature is required if any of the commands in the signature will update bindings on the pipeline. If the only command present is a draw or dispatch, the root signature parameter can be set to NULL.


*riid*  
Type: const IID &

The globally unique identifier (<b>GUID</b>) for the command signature interface ([ID3D12CommandSignature](../../id3d12commandsignature/id3d12commandsignature_public.md)).
The <b>REFIID</b>, or <b>GUID</b>, of the interface to the command signature can be obtained by using the __uuidof() macro.
For example, __uuidof(<b>ID3D12CommandSignature</b>) will get the <b>GUID</b> of the interface to a command signature.


*ppvCommandSignature [out, optional]*  
Type: void **

Specifies a pointer, that on successful completion of the method will point to the created command signature ([ID3D12CommandSignature](../../id3d12commandsignature/id3d12commandsignature_public.md)).


### Return value
Type: HRESULT

This method returns one of the [Direct3D 12 Return Codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Device](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)

