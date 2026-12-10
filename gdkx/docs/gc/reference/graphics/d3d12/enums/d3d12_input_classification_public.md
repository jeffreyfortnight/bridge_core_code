---
author: sdgmiller
title: "D3D12_INPUT_CLASSIFICATION"
description: "Identifies the type of data contained in an input slot."
kindex: D3D12_INPUT_CLASSIFICATION
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_input_classification.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_INPUT_CLASSIFICATION


Identifies the type of data contained in an input slot.



## Syntax

```cpp
typedef enum D3D12_INPUT_CLASSIFICATION
{
    D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA = 0,
    D3D12_INPUT_CLASSIFICATION_PER_INSTANCE_DATA = 1
} D3D12_INPUT_CLASSIFICATION
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA | Input data is per-vertex data.  |
| D3D12_INPUT_CLASSIFICATION_PER_INSTANCE_DATA | Input data is per-instance data.  |

## Remarks

Specify one of these values in the member of a [D3D12_INPUT_ELEMENT_DESC](../structs/d3d12_input_element_desc_public.md) structure to specify the type of data for the input element of a pipeline state object.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
