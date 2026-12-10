---
author: sdgmiller
title: "D3D12_SHADER_BYTECODE"
description: "Describes shader data. (D3D12_SHADER_BYTECODE)"
kindex: D3D12_SHADER_BYTECODE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_shader_bytecode.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_SHADER_BYTECODE


Describes shader data.



## Syntax

```cpp
typedef struct D3D12_SHADER_BYTECODE
{
    const void  pShaderBytecode;
    SIZE_T BytecodeLength;
} D3D12_SHADER_BYTECODE
```

### Members
*pShaderBytecode*  
Type: const void *

A pointer to a memory block that contains the shader data.


*BytecodeLength*  
Type: SIZE_T

The size, in bytes, of the shader data that the <b>pShaderBytecode</b> member points to.


## Remarks

The [D3D12_GRAPHICS_PIPELINE_STATE_DESC](../../d3d12_x/structs/d3d12_graphics_pipeline_state_desc.md) and [D3D12_COMPUTE_PIPELINE_STATE_DESC](./d3d12_compute_pipeline_state_desc_public.md) objects contain <b>D3D12_SHADER_BYTECODE</b> structures that describe various shader types.

When loading a shader from FXC/DXC, this may be the entire compiled blob as is loaded from disk.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_SHADER_BYTECODE](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-shader-bytecode)

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

