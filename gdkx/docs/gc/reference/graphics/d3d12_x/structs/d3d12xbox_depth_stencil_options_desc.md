---
author: sdgmiller
title: "D3D12XBOX_DEPTH_STENCIL_OPTIONS_DESC (Xbox One family)"
description: "Describes depth stencil settings in graphics pipeline state."
kindex: D3D12XBOX_DEPTH_STENCIL_OPTIONS_DESC
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_DEPTH_STENCIL_OPTIONS_DESC (Xbox One family)  

Describes depth stencil settings in graphics pipeline state.  

## Syntax  

```cpp
typedef struct D3D12XBOX_DEPTH_STENCIL_OPTIONS_DESC {  
    BOOL BackFaceDisable;  
    BOOL DepthBoundsDisable;  
    BOOL ColorWritesOnDepthFailEnable;  
    BOOL ColorWritesOnDepthPassDisable;  
    UINT8 StencilReadMaskBack;  
    UINT8 StencilWriteMaskBack;  
    UINT8 StencilTestRefValueFront;  
    UINT8 StencilTestRefValueBack;  
    UINT8 StencilOpRefValueFront;  
    UINT8 StencilOpRefValueBack;  
} D3D12XBOX_DEPTH_STENCIL_OPTIONS_DESC  
```

### Members  

*BackFaceDisable*  
Type: BOOL  

Set to *true* to disable the use of the results of the depth test and stencil test for pixels whose surface normal is facing away from the camera; otherwise *false*.  

*DepthBoundsDisable*  
Type: BOOL  

Set to *true* to disable depth bounds; otherwise *false*.

*ColorWritesOnDepthFailEnable*  
Type: BOOL  

Set to *true* to enable color writes when there is a depth detection failure; otherwise *false*.

*ColorWritesOnDepthPassDisable*  
Type: BOOL  

Set to *true* to disable color writes on a depth pass; otherwise *false*.

*StencilReadMaskBack*  
Type: UINT8  

Enable a stencil read mask for pixels whose surface normal is facing away from the camera.  

*StencilWriteMaskBack*  
Type: UINT8  

Enable a stencil write mask for pixels whose surface normal is facing away from the camera.  

*StencilTestRefValueFront*  
Type: UINT8  

Enable a stencil test reference value for pixels whose surface normal is facing towards the camera.  

*StencilTestRefValueBack*  
Type: UINT8  

Enable a stencil test reference value for pixels whose surface normal is facing away from the camera.  

*StencilOpRefValueFront*  
Type: UINT8  

Enable a stencil operation reference value for pixels whose surface normal is facing towards the camera.  

*StencilOpRefValueBack*  
Type: UINT8  

Enable a stencil operation reference value for pixels whose surface normal is facing away from the camera.  

## Remarks  

The [D3D12XBOX_DERIVED_GRAPHICS_STATE_DESC](./d3d12xbox_derived_graphics_state_desc.md) and [D3D12XBOX_EXTENDED_GRAPHICS_PIPELINE_STATE_DESC](./d3d12xbox_extended_graphics_pipeline_state_desc.md) structures use this structure.  

The formats that support stencilling are **DXGI_FORMAT_D24_UNORM_S8_UINT** and **DXGI_FORMAT_D32_FLOAT_S8X24_UINT**.  

## Requirements  

**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)


