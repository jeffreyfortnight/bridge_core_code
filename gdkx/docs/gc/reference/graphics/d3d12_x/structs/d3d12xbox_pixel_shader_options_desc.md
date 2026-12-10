---
author: sdgmiller
title: "D3D12XBOX_PIXEL_SHADER_OPTIONS_DESC (Xbox One family)"
description: "Describes pixel shader options."
kindex: D3D12XBOX_PIXEL_SHADER_OPTIONS_DESC
ms.author: mattbron
ms.topic: reference
edited: 07/04/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PIXEL_SHADER_OPTIONS_DESC (Xbox One family)  

Describes options for the pixel shader.

## Syntax  
  
```cpp
typedef struct D3D12XBOX_PIXEL_SHADER_OPTIONS_DESC {  
    D3D12XBOX_PIXEL_SHADER_OPTION_PER_SAMPLE_ITERATION PerSampleIteration;  
    D3D12XBOX_PIXEL_SHADER_OPTION_ZORDER ZOrder;  
    D3D12XBOX_PIXEL_SHADER_OPTION_TEXKILL TexKill;  
    D3D12XBOX_PIXEL_SHADER_OPTION_EXEC_ON_HIER_FAIL ExecOnHierFail;  
    D3D12XBOX_PIXEL_SHADER_OPTION_EXEC_ON_NOOP ExecOnNoop;  
    D3D12XBOX_PIXEL_SHADER_OPTION_DEPTH_BEFORE_SHADER DepthBeforeShader;  
    D3D12XBOX_PIXEL_SHADER_OPTION_CONSERVATIVE_Z_EXPORT ConservativeZExport;  
    D3D12XBOX_PIXEL_SHADER_OPTION_OUT_OF_ORDER_RASTERIZATION OutOfOrderRasterization;  
} D3D12XBOX_PIXEL_SHADER_OPTIONS_DESC  
```
  
### Members  
  
*PerSampleIteration*  
Type: [D3D12XBOX_PIXEL_SHADER_OPTION_PER_SAMPLE_ITERATION](../enums/d3d12xbox_pixel_shader_option_per_sample_iteration.md)  
  
A **D3D12XBOX_PIXEL_SHADER_OPTION_PER_SAMPLE_ITERATION** enumeration value that specifies whether per-sample execution of the pixel shader is enabled.  
  
*ZOrder*  
Type: [D3D12XBOX_PIXEL_SHADER_OPTION_ZORDER](../enums/d3d12xbox_pixel_shader_option_zorder.md)  
  
A **D3D12XBOX_PIXEL_SHADER_OPTION_ZORDER** enumeration value that controls pixel shader depth testing.  
  
*TexKill*  
Type: [D3D12XBOX_PIXEL_SHADER_OPTION_TEXKILL](../enums/d3d12xbox_pixel_shader_option_texkill.md)  
  
A **D3D12XBOX_PIXEL_SHADER_OPTION_TEXKILL** enumeration value that controls the pixel kill by the pixel shader.  
  
*ExecOnHierFail*  
Type: [D3D12XBOX_PIXEL_SHADER_OPTION_EXEC_ON_HIER_FAIL](../enums/d3d12xbox_pixel_shader_option_exec_on_hier_fail.md)  
  
A **D3D12XBOX_PIXEL_SHADER_OPTION_EXEC_ON_HIER_FAIL** enumeration value that controls testing of the pixel shader depth.  
  
*ExecOnNoop*  
Type: [D3D12XBOX_PIXEL_SHADER_OPTION_EXEC_ON_NOOP](../enums/d3d12xbox_pixel_shader_option_exec_on_noop.md)  
  
A **D3D12XBOX_PIXEL_SHADER_OPTION_EXEC_ON_NOOP** enumeration value that controls testing of the pixel shader depth.  
  
*DepthBeforeShader*  
Type: [D3D12XBOX_PIXEL_SHADER_OPTION_DEPTH_BEFORE_SHADER](../enums/d3d12xbox_pixel_shader_option_depth_before_shader.md)  
  
A **D3D12XBOX_PIXEL_SHADER_OPTION_DEPTH_BEFORE_SHADER** enumeration value that controls testing of the pixel shader depth.  
  
*ConservativeZExport*  
Type: [D3D12XBOX_PIXEL_SHADER_OPTION_CONSERVATIVE_Z_EXPORT](../enums/d3d12xbox_pixel_shader_option_conservative_z_export.md)  
  
A **D3D12XBOX_PIXEL_SHADER_OPTION_CONSERVATIVE_Z_EXPORT** enumeration value that forces z exports to be either less than or greater than the source z value.  
  
*OutOfOrderRasterization*  
Type: [D3D12XBOX_PIXEL_SHADER_OPTION_OUT_OF_ORDER_RASTERIZATION](../enums/d3d12xbox_pixel_shader_option_out_of_order_rasterization.md)  
  
A **D3D12XBOX_PIXEL_SHADER_OPTION_OUT_OF_ORDER_RASTERIZATION** enumeration value that controls Out-Of-Order (OoO) Rasterization.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  
  

