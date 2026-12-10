---
author: sdgmiller
title: "D3D12_TEXTURE_ADDRESS_MODE (Xbox One family)"
description: "Specifies the technique for resolving texture coordinates that are outside the boundaries of a texture."
kindex: D3D12_TEXTURE_ADDRESS_MODE
ms.author: mattbron
ms.topic: reference
edited: 07/25/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_TEXTURE_ADDRESS_MODE (Xbox One family)  

Specifies the technique for resolving texture coordinates that are outside the boundaries of a texture.  

## Syntax  
  
```cpp
typedef enum D3D12_TEXTURE_ADDRESS_MODE
{  
    D3D12_TEXTURE_ADDRESS_MODE_WRAP = 1,  
    D3D12_TEXTURE_ADDRESS_MODE_MIRROR = 2,  
    D3D12_TEXTURE_ADDRESS_MODE_CLAMP = 3,  
    D3D12_TEXTURE_ADDRESS_MODE_BORDER = 4,  
    D3D12_TEXTURE_ADDRESS_MODE_MIRROR_ONCE = 5,  
    D3D12XBOX_TEXTURE_ADDRESS_MODE_HALF_BORDER = 6,  
    D3D12XBOX_TEXTURE_ADDRESS_HALF_BORDER = D3D12XBOX_TEXTURE_ADDRESS_MODE_HALF_BORDER,  
    D3D12XBOX_TEXTURE_ADDRESS_MODE_MIRROR_ONCE_BORDER = 7,  
    D3D12XBOX_TEXTURE_ADDRESS_MIRROR_ONCE_BORDER = D3D12XBOX_TEXTURE_ADDRESS_MODE_MIRROR_ONCE_BORDER,  
    D3D12XBOX_TEXTURE_ADDRESS_MODE_MIRROR_ONCE_HALF_BORDER = 8,  
    D3D12XBOX_TEXTURE_ADDRESS_MIRROR_ONCE_HALF_BORDER = D3D12XBOX_TEXTURE_ADDRESS_MODE_MIRROR_ONCE_HALF_BORDER  
} D3D12_TEXTURE_ADDRESS_MODE  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_TEXTURE_ADDRESS_MODE_WRAP | Tile the texture at every (u,v) integer junction. For example, for u values between 0 and 3, the texture is repeated three times. |  
| D3D12_TEXTURE_ADDRESS_MODE_MIRROR | Flip the texture at every (u,v) integer junction. For example, for u values between 0 and 1, the texture is addressed normally; between 1 and 2, the texture is flipped (mirrored); between 2 and 3, the texture is addressed normally again. |  
| D3D12_TEXTURE_ADDRESS_MODE_CLAMP | Set texture coordinates outside [0.0, 1.0] to the texture color at 0.0 or 1.0, respectively. |  
| D3D12_TEXTURE_ADDRESS_MODE_BORDER | Set texture coordinates outside [0.0, 1.0] to the border color specified in D3D12_SAMPLER_DESC or HLSL code. |  
| D3D12_TEXTURE_ADDRESS_MODE_MIRROR_ONCE | Similar to D3D12_TEXTURE_ADDRESS_MODE_MIRROR and D3D12_TEXTURE_ADDRESS_MODE_CLAMP. Take the absolute value of the texture coordinate (thus, mirroring around 0), and then clamp to the maximum value. |  
| D3D12XBOX_TEXTURE_ADDRESS_MODE_HALF_BORDER | Apply a border for texture coordinates outside [0.5, 1.5]. |  
| D3D12XBOX_TEXTURE_ADDRESS_HALF_BORDER | D3D12XBOX_TEXTURE_ADDRESS_MODE_HALF_BORDER |  
| D3D12XBOX_TEXTURE_ADDRESS_MODE_MIRROR_ONCE_BORDER | Mirror the texture once, then switch to the border color. |  
| D3D12XBOX_TEXTURE_ADDRESS_MIRROR_ONCE_BORDER | D3D12XBOX_TEXTURE_ADDRESS_MODE_MIRROR_ONCE_BORDER |  
| D3D12XBOX_TEXTURE_ADDRESS_MODE_MIRROR_ONCE_HALF_BORDER | Mirror the texture once, then switch to TEXTURE_ADDRESS_HALF_BORDER. |  
| D3D12XBOX_TEXTURE_ADDRESS_MIRROR_ONCE_HALF_BORDER | D3D12XBOX_TEXTURE_ADDRESS_MODE_MIRROR_ONCE_HALF_BORDER |  
  
## Remarks

The [D3D12_SAMPLER_DESC](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_sampler_desc) structure uses this enumeration.

The Microsoft Game Development Kit (GDK) for Xbox One defines the extension members in this enumeration, starting with **D3D12XBOX_TEXTURE_ADDRESS_MODE_HALF_BORDER**. For the non-Xbox&ndash;specific version of this enumeration, see [D3D12_TEXTURE_ADDRESS_MODE](https://learn.microsoft.com/windows/desktop/api/d3d12/ne-d3d12-d3d12_texture_address_mode).
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)

