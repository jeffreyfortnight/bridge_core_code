---
author: sdgmiller
title: "Write32BitValueBottomOfShaderX (Xbox One family)"
description: "Writes a 32-bit value at the bottom of the shader, to a specified destination in memory."
kindex: ID3D12GraphicsCommandList::Write32BitValueBottomOfShaderX
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::Write32BitValueBottomOfShaderX (Xbox One family)  

Writes a 32-bit value from the bottom of the shader to a specified destination in memory.  

## Syntax  
  
```cpp
void Write32BitValueBottomOfShaderX(  
         D3D12_GPU_VIRTUAL_ADDRESS Destination,  
         UINT Value,  
         D3D12XBOX_SHADER_STAGE ShaderStage  
)  
```  
  
### Parameters  
  
*Destination* &nbsp;&nbsp;\_In\_  
Type: [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/win32/direct3d12/d3d12_gpu_virtual_address)  
  
The base address of graphics memory at which to write the value. The address must be 4-byte aligned.  

*Value* &nbsp;&nbsp;\_In\_  
Type: UINT  

The 32-bit value to write to the specified memory location.  

*ShaderStage* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_SHADER_STAGE](../../../enums/d3d12xbox_shader_stage.md)  

The shader stage.  

### Return value

Type: void
  
None.
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)

