---
author: sdgmiller
title: "D3D12XboxInitializeDefaultTessellationParameters (Xbox One family)"
description: "Initializes a D3D12XBOX_TESSELLATION_PARAMETERS_DESC structure with default limits."
kindex: D3D12XboxInitializeDefaultTessellationParameters
ms.author: mattbron
ms.topic: reference
edited: '08/06/2019'
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XboxInitializeDefaultTessellationParameters (Xbox One family)  

Initializes a **D3D12XBOX_TESSELLATION_PARAMETERS_DESC** structure with default limits.  

## Syntax  
  
```cpp
void D3D12XboxInitializeDefaultTessellationParameters(  
         D3D12XBOX_TESSELLATION_PARAMETERS_DESC* pDesc  
)  
```  
  
### Parameters  
  
*pDesc* &nbsp;&nbsp;  
Type: [D3D12XBOX_TESSELLATION_PARAMETERS_DESC*](../structs/d3d12xbox_tessellation_parameters_desc.md)  

The address of the structure to initialize.  

### Return value

Type: void
  
## Remarks  
  
This helper function initializes the D3D12XBOX_TESSELLATION_PARAMETERS_DESC structure pDesc with default limits.  

```cpp
D3DINLINE void D3D12XboxInitializeDefaultTesselationParameters(D3D12XBOX_TESSELLATION_PARAMETERS_DESC* pDesc)
{
    pDesc->PatchesPerThreadgroup = D3D12XBOX_TESSELLATION_PARAMETERS_PATCHES_PER_THREADGROUP_DEFAULT;
    pDesc->TessellationFactorThreshold = D3D12XBOX_TESSELLATION_PARAMETERS_TESSELLATION_FACTOR_THRESHOLD_DEFAULT;
    pDesc->DsWaveThreshold = D3D12XBOX_TESSELLATION_PARAMETERS_DS_WAVE_THRESHOLD_DEFAULT;
}  
```
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** Use d3d12_x.h (inline function)
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
[D3D12XboxInitializeDefaultGraphicsShaderLimits](./d3d12xboxinitializedefaultgraphicsshaderlimits.md)


