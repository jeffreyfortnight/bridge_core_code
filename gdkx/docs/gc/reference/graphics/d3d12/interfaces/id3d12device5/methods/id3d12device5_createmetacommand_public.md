---
author: sdgmiller
title: "CreateMetaCommand (Xbox Series consoles)"
description: "Creates an instance of the specified meta command."
kindex: ID3D12Device5::CreateMetaCommand
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: b35e195314350c27fcd0c24b3a71f2d9b9e458d3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device5-createmetacommand.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device5::CreateMetaCommand (Xbox Series consoles)  


Creates an instance of the specified meta command.


## Syntax

```cpp
HRESULT CreateMetaCommand(
    const GUID & CommandId,
    UINT NodeMask,
    const void  pCreationParametersData,
    SIZE_T CreationParametersDataSizeInBytes,
    const IID & riid,
    void  ppMetaCommand
)
```

### Parameters
*CommandId [in]*  
Type: const GUID &

A reference to the globally unique identifier (GUID) of the meta command that you wish to instantiate.


*NodeMask [in]*  
Type: UINT

For single-adapter operation, set this to zero. If there are multiple adapter nodes, set a bit to identify the node (one of the device's physical adapters) to which the meta command applies. Each bit in the mask corresponds to a single node. Only one bit must be set. See [Multi-adapter systems](https://learn.microsoft.com/windows/win32/direct3d12/multi-engine).


*pCreationParametersData [in, optional]*  
Type: const void *

An optional pointer to a constant structure containing the values of the parameters for creating the meta command.


*CreationParametersDataSizeInBytes [in]*  
Type: SIZE_T

A [SIZE_T](https://learn.microsoft.com/windows/win32/WinProg/windows-data-types) containing the size of the structure pointed to by <i>pCreationParametersData</i>, if set, otherwise 0.


*riid*  
Type: const IID &

A reference to the globally unique identifier (GUID) of the interface that you wish to be returned in <i>ppMetaCommand</i>. This is expected to be the GUID of [ID3D12MetaCommand](../../id3d12metacommand/id3d12metacommand_public.md).


*ppMetaCommand [out]*  
Type: void **

A pointer to a memory block that receives a pointer to the meta command. This is the address of a pointer to an [ID3D12MetaCommand](../../id3d12metacommand/id3d12metacommand_public.md), representing  the meta command created.


### Return value
Type: HRESULT

If this method succeeds, it returns <b>S_OK</b>. Otherwise, it returns an <b>HRESULT</b> error code.

<table>
<tr>
<th>Return value</th>
<th>Description</th>
</tr>
<tr>
<td width="40%">
<dl>
<dt>DXGI_ERROR_UNSUPPORTED</dt>
</dl>
</td>
<td width="60%">
The current hardware does not support the algorithm being requested

</td>
</tr>
</table>


## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

[ID3D12Device5](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)


