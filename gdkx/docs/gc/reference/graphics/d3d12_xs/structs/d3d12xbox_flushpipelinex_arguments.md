---
author: sdgmiller
title: "D3D12XBOX_FLUSHPIPELINEX_ARGUMENTS (Xbox Series consoles)"
description: "Xbox extension for Execute Indirect."
kindex: D3D12XBOX_FLUSHPIPELINEX_ARGUMENTS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_FLUSHPIPELINEX_ARGUMENTS (Xbox Series consoles)  

Xbox extension for Execute Indirect.

## Syntax  
  
```cpp
typedef struct D3D12XBOX_FLUSHPIPELINEX_ARGUMENTS {  
    UINT FlushFlags;  
} D3D12XBOX_FLUSHPIPELINEX_ARGUMENTS  
```
  
### Members  
  
*FlushFlags*  
Type: UINT  
  
See [D3D12XBOX_FLUSH](../../d3d12_x/enums/d3d12xbox_flush.md).

Note: Currently only these flags are supported:  

- D3D12XBOX_FLUSH_NONE
- D3D12XBOX_FLUSH_BOP_VS_PARTIAL
- D3D12XBOX_FLUSH_BOP_PS_PARTIAL
- D3D12XBOX_FLUSH_BOP_CS_PARTIAL
- D3D12XBOX_FLUSH_BOP_COLOR_BLOCK_DATA
- D3D12XBOX_FLUSH_BOP_COLOR_BLOCK_META
- D3D12XBOX_FLUSH_BOP_DEPTH_BLOCK_DATA
- D3D12XBOX_FLUSH_BOP_DEPTH_BLOCK_META
- D3D12XBOX_FLUSH_BOP_TEXTURE_L1_L2_MASK
  
## Remarks  
  
Enables the flushing of GPU caches and blocks as a part of Execute Indirect and is the equivalent of the FlushPipelineX direct command list API.
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  

[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

