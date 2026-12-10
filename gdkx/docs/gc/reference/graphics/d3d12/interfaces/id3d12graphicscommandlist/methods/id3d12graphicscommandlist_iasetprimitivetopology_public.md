---
author: sdgmiller
title: "IASetPrimitiveTopology"
description: "Bind information about the primitive type, and data order that describes input data for the input assembler stage. (ID3D12GraphicsCommandList.IASetPrimitiveTopology)"
kindex: ID3D12GraphicsCommandList::IASetPrimitiveTopology
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12graphicscommandlist-iasetprimitivetopology.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12GraphicsCommandList::IASetPrimitiveTopology


Bind information about the primitive type, and data order that describes input data for the input assembler stage.


## Syntax

```cpp
void IASetPrimitiveTopology(
    D3D12_PRIMITIVE_TOPOLOGY PrimitiveTopology
)
```

### Parameters
*PrimitiveTopology [in]*  
Type: D3D12_PRIMITIVE_TOPOLOGY

The type of primitive and ordering of the primitive data (see [D3D_PRIMITIVE_TOPOLOGY](https://learn.microsoft.com/windows/desktop/api/d3dcommon/ne-d3dcommon-d3d_primitive_topology)).


### Return value
Type: void

None.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[D3D12_PRIMITIVE_TOPOLOGY_TYPE](../gc\reference\graphics\d3d12_x\enums/d3d12_primitive_topology_type.md)



[ID3D12GraphicsCommandList](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12GraphicsCommandList/id3d12graphicscommandlist_xs.md)

