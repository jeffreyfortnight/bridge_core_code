---
author: sdgmiller
title: "XBTCCreateLinearTexture"
description: "Creates and allocates a texture container for a linear texture."
kindex: XBTCCreateLinearTexture
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCCreateLinearTexture  

Creates and allocates a texture container for a linear texture.

## Syntax  
  
```cpp
HRESULT XBTCCreateLinearTexture(  
         XBTCTextureContainer** ppLinearTexture,  
         XBTC_TEX_DIMENSION Dimension,  
         DXGI_FORMAT Format,  
         size_t Width,  
         size_t Height,  
         size_t DepthOrArraySize,  
         int8_t MipCount  
)  
```  
  
### Parameters  
  
*ppLinearTexture* &nbsp;&nbsp;\_Out\_  
Type: XBTCTextureContainer\*\*  
  
A pointer to an `XBTCTextureContainer`.
  
*Dimension* &nbsp;&nbsp;\_In\_  
Type: [XBTC_TEX_DIMENSION](../enums/xbtc_tex_dimension.md)  
  
Selection from the enum of texture dimensions.
  
*Format* &nbsp;&nbsp;\_In\_  
Type: DXGI_FORMAT  
  
Texture format (for BCPack).
  
*Width* &nbsp;&nbsp;\_In\_  
Type: size_t  
  
Width in pixels of mip 0.
  
*Height* &nbsp;&nbsp;\_In\_  
Type: size_t  
  
Height in pixels of mip 0.
  
*DepthOrArraySize* &nbsp;&nbsp;\_In\_  
Type: size_t  
  
Total depth size or size of the array.
  
*MipCount* &nbsp;&nbsp;\_In\_  
Type: int8_t  
  
Total number of levels of detail (LODs). Passing -1 will reserve the full mip chain.  
  
### Return value
  
Type: HRESULT
  
Returns `S_OK` if successful; otherwise, it returns an HRESULT error code.
  
## Remarks  
  
`XBTCCreateLinearTexture` creates and allocates a texture container for a linear texture.
The generic texture arrangement is similar to a DirectX DirectDraw Surface (DDS) file.  
In memory, subresources are compactly arranged in ascending order. 
Largest resolution mip levels precede smallest with regard to LOD indices. 
Texture arrays have contiguous mip chains for each array element. 
For more information about texture dimensionality, see [XBTC_TEX_DIMENSION](../enums/xbtc_tex_dimension.md).
  
## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
## See also  
  
[XBTC_TEXTURE_INFO](../structs/xbtc_texture_info.md)
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  

  
  


