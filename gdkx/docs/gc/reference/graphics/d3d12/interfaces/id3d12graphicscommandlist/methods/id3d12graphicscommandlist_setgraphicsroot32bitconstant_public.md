---
author: sdgmiller
title: "SetGraphicsRoot32BitConstant"
description: "Sets a constant in the graphics root signature."
kindex: ID3D12GraphicsCommandList::SetGraphicsRoot32BitConstant
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12graphicscommandlist-setgraphicsroot32bitconstant.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12GraphicsCommandList::SetGraphicsRoot32BitConstant


Sets a constant in the graphics root signature.


## Syntax

```cpp
void SetGraphicsRoot32BitConstant(
    UINT RootParameterIndex,
    UINT SrcData,
    UINT DestOffsetIn32BitValues
)
```

### Parameters
*RootParameterIndex [in]*  
Type: UINT

The slot number for binding.


*SrcData [in]*  
Type: UINT

The source data for the constant to set.


*DestOffsetIn32BitValues [in]*  
Type: UINT

The offset, in 32-bit values, to set the constant in the root signature.


### Return value
Type: void

None.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12GraphicsCommandList](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12GraphicsCommandList/id3d12graphicscommandlist_xs.md)

