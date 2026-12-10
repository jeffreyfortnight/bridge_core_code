---
author: sdgmiller
title: "D3D12_TEXTURE_LAYOUT (Xbox One family)"
description: "Specifies the options for texture layouts. On Xbox, this enumeration includes the D3D12XBOX_ extension members."
kindex: D3D12_TEXTURE_LAYOUT
ms.author: mattbron
ms.topic: reference
edited: 07/25/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_TEXTURE_LAYOUT (Xbox One family)  

Specifies the options for texture layouts. On Xbox, this enumeration includes the D3D12XBOX_ extension members.  

## Syntax  
  
```cpp
typedef enum D3D12_TEXTURE_LAYOUT
{  
    D3D12_TEXTURE_LAYOUT_UNKNOWN = 0,  
    D3D12_TEXTURE_LAYOUT_ROW_MAJOR = 1,  
    D3D12_TEXTURE_LAYOUT_64KB_UNDEFINED_SWIZZLE = 2,  
    D3D12_TEXTURE_LAYOUT_64KB_STANDARD_SWIZZLE = 3,  
    D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_COMP_DEPTH_0 = 0x100,  
    D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_COMP_DEPTH_1 = 0x101,  
    D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_COMP_DEPTH_2 = 0x102,  
    D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_COMP_DEPTH_3 = 0x103,  
    D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_COMP_DEPTH_4 = 0x104,  
    D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_UNC_DEPTH_5 = 0x105,  
    D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_UNC_DEPTH_6 = 0x106,  
    D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_UNC_DEPTH_7 = 0x107,  
    D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_LINEAR = 0x108,  
    D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_1D_DISPLAY = 0x109,  
    D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_2D_DISPLAY = 0x10A,  
    D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_TILED_DISPLAY = 0x10B,  
    D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_TILED_2D_DISPLAY = 0x10C,  
    D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_1D_THIN = 0x10D,  
    D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_2D_THIN = 0x10E,  
    D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_3D_THIN = 0x10F,  
    D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_TILED_1D_THIN = 0x110,  
    D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_TILED_2D_THIN = 0x111,  
    D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_TILED_3D_THIN = 0x112,  
    D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_1D_THICK = 0x113,  
    D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_2D_THICK = 0x114,  
    D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_3D_THICK = 0x115,  
    D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_TILED_1D_THICK = 0x116,  
    D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_TILED_2D_THICK = 0x117,  
    D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_TILED_3D_THICK = 0x118,  
    D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_2D_XTHICK = 0x119,  
    D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_3D_XTHICK = 0x11A,  
    D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_LINEAR_GENERAL = 0x11F,  
    D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_MASK = 0x11F,  
} D3D12_TEXTURE_LAYOUT  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_TEXTURE_LAYOUT_UNKNOWN | The texture layout is unknown. |  
| D3D12_TEXTURE_LAYOUT_ROW_MAJOR | Data for the texture is stored in row major order (also known as pitch-linear order). |  
| D3D12_TEXTURE_LAYOUT_64KB_UNDEFINED_SWIZZLE | The layouts within 64KB tiles and tail mip packing are up to the driver. There's no standardized swizzle pattern. |  
| D3D12_TEXTURE_LAYOUT_64KB_STANDARD_SWIZZLE | A default texture uses the standardized swizzle pattern. |  
| D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_COMP_DEPTH_0 | Tile mode is COMP_DEPTH_0. Compressed depth is the normal mode for operating the depth/stencil hardware. There are multiple variants of COMP_DEPTH, for handling how the depth/stencil unit processes stencil buffers with MSAA. |  
| D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_COMP_DEPTH_1 | Tile mode is COMP_DEPTH_1. |  
| D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_COMP_DEPTH_2 | Tile mode is COMP_DEPTH_2. |  
| D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_COMP_DEPTH_3 | Tile mode is COMP_DEPTH_3. |  
| D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_COMP_DEPTH_4 | Tile mode is COMP_DEPTH_4. |  
| D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_UNC_DEPTH_5 | Tile mode is UNC_DEPTH_5. Uncompressed depth is not used by the driver at this time. There are multiple variants of UNC_DEPTH, for handling how the depth/stencil unit processes stencil buffers with MSAA. |  
| D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_UNC_DEPTH_6 | Tile mode is UNC_DEPTH_6. |  
| D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_UNC_DEPTH_7 | Tile mode is UNC_DEPTH_7. |  
| D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_LINEAR | Tile mode is LINEAR. There's no microtiling or macrotiling. |  
| D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_1D_DISPLAY | Tile mode is 1D_DISPLAY. Display microtiling is an 8x8x1 microtile with a pattern optimized for display scan-out. |  
| D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_2D_DISPLAY | Tile mode is 2D_DISPLAY. |  
| D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_TILED_DISPLAY | Tile mode is TILED_DISPLAY. Use with D3D-tiled resources. |  
| D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_TILED_2D_DISPLAY | Tile mode is TILED_2D_DISPLAY. Use with D3D-tiled resources. 2D is for microtiling and macrotiling. |  
| D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_1D_THIN | Tile mode is 1D_THIN. THIN means the default microtiling mode is used: 8x8x1 microtile. |  
| D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_2D_THIN | Tile mode is 2D_THIN. |  
| D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_3D_THIN | Tile mode is 3D_THIN. |  
| D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_TILED_1D_THIN | Tile mode is TILED_1D_THIN. Use with D3D-tiled resources. 1D is for microtiling only. |  
| D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_TILED_2D_THIN | Tile mode is TILED_2D_THIN. Use with D3D-tiled resources. 2D is for microtiling and macrotiling. |  
| D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_TILED_3D_THIN | Tile mode is TILED_3D_THIN. Use with D3D-tiled resources. 3D is two levels of macrotiling plus microtiling. |  
| D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_1D_THICK | Tile mode is 1D_THICK. THICK and XTHICK are special microtiling patterns, designed to be used with array and volume textures, which the driver does not use at this time. THICK is an 8x8x4 microtiling pattern and is not compatible with the use of a render target or a depth stencil. XTHICK is an 8x8x8 microtiling pattern and is not compatible with the use of a render target or a depth stencil. |  
| D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_2D_THICK | Tile mode is 2D_THICK. THICK and XTHICK are special microtiling patterns, designed to be used with array and volume textures, which the driver does not use at this time. |  
| D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_3D_THICK | Tile mode is 3D_THICK. THICK and XTHICK are special microtiling patterns, designed to be used with array and volume textures, which the driver does not use at this time. |  
| D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_TILED_1D_THICK | Tile mode is TILED_1D_THICK and is designed to be used with D3D-tiled resources. 1D is for microtiling only. THICK and XTHICK are special microtiling patterns, designed to be used with array and volume textures, which the driver does not use at this time. |  
| D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_TILED_2D_THICK | Tile mode is TILED_2D_THICK. Use with D3D-tiled resources. 2D is for microtiling and macrotiling. THICK and XTHICK are special microtiling patterns, designed to be used with array and volume textures, which the driver does not use at this time. |  
| D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_TILED_3D_THICK | Tile mode is TILED_3D_THICK. Use with D3D-tiled resources. 3D is two levels of macrotiling plus microtiling. THICK and XTHICK are special microtiling patterns, designed to be used with array and volume textures, which the driver does not use at this time. |  
| D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_2D_XTHICK | Tile mode is 2D_XTHICK. THICK and XTHICK are special microtiling patterns, designed to be used with array and volume textures, which the driver does not use at this time. |  
| D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_3D_XTHICK | Tile mode is 3D_XTHICK. THICK and XTHICK are special microtiling patterns, designed to be used with array and volume textures, which the driver does not use at this time. |  
| D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_LINEAR_GENERAL | Tile mode is LINEAR_GENERAL. There's no microtiling or macrotiling. D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_LINEAR_GENERAL is not compatible with mipmaps; we recommend using D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_LINEAR, instead. |  
| D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_MASK | A bit-mask that corresponds to the bits used to define an Xbox custom texture layout (Xbox tile mode). |  
  
## Remarks  

The [D3D12_RESOURCE_DESC](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_resource_desc) structure uses this enumeration.

The Microsoft Game Development Kit (GDK) for Xbox One defines the extension members in this enumeration, starting with **D3D12XBOX_TEXTURE_LAYOUT_TILE_MODE_COMP_DEPTH_0**. For information about the non-Xbox&ndash;specific version of this enumeration and about swizzle patterns, see [D3D12_TEXTURE_LAYOUT](https://learn.microsoft.com/windows/desktop/api/d3d12/ne-d3d12-d3d12_texture_layout).
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  

