---
author: sdgmiller
title: "D3D12XboxInitializeDefaultGraphicsShaderLimits (Xbox One family)"
description: "Initializes a D3D12XBOX_GRAPHICS_SHADER_LIMITS_DESC structure with default limits."
kindex: D3D12XboxInitializeDefaultGraphicsShaderLimits
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XboxInitializeDefaultGraphicsShaderLimits (Xbox One family)  

Initializes a **D3D12XBOX_GRAPHICS_SHADER_LIMITS_DESC** structure with default limits.  

## Syntax  
  
```cpp
void D3D12XboxInitializeDefaultGraphicsShaderLimits(  
         D3D12XBOX_GRAPHICS_SHADER_LIMITS_DESC* pDesc  
)  
```  
  
### Parameters  
  
*pDesc* &nbsp;&nbsp;  
Type: [D3D12XBOX_GRAPHICS_SHADER_LIMITS_DESC*](../structs/d3d12xbox_graphics_shader_limits_desc.md)  

The address of the structure to initialize.
  
### Return value

Type: void
  
## Remarks  
  
The members of the structure are intialized as follows:  

* *MaxWavesWithLateAllocParameterCache* is set to **D3D12XBOX_SHADER_MAX_WAVES_WITH_LATE_ALLOC_PARAMETER_CACHE_DEFAULT**.
* *VSDisableFlags* is set to [D3D12XBOX_SHADER_UNIT_DISABLE_FLAG_NONE](../enums/d3d12xbox_shader_unit_disable_flags.md).
* *DSDisableFlags* is set to [D3D12XBOX_SHADER_UNIT_DISABLE_FLAG_NONE](../enums/d3d12xbox_shader_unit_disable_flags.md).
* *GSDisableFlags* is set to [D3D12XBOX_SHADER_UNIT_DISABLE_FLAG_NONE](../enums/d3d12xbox_shader_unit_disable_flags.md).
* *PSDisableFlags* is set to [D3D12XBOX_SHADER_UNIT_DISABLE_FLAG_NONE](../enums/d3d12xbox_shader_unit_disable_flags.md).
* *VSMaxWaves* is set to **D3D12XBOX_SHADER_MAX_WAVES_DEFAULT**.
* *HSMaxWaves* is set to **D3D12XBOX_SHADER_MAX_WAVES_DEFAULT**.
* *DSMaxWaves* is set to **D3D12XBOX_SHADER_MAX_WAVES_DEFAULT**.
* *GSMaxWaves* is set to **D3D12XBOX_SHADER_MAX_WAVES_DEFAULT**.
* *PSMaxWaves* is set to **D3D12XBOX_SHADER_MAX_WAVES_DEFAULT**.
* *VSMaxWavesForCuLocking* is set to **D3D12XBOX_SHADER_MAX_WAVES_FOR_CU_LOCKING_DEFAULT**.
* *HSMaxWavesForCuLocking* is set to **D3D12XBOX_SHADER_MAX_WAVES_FOR_CU_LOCKING_DEFAULT**.
* *DSMaxWavesForCuLocking* is set to **D3D12XBOX_SHADER_MAX_WAVES_FOR_CU_LOCKING_DEFAULT**.
* *GSMaxWavesForCuLocking* is set to **D3D12XBOX_SHADER_MAX_WAVES_FOR_CU_LOCKING_DEFAULT**.
* *PSMaxWavesForCuLocking* is set to **D3D12XBOX_SHADER_MAX_WAVES_FOR_CU_LOCKING_DEFAULT**.

## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** Use d3d12_x.h (inline function)
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
[D3D12XboxInitializeDefaultComputeShaderLimits](./d3d12xboxinitializedefaultcomputeshaderlimits.md)
  


