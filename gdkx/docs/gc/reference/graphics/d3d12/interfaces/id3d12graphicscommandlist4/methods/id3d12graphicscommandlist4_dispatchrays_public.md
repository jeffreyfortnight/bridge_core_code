---
author: sdgmiller
title: "DispatchRays (Xbox Series consoles)"
description: "Launch the threads of a ray generation shader."
kindex: ID3D12GraphicsCommandList4::DispatchRays
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: b35e195314350c27fcd0c24b3a71f2d9b9e458d3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12graphicscommandlist4-dispatchrays.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12GraphicsCommandList4::DispatchRays (Xbox Series consoles)  


Launch the threads of a ray generation shader.


## Syntax

```cpp
void DispatchRays(
    const D3D12_DISPATCH_RAYS_DESC  pDesc
)
```

### Parameters
*pDesc [in]*  
Type: const D3D12_DISPATCH_RAYS_DESC *

A description of the ray dispatch


### Return value
Type: void

None.

## Remarks

This method can be called from graphics or compute command lists and bundles.



A raytracing pipeline state must be set on the command list. Otherwise, the behavior of this call is undefined.

There are 3 dimensions passed in to set the grid size:  width/height/depth.  These dimensions are constrained such that width * height * depth &lt;= 2^30. Exceeding this produces undefined behavior.
If any grid dimension is 0, no threads are launched.

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

[ID3D12GraphicsCommandList4](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12GraphicsCommandList4/id3d12graphicscommandlist4.md)

