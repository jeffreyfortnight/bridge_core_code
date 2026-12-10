---
author: sdgmiller
title: "SetPipelineStackSize (Xbox Series consoles)"
description: "Set the current pipeline stack size."
kindex: ID3D12StateObjectProperties::SetPipelineStackSize
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: b35e195314350c27fcd0c24b3a71f2d9b9e458d3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12stateobjectproperties-setpipelinestacksize.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12StateObjectProperties::SetPipelineStackSize (Xbox Series consoles)  


Set the current pipeline stack size.


## Syntax

```cpp
void SetPipelineStackSize(
    UINT64 PipelineStackSizeInBytes
)
```

### Parameters
*PipelineStackSizeInBytes*  
Type: UINT64

Stack size in bytes to use during pipeline execution for each shader thread. There can be many thousands of threads in flight at once on the GPU.

If the value is greater than 0xffffffff (the maximum value of a 32-bit UINT) the runtime will drop the call, and the debug layer will print an error, as this is likely the result of summing up invalid stack sizes returned from [GetShaderStackSize](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12StateObject/id3d12stateobject.md) called with invalid parameters, which return 0xffffffff.  In this case, the previously set stack size, or the default, remains.


### Return value
Type: void

None.

## Remarks

This method and [GetPipelineStackSize](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12StateObject/id3d12stateobject.md) are not re-entrant.  This means if calling either or both from separate threads, the app must synchronize on its own.

The runtime drops calls to state objects other than raytracing pipelines, such as collections.

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

[ID3D12StateObjectProperties](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12StateObjectProperties/id3d12stateobjectproperties.md)


