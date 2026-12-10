---
author: sdgmiller
title: "ClearState"
description: "Resets the state of a direct command list back to the state it was in when the command list was created. (ID3D12GraphicsCommandList.ClearState)"
kindex: ID3D12GraphicsCommandList::ClearState
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12graphicscommandlist-clearstate.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12GraphicsCommandList::ClearState


Resets the state of a direct command list back to the state it was in when the command list was created.


## Syntax

```cpp
void ClearState(
    ID3D12PipelineState  pPipelineState
)
```

### Parameters
*pPipelineState [in, optional]*  
Type: ID3D12PipelineState *

A pointer to the [ID3D12PipelineState](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12PipelineState/id3d12pipelinestate_xs.md) object that contains the initial pipeline state for the command list.


### Return value
Type: void

None.

## Remarks

It is invalid to call <b>ClearState</b> on a bundle.  If an app calls <b>ClearState</b> on a bundle, the call to [Close](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md) will return <b>E_FAIL</b>.


When <b>ClearState</b> is called, all currently bound resources are unbound.  The primitive topology is set to [D3D_PRIMITIVE_TOPOLOGY_UNDEFINED](https://learn.microsoft.com/windows/desktop/api/d3dcommon/ne-d3dcommon-d3d_primitive_topology).  Viewports, scissor rectangles, stencil reference value, and the blend factor are set to empty values (all zeros).  Predication is disabled.


The app-provided pipeline state object becomes bound as the currently set pipeline state object.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12GraphicsCommandList](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12GraphicsCommandList/id3d12graphicscommandlist_xs.md)


