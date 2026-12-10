---
author: sdgmiller
title: "SetPixelShaderDepthForceZOrderX (Xbox One family)"
description: "Forces Z-order to be taken from shader directives."
kindex:
- ID3D12GraphicsCommandList::SetPixelShaderDepthForceZOrderX
- SetPixelShaderDepthForceZOrderX
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::SetPixelShaderDepthForceZOrderX (Xbox One family)  

Forces Z-order to be taken from shader directives.  

## Syntax  
  
```cpp
void SetPixelShaderDepthForceZOrderX(  
         BOOL ForceOrder  
)  
```  
  
### Parameters  
  
*ForceOrder* &nbsp;&nbsp;\_In\_  
Type: BOOL  
  
Set to *true* to force the shader to define the Z-order.  
  
### Return value

Type: void
  
## Remarks  
  
Some rendering passes might benefit from the RE_Z order in the pixel shader. RE_Z specifies that the depth test is performed before and after the pixel shader is run. Performing a depth test before and after the pixel shader is run shows benefits on items such as foliage, grass, and alpha-tested billboard geometry, especially when we're writing into a fat GBuffer or when the pixel shader is sufficiently long: that is, greater than 1500 clock cycles.
  
The following shader #defines enforce one of the four available modes on the shader:

* **__XBOX_FORCE_PS_ZORDER_LATE_Z**  
* **__XBOX_FORCE_PS_ZORDER_EARLY_Z_THEN_LATE_Z**
* **__XBOX_FORCE_PS_ZORDER_RE_Z**  
* **__XBOX_FORCE_PS_ZORDER_EARLY_Z_THEN_RE_Z**
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)  
[D3D12XBOX_PIXEL_SHADER_OPTION_ZORDER](../../../enums/d3d12xbox_pixel_shader_option_zorder.md)  
[XboxSetPixelShaderOptions](../../cd3dx12xbox_pipeline_state_stream_parse_helper/methods/cd3dx12xbox_pipeline_state_stream_parse_helper_xboxsetpixelshaderoptions.md)  
[XboxSetPixelShaderOptions](../../cd3dx12xbox_pipeline_state_stream_parse_helper/methods/cd3dx12xbox_pipeline_state_stream_parse_helper_xboxsetpixelshaderoptions.md)

