---
author: sdgmiller
title: "SetComputeShaderLimitsX (Xbox One family)"
description: "Sets the compute shader limits, including active shader units, wave and thread group properties, and the SIMD-walking algorithm to be used."
kindex:
- ID3D12GraphicsCommandList::SetComputeShaderLimitsX
- SetComputeShaderLimitsX
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::SetComputeShaderLimitsX (Xbox One family)  

Sets the compute shader limits, including active shader units, wave and thread group properties, and the Single Instruction Multiple Data (SIMD) walking algorithm to use.  

## Syntax  
  
```cpp
void SetComputeShaderLimitsX(  
         const D3D12XBOX_COMPUTE_SHADER_LIMITS_DESC* pShaderLimits  
)  
```  
  
### Parameters  
  
*pShaderLimits* &nbsp;&nbsp;\_In\_opt\_  
Type: [D3D12XBOX_COMPUTE_SHADER_LIMITS_DESC*](../../../structs/d3d12xbox_compute_shader_limits_desc.md)  

  
A pointer to a **D3D12XBOX_COMPUTE_SHADER_LIMITS_DESC** structure that describes the limits of the compute shader.  


  
### Return value

Type: void
  
## Remarks  
  
**SetComputeShaderLimitsX** is used to override the shader limits established by the currently set Pipeline State Object (PSO). The overridden limits persist until the PSO is reset or a new PSO is set; this includes any PSO referenced by [ExecuteIndirect](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12graphicscommandlist-executeindirect).  
  
 **SetComputeShaderLimitsX** can't be recorded into a command bundle.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)  
[SetGraphicsShaderLimitsX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)


