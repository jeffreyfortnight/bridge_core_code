---
author: sdgmiller
title: "D3D12XBOX_SHADER_SYMBOL_LIST (Xbox Series consoles)"
description: "Contains function symbols for compute pipeline state with function calls (such as for DXR).  "
kindex: D3D12XBOX_SHADER_SYMBOL_LIST
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_SHADER_SYMBOL_LIST (Xbox Series consoles)  

Contains function symbols for compute pipeline state with function calls (such as for DXR).

## Syntax  
  
```cpp
typedef struct D3D12XBOX_SHADER_SYMBOL_LIST {  
    const D3D12XBOX_SHADER_SYMBOL* pSymbols;  
    D3D12_GPU_VIRTUAL_ADDRESS ShaderAllocationBase;  
    UINT NumSymbols;  
    UINT TotalShaderSize;  
} D3D12XBOX_SHADER_SYMBOL_LIST  
```
  
### Members  
  
*pSymbols*  
Type: const [D3D12XBOX_SHADER_SYMBOL*](./d3d12xbox_shader_symbol_list.md)  
  
Points to the array of symbols
  
*ShaderAllocationBase*  
Type: D3D12_GPU_VIRTUAL_ADDRESS  
  
Base GPU VA of the shader allocation
  
*NumSymbols*  
Type: UINT  
  
Number of symbols
  
*TotalShaderSize*  
Type: UINT  
  
Total size of the shader allocation
  
## Remarks  
  
Only works for compute. Used by XDXR to perform linking of functions into an RTPSO.
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  


