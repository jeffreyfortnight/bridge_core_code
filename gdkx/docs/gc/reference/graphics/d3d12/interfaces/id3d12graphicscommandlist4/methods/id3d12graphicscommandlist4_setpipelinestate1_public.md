---
author: sdgmiller
title: "SetPipelineState1 (Xbox Series consoles)"
description: "Sets a state object on the command list."
kindex: ID3D12GraphicsCommandList4::SetPipelineState1
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: b35e195314350c27fcd0c24b3a71f2d9b9e458d3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12graphicscommandlist4-setpipelinestate1.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12GraphicsCommandList4::SetPipelineState1 (Xbox Series consoles)  


Sets a state object on the command list.


## Syntax

```cpp
void SetPipelineState1(
    ID3D12StateObject  pStateObject
)
```

### Parameters
*pStateObject*  
Type: ID3D12StateObject *

The state object to set on the command list. In the current release, this can only be of type [D3D12_STATE_OBJECT_TYPE_RAYTRACING_PIPELINE](../../../enums/d3d12_state_object_type_public.md).


### Return value
Type: void

None.

## Remarks

This method can be called from graphics or compute command lists and bundles.

This method is an alternative to [ID3D12GraphicsCommandList::SetPipelineState](../../id3d12graphicscommandlist/methods/id3d12graphicscommandlist_setpipelinestate_public.md), which is only defined for graphics and compute shaders.  There is only one pipeline state active on a command list at a time, so either call sets the current pipeline state.  The distinction between the calls is that each sets particular types of pipeline state only.  In the current release, <b>SetPipelineState1</b> is only used for setting raytracing pipeline state.

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

[ID3D12GraphicsCommandList4](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12GraphicsCommandList4/id3d12graphicscommandlist4.md)

