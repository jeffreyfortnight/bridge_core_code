---
author: sdgmiller
title: "D3D12XBOX_PRESENT_PLANE_SCALE_FILTER (Xbox One family)"
description: "Scale filter selection for upsampling from a source plane resource to a destination display."
kindex: D3D12XBOX_PRESENT_PLANE_SCALE_FILTER
ms.author: mattbron
ms.topic: reference
edited: 07/31/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PRESENT_PLANE_SCALE_FILTER (Xbox One family)  

Settings that specify how to scale filter selection for upsampling from a source plane resource to a destination display.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_PRESENT_PLANE_SCALE_FILTER
{
    D3D12XBOX_PRESENT_PLANE_SCALE_FILTER_DEFAULT          = 0x0,
    D3D12XBOX_PRESENT_PLANE_UPSCALE_FILTER_BILINEAR       = 0x1,
    D3D12XBOX_PRESENT_PLANE_UPSCALE_FILTER_SINC4          = 0x2,
    D3D12XBOX_PRESENT_PLANE_UPSCALE_FILTER_LANCZOS4       = 0x3,
    D3D12XBOX_PRESENT_PLANE_UPSCALE_FILTER_LANCZOS6       = 0x4,
    D3D12XBOX_PRESENT_PLANE_UPSCALE_FILTER_LANCZOS6_SOFT  = 0x5,
    D3D12XBOX_PRESENT_PLANE_UPSCALE_FILTER_LANCZOS8       = 0x6,
    D3D12XBOX_PRESENT_PLANE_UPSCALE_FILTER_LANCZOS10      = 0x7,
} D3D12XBOX_PRESENT_PLANE_SCALE_FILTER;
```
  
## Constants  

| Constant | Description |
| --- | --- |
| D3D12XBOX_PRESENT_PLANE_SCALE_FILTER_DEFAULT | Enable default scaling. This is equivalent to D3D12XBOX_PRESENT_PLANE_UPSCALE_FILTER_LANCZOS6. |  
| D3D12XBOX_PRESENT_PLANE_UPSCALE_FILTER_BILINEAR | Enable bilinear scaling. |  
| D3D12XBOX_PRESENT_PLANE_UPSCALE_FILTER_SINC4 | 4-tap SINC. This filter is 4-tap only but does the best job of preserving high frequencies with a subsequent risk of artifacts with aliased content. |  
| D3D12XBOX_PRESENT_PLANE_UPSCALE_FILTER_LANCZOS4 | 4-tap Lanczos. Using a small number of taps produces fewer artifacts but attenuates higher frequencies. |  
| D3D12XBOX_PRESENT_PLANE_UPSCALE_FILTER_LANCZOS6 | 6-tap Lanczos. |  
| D3D12XBOX_PRESENT_PLANE_UPSCALE_FILTER_LANCZOS6_SOFT | 6-tap Lanczos that's using low-pass filtering, which will moderately blur the source. If the source content produces artifacts, experiment with this filter. |  
| D3D12XBOX_PRESENT_PLANE_UPSCALE_FILTER_LANCZOS8 | 8-tap Lanczos. |  
| D3D12XBOX_PRESENT_PLANE_UPSCALE_FILTER_LANCZOS10 | 10-tap Lanczos. Using a large number of taps preserves higher frequencies in the source image but might produce artifacts. |  

## Remarks  
  
`D3D12XBOX_PRESENT_PLANE_SCALE_FILTER` specifies how to scale filter selection for upsampling from a source plane resource to a destination display. 
[D3D12XBOX_PRESENT_PLANE_PARAMETERS](../structs/d3d12xbox_present_plane_parameters.md) uses this enumeration. 
For information about frame scheduling and presentation, see [Frame scheduling and presentation on Xbox One](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/directx/frame-scheduling-and-presentation).

## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also  
  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
  

