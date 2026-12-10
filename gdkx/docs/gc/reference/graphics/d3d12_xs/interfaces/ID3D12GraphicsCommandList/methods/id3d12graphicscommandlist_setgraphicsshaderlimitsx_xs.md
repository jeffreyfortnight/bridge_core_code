---
author: sdgmiller
title: "SetGraphicsShaderLimitsX (Xbox Series consoles)"
description: "Sets the graphics shader limits for vertex, domain, geometry, and pixel shaders. Some of the limits are the active shader units, the maximum number of simultaneous waves, and the maximum number of waves that allow CU locking."
kindex:
- ID3D12GraphicsCommandList::SetGraphicsShaderLimitsX
- SetGraphicsShaderLimitsX
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::SetGraphicsShaderLimitsX (Xbox Series consoles)  

Sets the graphics shader limits for vertex, domain, geometry, and pixel shaders. Some of the limits are the active shader units, the maximum number of simultaneous waves, and the maximum number of waves that allow CU locking.  

## Syntax  
  
```cpp
void SetGraphicsShaderLimitsX(  
         BOOL PixelShaderEnabled,  
         BOOL TessellationEnabled,  
         BOOL GeometryShaderEnabled,  
         BOOL GeometryShaderOnChip,  
         BOOL PrimitiveShaderEnabled,
         const D3D12XBOX_GRAPHICS_SHADER_LIMITS_DESC* pShaderLimits  
)  
```  
  
### Parameters  
  
*PixelShaderEnabled* &nbsp;&nbsp;\_In\_  
Type: BOOL  
  
Set to **true** to enable the pixel shader; otherwise, set to **false**.

*TessellationEnabled* &nbsp;&nbsp;\_In\_  
Type: BOOL  
  
Set to **true** to enable the tessellator; otherwise, set to **false**.  

*GeometryShaderEnabled* &nbsp;&nbsp;\_In\_  
Type: BOOL  
  
Set to **true** to enable the geometry shader; otherwise, set to **false**.

*GeometryShaderOnChip* &nbsp;&nbsp;\_In\_  
Type: BOOL  
  
Set to **true** to specify that the generated geometry is kept in GPU memory and does extend into system memory.  

*PrimitiveShaderEnabled* &nbsp;&nbsp;\_In\_  
Type: BOOL  
  
Set to **true** to specify that the current graphics pipeline state object contains a primitive shader, such as a NGG vertex shader.
Setting PrimitiveShaderEnabled to **true** will implicitly set both GeometryShaderEnabled and GeometryShaderOnChip parameters to **true**, as primitive shaders use many of the same GPU hardware registers as legacy on-chip geometry shaders.

*pShaderLimits* &nbsp;&nbsp;\_In\_opt\_  
Type: [D3D12XBOX_GRAPHICS_SHADER_LIMITS_DESC*](../gc\reference\graphics\d3d12_x\structs/d3d12xbox_graphics_shader_limits_desc.md)  
  
A pointer to a [D3D12XBOX_GRAPHICS_SHADER_LIMITS_DESC](../gc\reference\graphics\d3d12_x\structs/d3d12xbox_graphics_shader_limits_desc.md) structure that describes the limits of the compute shader.  
  
### Return value

Type: void
  
None.

## Remarks  
  
**SetGraphicsShaderLimitsX** is used to override the shader limits established by the currently set Pipeline State Object (PSO). The overridden limits persist until the PSO is reset or a new PSO is set; this includes any PSO referenced by [ExecuteIndirect](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12graphicscommandlist-executeindirect).  
  
 **SetGraphicsShaderLimitsX** can't be recorded into a command bundle, and the shader pipeline configuration parameters such as *PixelShaderEnabled* must all match those of the current PSO; if they don't, validation fails the call.  
  
## Requirements  
  
**Header:** d3d12_xs.h
  
**Library:** d3d12_xs.lib
  
**Supported platforms:** Xbox Series consoles  
  
## See also

[ID3D12GraphicsCommandList](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)  
[SetComputeShaderLimitsX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist\methods/id3d12graphicscommandlist_setcomputeshaderlimitsx.md)

