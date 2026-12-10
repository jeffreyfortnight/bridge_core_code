---
author: sdgmiller
title: "Serialize"
description: "Writes the contents of the library to the provided memory, to be provided back to the runtime at a later time."
kindex: ID3D12PipelineLibrary::Serialize
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 76216716ea0b4912c8905eaa4aa1b0c91c33d0a9
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12pipelinelibrary-serialize.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12PipelineLibrary::Serialize


Writes the contents of the library to the provided memory, to be provided back to the runtime at a later time.


## Syntax

```cpp
HRESULT Serialize(
    void  pData,
    SIZE_T DataSizeInBytes
)
```

### Parameters
*pData [out]*  
Type: void *

Specifies a pointer to the data. This memory must be readable and writable up to the input size. This data can be saved and provided to [CreatePipelineLibrary](../../id3d12device1/methods/id3d12device1_createpipelinelibrary_public.md) at a later time, including future instances of this or other processes. The data becomes invalidated if the runtime or driver is updated, and is not portable to other hardware or devices.


*DataSizeInBytes*  
Type: SIZE_T

The size provided must be at least the size returned from [GetSerializedSize](./id3d12pipelinelibrary_getserializedsize_public.md).


### Return value
Type: HRESULT

This method returns an HRESULT success or error code, including E_INVALIDARG if the buffer provided isn't big enough.


## Remarks

Refer to the remarks and examples for [CreatePipelineLibrary](../../id3d12device1/methods/id3d12device1_createpipelinelibrary_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12PipelineLibrary](../gc\reference\graphics\d3d12\interfaces\id3d12pipelinelibrary/id3d12pipelinelibrary_public.md)


