---
author: sdgmiller
title: "D3D12_INPUT_LAYOUT_DESC"
description: "Describes the input-buffer data for the input-assembler stage."
kindex: D3D12_INPUT_LAYOUT_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_input_layout_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_INPUT_LAYOUT_DESC


Describes the input-buffer data for the input-assembler stage.



## Syntax

```cpp
typedef struct D3D12_INPUT_LAYOUT_DESC
{
    const D3D12_INPUT_ELEMENT_DESC  pInputElementDescs;
    UINT NumElements;
} D3D12_INPUT_LAYOUT_DESC
```

### Members
*pInputElementDescs*  
Type: const D3D12_INPUT_ELEMENT_DESC *

An array of [D3D12_INPUT_ELEMENT_DESC](./d3d12_input_element_desc_public.md) structures that describe the data types of the input-assembler stage.


*NumElements*  
Type: UINT

The number of input-data types in the array of input elements that the <b>pInputElementDescs</b> member points to.


## Remarks

This structure is a member of the [D3D12_GRAPHICS_PIPELINE_STATE_DESC](../../d3d12_x/structs/d3d12_graphics_pipeline_state_desc.md) structure.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

