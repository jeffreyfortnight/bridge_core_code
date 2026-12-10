---
author: sdgmiller
title: "GetSerializedSize"
description: "Returns the amount of memory required to serialize the current contents of the database."
kindex: ID3D12PipelineLibrary::GetSerializedSize
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 1b5d0bcdd134b975a1f3733162ce79e3c37e1754
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12pipelinelibrary-getserializedsize.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12PipelineLibrary::GetSerializedSize


Returns the amount of memory required to serialize the current contents of the database.




## Syntax

```cpp
SIZE_T GetSerializedSize(
)
```

### Parameters
### Return value
Type: SIZE_T

This method returns a SIZE_T object, containing the size required in bytes.


## Remarks

Refer to the remarks and examples for [CreatePipelineLibrary](../../id3d12device1/methods/id3d12device1_createpipelinelibrary_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12PipelineLibrary](../gc\reference\graphics\d3d12\interfaces\id3d12pipelinelibrary/id3d12pipelinelibrary_public.md)

