---
author: sdgmiller
title: "DXGI_FORMAT (Xbox Series consoles)"
description: "Resource data formats, including fully-typed and typeless formats. A list of modifiers at the bottom of the page more fully describes each format type."
kindex: DXGI_FORMAT
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# DXGI_FORMAT (Xbox Series consoles)  

Resource data formats, including fully-typed and typeless formats. A list of modifiers at the bottom of the page more fully describes each format type.    

## Syntax  
  
```cpp
typedef enum DXGI_FORMAT    
{  
    DXGI_FORMAT_UNKNOWN = 0,  
    DXGI_FORMAT_R32G32B32A32_TYPELESS = 1,  
    DXGI_FORMAT_R32G32B32A32_FLOAT = 2,  
    DXGI_FORMAT_R32G32B32A32_UINT = 3,  
    DXGI_FORMAT_R32G32B32A32_SINT = 4,  
    DXGI_FORMAT_R32G32B32_TYPELESS = 5,  
    DXGI_FORMAT_R32G32B32_FLOAT = 6,  
    DXGI_FORMAT_R32G32B32_UINT = 7,  
    DXGI_FORMAT_R32G32B32_SINT = 8,  
    DXGI_FORMAT_R16G16B16A16_TYPELESS = 9,  
    DXGI_FORMAT_R16G16B16A16_FLOAT = 10,  
    DXGI_FORMAT_R16G16B16A16_UNORM = 11,  
    DXGI_FORMAT_R16G16B16A16_UINT = 12,  
    DXGI_FORMAT_R16G16B16A16_SNORM = 13,  
    DXGI_FORMAT_R16G16B16A16_SINT = 14,  
    DXGI_FORMAT_R32G32_TYPELESS = 15,  
    DXGI_FORMAT_R32G32_FLOAT = 16,  
    DXGI_FORMAT_R32G32_UINT = 17,  
    DXGI_FORMAT_R32G32_SINT = 18,  
    DXGI_FORMAT_R32G8X24_TYPELESS = 19,  
    DXGI_FORMAT_D32_FLOAT_S8X24_UINT = 20,  
    DXGI_FORMAT_R32_FLOAT_X8X24_TYPELESS = 21,  
    DXGI_FORMAT_X32_TYPELESS_G8X24_UINT = 22,  
    DXGI_FORMAT_R10G10B10A2_TYPELESS = 23,  
    DXGI_FORMAT_R10G10B10A2_UNORM = 24,  
    DXGI_FORMAT_R10G10B10A2_UINT = 25,  
    DXGI_FORMAT_R11G11B10_FLOAT = 26,  
    DXGI_FORMAT_R8G8B8A8_TYPELESS = 27,  
    DXGI_FORMAT_R8G8B8A8_UNORM = 28,  
    DXGI_FORMAT_R8G8B8A8_UNORM_SRGB = 29,  
    DXGI_FORMAT_R8G8B8A8_UINT = 30,  
    DXGI_FORMAT_R8G8B8A8_SNORM = 31,  
    DXGI_FORMAT_R8G8B8A8_SINT = 32,  
    DXGI_FORMAT_R16G16_TYPELESS = 33,  
    DXGI_FORMAT_R16G16_FLOAT = 34,  
    DXGI_FORMAT_R16G16_UNORM = 35,  
    DXGI_FORMAT_R16G16_UINT = 36,  
    DXGI_FORMAT_R16G16_SNORM = 37,  
    DXGI_FORMAT_R16G16_SINT = 38,  
    DXGI_FORMAT_R32_TYPELESS = 39,  
    DXGI_FORMAT_D32_FLOAT = 40,  
    DXGI_FORMAT_R32_FLOAT = 41,  
    DXGI_FORMAT_R32_UINT = 42,  
    DXGI_FORMAT_R32_SINT = 43,  
    DXGI_FORMAT_R24G8_TYPELESS = 44,  
    DXGI_FORMAT_D24_UNORM_S8_UINT = 45,  
    DXGI_FORMAT_R24_UNORM_X8_TYPELESS = 46,  
    DXGI_FORMAT_X24_TYPELESS_G8_UINT = 47,  
    DXGI_FORMAT_R8G8_TYPELESS = 48,  
    DXGI_FORMAT_R8G8_UNORM = 49,  
    DXGI_FORMAT_R8G8_UINT = 50,  
    DXGI_FORMAT_R8G8_SNORM = 51,  
    DXGI_FORMAT_R8G8_SINT = 52,  
    DXGI_FORMAT_R16_TYPELESS = 53,  
    DXGI_FORMAT_R16_FLOAT = 54,  
    DXGI_FORMAT_D16_UNORM = 55,  
    DXGI_FORMAT_R16_UNORM = 56,  
    DXGI_FORMAT_R16_UINT = 57,  
    DXGI_FORMAT_R16_SNORM = 58,  
    DXGI_FORMAT_R16_SINT = 59,  
    DXGI_FORMAT_R8_TYPELESS = 60,  
    DXGI_FORMAT_R8_UNORM = 61,  
    DXGI_FORMAT_R8_UINT = 62,  
    DXGI_FORMAT_R8_SNORM = 63,  
    DXGI_FORMAT_R8_SINT = 64,  
    DXGI_FORMAT_A8_UNORM = 65,  
    DXGI_FORMAT_R1_UNORM = 66,  
    DXGI_FORMAT_R9G9B9E5_SHAREDEXP = 67,  
    DXGI_FORMAT_R8G8_B8G8_UNORM = 68,  
    DXGI_FORMAT_G8R8_G8B8_UNORM = 69,  
    DXGI_FORMAT_BC1_TYPELESS = 70,  
    DXGI_FORMAT_BC1_UNORM = 71,  
    DXGI_FORMAT_BC1_UNORM_SRGB = 72,  
    DXGI_FORMAT_BC2_TYPELESS = 73,  
    DXGI_FORMAT_BC2_UNORM = 74,  
    DXGI_FORMAT_BC2_UNORM_SRGB = 75,  
    DXGI_FORMAT_BC3_TYPELESS = 76,  
    DXGI_FORMAT_BC3_UNORM = 77,  
    DXGI_FORMAT_BC3_UNORM_SRGB = 78,  
    DXGI_FORMAT_BC4_TYPELESS = 79,  
    DXGI_FORMAT_BC4_UNORM = 80,  
    DXGI_FORMAT_BC4_SNORM = 81,  
    DXGI_FORMAT_BC5_TYPELESS = 82,  
    DXGI_FORMAT_BC5_UNORM = 83,  
    DXGI_FORMAT_BC5_SNORM = 84,  
    DXGI_FORMAT_B5G6R5_UNORM = 85,  
    DXGI_FORMAT_B5G5R5A1_UNORM = 86,  
    DXGI_FORMAT_B8G8R8A8_UNORM = 87,  
    DXGI_FORMAT_B8G8R8X8_UNORM = 88,  
    DXGI_FORMAT_R10G10B10_XR_BIAS_A2_UNORM = 89,  
    DXGI_FORMAT_B8G8R8A8_TYPELESS = 90,  
    DXGI_FORMAT_B8G8R8A8_UNORM_SRGB = 91,  
    DXGI_FORMAT_B8G8R8X8_TYPELESS = 92,  
    DXGI_FORMAT_B8G8R8X8_UNORM_SRGB = 93,  
    DXGI_FORMAT_BC6H_TYPELESS = 94,  
    DXGI_FORMAT_BC6H_UF16 = 95,  
    DXGI_FORMAT_BC6H_SF16 = 96,  
    DXGI_FORMAT_BC7_TYPELESS = 97,  
    DXGI_FORMAT_BC7_UNORM = 98,  
    DXGI_FORMAT_BC7_UNORM_SRGB = 99,  
    DXGI_FORMAT_AYUV = 100,  
    DXGI_FORMAT_Y410 = 101,  
    DXGI_FORMAT_Y416 = 102,  
    DXGI_FORMAT_NV12 = 103,  
    DXGI_FORMAT_P010 = 104,  
    DXGI_FORMAT_P016 = 105,  
    DXGI_FORMAT_420_OPAQUE = 106,  
    DXGI_FORMAT_YUY2 = 107,  
    DXGI_FORMAT_Y210 = 108,  
    DXGI_FORMAT_Y216 = 109,  
    DXGI_FORMAT_NV11 = 110,  
    DXGI_FORMAT_AI44 = 111,  
    DXGI_FORMAT_IA44 = 112,  
    DXGI_FORMAT_P8 = 113,  
    DXGI_FORMAT_A8P8 = 114,  
    DXGI_FORMAT_B4G4R4A4_UNORM = 115,  
    DXGI_FORMAT_R10G10B10_7E3_A2_FLOAT = 116,  
    DXGI_FORMAT_R10G10B10_6E4_A2_FLOAT = 117,  
    DXGI_FORMAT_D16_UNORM_S8_UINT = 118,  
    DXGI_FORMAT_R16_UNORM_X8_TYPELESS = 119,  
    DXGI_FORMAT_X16_TYPELESS_G8_UINT = 120,  
    DXGI_FORMAT_P208 = 130,  
    DXGI_FORMAT_V208 = 131,  
    DXGI_FORMAT_V408 = 132,  
    DXGI_FORMAT_SAMPLER_FEEDBACK_MIN_MIP_OPAQUE = 187,  
    DXGI_FORMAT_SAMPLER_FEEDBACK_MIP_REGION_USED_OPAQUE = 188,  
    DXGI_FORMAT_R10G10B10_SNORM_A2_UNORM = 189,  
    DXGI_FORMAT_R4G4_UNORM = 190,  
    DXGI_FORMAT_R24G8_UNORM = 191,  
    DXGI_FORMAT_FORCE_UINT = 0xffffffff  
} DXGI_FORMAT  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| DXGI_FORMAT_UNKNOWN | The format is not known.   |  
| DXGI_FORMAT_R32G32B32A32_TYPELESS | A four-component, 128-bit typeless format that supports 32 bits per channel including alpha. See note 1. |  
| DXGI_FORMAT_R32G32B32A32_FLOAT | A four-component, 128-bit floating-point format that supports 32 bits per channel including alpha. See notes 1,5,8.   |  
| DXGI_FORMAT_R32G32B32A32_UINT | A four-component, 128-bit unsigned-integer format that supports 32 bits per channel including alpha. <sup>1</sup> |  
| DXGI_FORMAT_R32G32B32A32_SINT | A four-component, 128-bit signed-integer format that supports 32 bits per channel including alpha. <sup>1</sup> |  
| DXGI_FORMAT_R32G32B32_TYPELESS | A three-component, 96-bit typeless format that supports 32 bits per color channel. |  
| DXGI_FORMAT_R32G32B32_FLOAT | A three-component, 96-bit floating-point format that supports 32 bits per color channel.<sup>5,8</sup> |  
| DXGI_FORMAT_R32G32B32_UINT | A three-component, 96-bit unsigned-integer format that supports 32 bits per color channel. |  
| DXGI_FORMAT_R32G32B32_SINT | A three-component, 96-bit signed-integer format that supports 32 bits per color channel. |  
| DXGI_FORMAT_R16G16B16A16_TYPELESS | A four-component, 64-bit typeless format that supports 16 bits per channel including alpha. |  
| DXGI_FORMAT_R16G16B16A16_FLOAT | A four-component, 64-bit floating-point format that supports 16 bits per channel including alpha.<sup>5,7</sup> |  
| DXGI_FORMAT_R16G16B16A16_UNORM | A four-component, 64-bit unsigned-normalized-integer format that supports 16 bits per channel including alpha. |  
| DXGI_FORMAT_R16G16B16A16_UINT | A four-component, 64-bit unsigned-integer format that supports 16 bits per channel including alpha. |  
| DXGI_FORMAT_R16G16B16A16_SNORM | A four-component, 64-bit signed-normalized-integer format that supports 16 bits per channel including alpha. |  
| DXGI_FORMAT_R16G16B16A16_SINT | A four-component, 64-bit signed-integer format that supports 16 bits per channel including alpha. |  
| DXGI_FORMAT_R32G32_TYPELESS | A two-component, 64-bit typeless format that supports 32 bits for the red channel and 32 bits for the green channel. |  
| DXGI_FORMAT_R32G32_FLOAT | A two-component, 64-bit floating-point format that supports 32 bits for the red channel and 32 bits for the green channel.<sup>5,8</sup> |  
| DXGI_FORMAT_R32G32_UINT | A two-component, 64-bit unsigned-integer format that supports 32 bits for the red channel and 32 bits for the green channel. |  
| DXGI_FORMAT_R32G32_SINT | A two-component, 64-bit signed-integer format that supports 32 bits for the red channel and 32 bits for the green channel. |  
| DXGI_FORMAT_R32G8X24_TYPELESS | A two-component, 64-bit typeless format that supports 32 bits for the red channel, 8 bits for the green channel, and 24 bits are unused. |  
| DXGI_FORMAT_D32_FLOAT_S8X24_UINT | A 32-bit floating-point component, and two unsigned-integer components (with an additional 32 bits). This format supports 32-bit depth, 8-bit stencil, and 24 bits are unused.<sup>5</sup> |  
| DXGI_FORMAT_R32_FLOAT_X8X24_TYPELESS | A 32-bit floating-point component, and two typeless components (with an additional 32 bits). This format supports 32-bit red channel, 8 bits are unused, and 24 bits are unused.<sup>5</sup> |  
| DXGI_FORMAT_X32_TYPELESS_G8X24_UINT | A 32-bit typeless component, and two unsigned-integer components (with an additional 32 bits). This format has 32 bits unused, 8 bits for green channel, and 24 bits are unused. |  
| DXGI_FORMAT_R10G10B10A2_TYPELESS | A four-component, 32-bit typeless format that supports 10 bits for each color and 2 bits for alpha. |  
| DXGI_FORMAT_R10G10B10A2_UNORM | A four-component, 32-bit unsigned-normalized-integer format that supports 10 bits for each color and 2 bits for alpha. |  
| DXGI_FORMAT_R10G10B10A2_UINT | A four-component, 32-bit unsigned-integer format that supports 10 bits for each color and 2 bits for alpha. |  
| DXGI_FORMAT_R11G11B10_FLOAT | Three partial-precision floating-point numbers encoded into a single 32-bit value (a variant of s10e5, which is sign bit, 10-bit mantissa, and 5-bit biased (15) exponent). <br/><br/>There are no sign bits, and there is a 5-bit biased (15) exponent for each channel, 6-bit mantissa  for R and G, and a 5-bit mantissa for B, as shown in the following illustration.<sup>5,7</sup><br/><br/>![Illustration of the bits in the three partial-precision floating-point numbers](r11g11b10_float.png) |  
| DXGI_FORMAT_R8G8B8A8_TYPELESS | A four-component, 32-bit typeless format that supports 8 bits per channel including alpha. |  
| DXGI_FORMAT_R8G8B8A8_UNORM | A four-component, 32-bit unsigned-normalized-integer format that supports 8 bits per channel including alpha. |  
| DXGI_FORMAT_R8G8B8A8_UNORM_SRGB | A four-component, 32-bit unsigned-normalized integer sRGB format that supports 8 bits per channel including alpha. |  
| DXGI_FORMAT_R8G8B8A8_UINT | A four-component, 32-bit unsigned-integer format that supports 8 bits per channel including alpha. |  
| DXGI_FORMAT_R8G8B8A8_SNORM | A four-component, 32-bit signed-normalized-integer format that supports 8 bits per channel including alpha. |  
| DXGI_FORMAT_R8G8B8A8_SINT | A four-component, 32-bit signed-integer format that supports 8 bits per channel including alpha. |  
| DXGI_FORMAT_R16G16_TYPELESS | A two-component, 32-bit typeless format that supports 16 bits for the red channel and 16 bits for the green channel. |  
| DXGI_FORMAT_R16G16_FLOAT | A two-component, 32-bit floating-point format that supports 16 bits for the red channel and 16 bits for the green channel.<sup>5,7</sup> |  
| DXGI_FORMAT_R16G16_UNORM | A two-component, 32-bit unsigned-normalized-integer format that supports 16 bits each for the green and red channels. |  
| DXGI_FORMAT_R16G16_UINT | A two-component, 32-bit unsigned-integer format that supports 16 bits for the red channel and 16 bits for the green channel. |  
| DXGI_FORMAT_R16G16_SNORM | A two-component, 32-bit signed-normalized-integer format that supports 16 bits for the red channel and 16 bits for the green channel. |  
| DXGI_FORMAT_R16G16_SINT | A two-component, 32-bit signed-integer format that supports 16 bits for the red channel and 16 bits for the green channel. |  
| DXGI_FORMAT_R32_TYPELESS | A single-component, 32-bit typeless format that supports 32 bits for the red channel. |  
| DXGI_FORMAT_D32_FLOAT | A single-component, 32-bit floating-point format that supports 32 bits for depth.<sup>5,8</sup> |  
| DXGI_FORMAT_R32_FLOAT | A single-component, 32-bit floating-point format that supports 32 bits for the red channel.<sup>5,8</sup> |  
| DXGI_FORMAT_R32_UINT | A single-component, 32-bit unsigned-integer format that supports 32 bits for the red channel. |  
| DXGI_FORMAT_R32_SINT | A single-component, 32-bit signed-integer format that supports 32 bits for the red channel. |  
| DXGI_FORMAT_R24G8_TYPELESS | A two-component, 32-bit typeless format that supports 24 bits for the red channel and 8 bits for the green channel. |  
| DXGI_FORMAT_D24_UNORM_S8_UINT | A 32-bit z-buffer format that supports 24 bits for depth and 8 bits for stencil. |  
| DXGI_FORMAT_R24_UNORM_X8_TYPELESS | A 32-bit format, that contains a 24 bit, single-component, unsigned-normalized integer, with an additional typeless 8 bits. This format has 24 bits red channel and 8 bits unused. |  
| DXGI_FORMAT_X24_TYPELESS_G8_UINT | A 32-bit format, that contains a 24 bit, single-component, typeless format,  with an additional 8 bit unsigned integer component. This format has 24 bits unused and 8 bits green channel. |  
| DXGI_FORMAT_R8G8_TYPELESS | A two-component, 16-bit typeless format that supports 8 bits for the red channel and 8 bits for the green channel. |  
| DXGI_FORMAT_R8G8_UNORM | A two-component, 16-bit unsigned-normalized-integer format that supports 8 bits for the red channel and 8 bits for the green channel. |  
| DXGI_FORMAT_R8G8_UINT | A two-component, 16-bit unsigned-integer format that supports 8 bits for the red channel and 8 bits for the green channel. |  
| DXGI_FORMAT_R8G8_SNORM | A two-component, 16-bit signed-normalized-integer format that supports 8 bits for the red channel and 8 bits for the green channel. |  
| DXGI_FORMAT_R8G8_SINT | A two-component, 16-bit signed-integer format that supports 8 bits for the red channel and 8 bits for the green channel. |  
| DXGI_FORMAT_R16_TYPELESS | A single-component, 16-bit typeless format that supports 16 bits for the red channel. |  
| DXGI_FORMAT_R16_FLOAT | A single-component, 16-bit floating-point format that supports 16 bits for the red channel.<sup>5,7</sup> |  
| DXGI_FORMAT_D16_UNORM | A single-component, 16-bit unsigned-normalized-integer format that supports 16 bits for depth. |  
| DXGI_FORMAT_R16_UNORM | A single-component, 16-bit unsigned-normalized-integer format that supports 16 bits for the red channel. |  
| DXGI_FORMAT_R16_UINT | A single-component, 16-bit unsigned-integer format that supports 16 bits for the red channel. |  
| DXGI_FORMAT_R16_SNORM | A single-component, 16-bit signed-normalized-integer format that supports 16 bits for the red channel. |  
| DXGI_FORMAT_R16_SINT | A single-component, 16-bit signed-integer format that supports 16 bits for the red channel. |  
| DXGI_FORMAT_R8_TYPELESS | A single-component, 8-bit typeless format that supports 8 bits for the red channel. |  
| DXGI_FORMAT_R8_UNORM | A single-component, 8-bit unsigned-normalized-integer format that supports 8 bits for the red channel. |  
| DXGI_FORMAT_R8_UINT | A single-component, 8-bit unsigned-integer format that supports 8 bits for the red channel. |  
| DXGI_FORMAT_R8_SNORM | A single-component, 8-bit signed-normalized-integer format that supports 8 bits for the red channel. |  
| DXGI_FORMAT_R8_SINT | A single-component, 8-bit signed-integer format that supports 8 bits for the red channel. |  
| DXGI_FORMAT_A8_UNORM | A single-component, 8-bit unsigned-normalized-integer format for alpha only. |  
| DXGI_FORMAT_R1_UNORM | A single-component, 1-bit unsigned-normalized integer format that supports 1 bit for the red channel. <sup>2</sup>. |  
| DXGI_FORMAT_R9G9B9E5_SHAREDEXP | Three partial-precision floating-point numbers encoded into a single 32-bit value all sharing the same 5-bit exponent (variant of s10e5, which is sign bit, 10-bit mantissa, and 5-bit biased (15) exponent). <br/><br/>There is no sign bit, and there is a shared 5-bit biased (15) exponent and a 9-bit mantissa for each channel, as shown in the following illustration. <sup>6,7</sup>.<br/><br/>![Illustration of the bits in the three partial-precision floating-point numbers](rgbe.png) |  
| DXGI_FORMAT_R8G8_B8G8_UNORM | A four-component, 32-bit unsigned-normalized-integer format. This packed RGB format is analogous to the UYVY format. Each 32-bit block describes a pair of pixels: (R8, G8, B8) and (R8, G8, B8) where the R8/B8 values are repeated, and the G8 values are unique to each pixel. <sup>3</sup><br/><br/>Width must be even. |  
| DXGI_FORMAT_G8R8_G8B8_UNORM | A four-component, 32-bit unsigned-normalized-integer format. This packed RGB format is analogous to the YUY2 format. Each 32-bit block describes a pair of pixels: (R8, G8, B8) and (R8, G8, B8) where the R8/B8 values are repeated, and the G8 values are unique to each pixel. <sup>3</sup><br/><br/>Width must be even. |  
| DXGI_FORMAT_BC1_TYPELESS | Four-component typeless block-compression format. For information about block-compression formats, see <a href="/windows/desktop/direct3d11/texture-block-compression-in-direct3d-11">Texture Block Compression in Direct3D 11</a>. |  
| DXGI_FORMAT_BC1_UNORM | Four-component block-compression format. For information about block-compression formats, see <a href="/windows/desktop/direct3d11/texture-block-compression-in-direct3d-11">Texture Block Compression in Direct3D 11</a>. |  
| DXGI_FORMAT_BC1_UNORM_SRGB | Four-component block-compression format for sRGB data. For information about block-compression formats, see <a href="/windows/desktop/direct3d11/texture-block-compression-in-direct3d-11">Texture Block Compression in Direct3D 11</a>. |  
| DXGI_FORMAT_BC2_TYPELESS | Four-component typeless block-compression format. For information about block-compression formats, see <a href="/windows/desktop/direct3d11/texture-block-compression-in-direct3d-11">Texture Block Compression in Direct3D 11</a>. |  
| DXGI_FORMAT_BC2_UNORM | Four-component block-compression format. For information about block-compression formats, see <a href="/windows/desktop/direct3d11/texture-block-compression-in-direct3d-11">Texture Block Compression in Direct3D 11</a>. |  
| DXGI_FORMAT_BC2_UNORM_SRGB | Four-component block-compression format for sRGB data. For information about block-compression formats, see <a href="/windows/desktop/direct3d11/texture-block-compression-in-direct3d-11">Texture Block Compression in Direct3D 11</a>. |  
| DXGI_FORMAT_BC3_TYPELESS | Four-component typeless block-compression format. For information about block-compression formats, see <a href="/windows/desktop/direct3d11/texture-block-compression-in-direct3d-11">Texture Block Compression in Direct3D 11</a>. |  
| DXGI_FORMAT_BC3_UNORM | Four-component block-compression format. For information about block-compression formats, see <a href="/windows/desktop/direct3d11/texture-block-compression-in-direct3d-11">Texture Block Compression in Direct3D 11</a>. |  
| DXGI_FORMAT_BC3_UNORM_SRGB | Four-component block-compression format for sRGB data. For information about block-compression formats, see <a href="/windows/desktop/direct3d11/texture-block-compression-in-direct3d-11">Texture Block Compression in Direct3D 11</a>. |  
| DXGI_FORMAT_BC4_TYPELESS | One-component typeless block-compression format. For information about block-compression formats, see <a href="/windows/desktop/direct3d11/texture-block-compression-in-direct3d-11">Texture Block Compression in Direct3D 11</a>. |  
| DXGI_FORMAT_BC4_UNORM | One-component block-compression format. For information about block-compression formats, see <a href="/windows/desktop/direct3d11/texture-block-compression-in-direct3d-11">Texture Block Compression in Direct3D 11</a>. |  
| DXGI_FORMAT_BC4_SNORM | One-component block-compression format. For information about block-compression formats, see <a href="/windows/desktop/direct3d11/texture-block-compression-in-direct3d-11">Texture Block Compression in Direct3D 11</a>. |  
| DXGI_FORMAT_BC5_TYPELESS | Two-component typeless block-compression format. For information about block-compression formats, see <a href="/windows/desktop/direct3d11/texture-block-compression-in-direct3d-11">Texture Block Compression in Direct3D 11</a>. |  
| DXGI_FORMAT_BC5_UNORM | Two-component block-compression format. For information about block-compression formats, see <a href="/windows/desktop/direct3d11/texture-block-compression-in-direct3d-11">Texture Block Compression in Direct3D 11</a>. |  
| DXGI_FORMAT_BC5_SNORM | Two-component block-compression format. For information about block-compression formats, see <a href="/windows/desktop/direct3d11/texture-block-compression-in-direct3d-11">Texture Block Compression in Direct3D 11</a>. |  
| DXGI_FORMAT_B5G6R5_UNORM | A three-component, 16-bit unsigned-normalized-integer format that supports 5 bits for blue, 6 bits for green, and 5 bits for red.<br/><br/><b>Direct3D 10 through Direct3D 11:  </b>This value is defined for DXGI. However, Direct3D 10, 10.1, or 11 devices do not support this format.<br/><br/><b>Direct3D 11.1:  </b>This value is not supported until Windows 8. |  
| DXGI_FORMAT_B5G5R5A1_UNORM | A four-component, 16-bit unsigned-normalized-integer format that supports 5 bits for each color channel and 1-bit alpha.<br/><br/><b>Direct3D 10 through Direct3D 11:  </b>This value is defined for DXGI. However, Direct3D 10, 10.1, or 11 devices do not support this format.<br/><br/><b>Direct3D 11.1:  </b>This value is not supported until Windows 8. |  
| DXGI_FORMAT_B8G8R8A8_UNORM | A four-component, 32-bit unsigned-normalized-integer format that supports 8 bits for each color channel and 8-bit alpha. |  
| DXGI_FORMAT_B8G8R8X8_UNORM | A four-component, 32-bit unsigned-normalized-integer format that supports 8 bits for each color channel and 8 bits unused. |  
| DXGI_FORMAT_R10G10B10_XR_BIAS_A2_UNORM | A four-component, 32-bit 2.8-biased fixed-point format that supports 10 bits for each color channel and 2-bit alpha. |  
| DXGI_FORMAT_B8G8R8A8_TYPELESS | A four-component, 32-bit typeless format that supports 8 bits for each channel including alpha. <sup>4</sup> |  
| DXGI_FORMAT_B8G8R8A8_UNORM_SRGB | A four-component, 32-bit unsigned-normalized standard RGB format that supports 8 bits for each channel including alpha. <sup>4</sup> |  
| DXGI_FORMAT_B8G8R8X8_TYPELESS | A four-component, 32-bit typeless format that supports 8 bits for each color channel, and 8 bits are unused. <sup>4</sup> |  
| DXGI_FORMAT_B8G8R8X8_UNORM_SRGB | A four-component, 32-bit unsigned-normalized standard RGB format that supports 8 bits for each color channel, and 8 bits are unused. <sup>4</sup> |  
| DXGI_FORMAT_BC6H_TYPELESS | A typeless block-compression format. <sup>4</sup> For information about block-compression formats, see <a href="/windows/desktop/direct3d11/texture-block-compression-in-direct3d-11">Texture Block Compression in Direct3D 11</a>. |  
| DXGI_FORMAT_BC6H_UF16 | A block-compression format. <sup>4</sup> For information about block-compression formats, see <a href="/windows/desktop/direct3d11/texture-block-compression-in-direct3d-11">Texture Block Compression in Direct3D 11</a>.<sup>5</sup> |  
| DXGI_FORMAT_BC6H_SF16 | A block-compression format. <sup>4</sup> For information about block-compression formats, see <a href="/windows/desktop/direct3d11/texture-block-compression-in-direct3d-11">Texture Block Compression in Direct3D 11</a>.<sup>5</sup> |  
| DXGI_FORMAT_BC7_TYPELESS | A typeless block-compression format. <sup>4</sup> For information about block-compression formats, see <a href="/windows/desktop/direct3d11/texture-block-compression-in-direct3d-11">Texture Block Compression in Direct3D 11</a>. |  
| DXGI_FORMAT_BC7_UNORM | A block-compression format. <sup>4</sup> For information about block-compression formats, see <a href="/windows/desktop/direct3d11/texture-block-compression-in-direct3d-11">Texture Block Compression in Direct3D 11</a>. |  
| DXGI_FORMAT_BC7_UNORM_SRGB | A block-compression format. <sup>4</sup> For information about block-compression formats, see <a href="/windows/desktop/direct3d11/texture-block-compression-in-direct3d-11">Texture Block Compression in Direct3D 11</a>. |  
| DXGI_FORMAT_AYUV | Most common YUV 4:4:4 video resource format. Valid view formats for this video resource format are DXGI_FORMAT_R8G8B8A8_UNORM and DXGI_FORMAT_R8G8B8A8_UINT. For UAVs, an additional valid view format is DXGI_FORMAT_R32_UINT. By using DXGI_FORMAT_R32_UINT for UAVs, you can both read and write as opposed to just write for DXGI_FORMAT_R8G8B8A8_UNORM and DXGI_FORMAT_R8G8B8A8_UINT. Supported view types are SRV, RTV, and UAV. One view provides a straightforward mapping of the entire surface. The mapping to the view channel is V-&gt;R8, U-&gt;G8, Y-&gt;B8, and A-&gt;A8.<br/><br/>For more info about YUV formats for video rendering, see <a href="/windows/desktop/medfound/recommended-8-bit-yuv-formats-for-video-rendering">Recommended 8-Bit YUV Formats for Video Rendering</a>. <br/><br/><b>Direct3D 11.1:  </b>This value is not supported until Windows 8. |  
| DXGI_FORMAT_Y410 | 10-bit per channel packed YUV 4:4:4 video resource format. Valid view formats for this video resource format are DXGI_FORMAT_R10G10B10A2_UNORM and DXGI_FORMAT_R10G10B10A2_UINT. For UAVs, an additional valid view format is DXGI_FORMAT_R32_UINT. By using DXGI_FORMAT_R32_UINT for UAVs, you can both read and write as opposed to just write for DXGI_FORMAT_R10G10B10A2_UNORM and DXGI_FORMAT_R10G10B10A2_UINT. Supported view types are SRV and UAV. One view provides a straightforward mapping of the entire surface. The mapping to the view channel is U-&gt;R10,Y-&gt;G10,V-&gt;B10,and A-&gt;A2.<br/><br/>For more info about YUV formats for video rendering, see <a href="/windows/desktop/medfound/recommended-8-bit-yuv-formats-for-video-rendering">Recommended 8-Bit YUV Formats for Video Rendering</a>. <br/><br/><b>Direct3D 11.1:  </b>This value is not supported until Windows 8. |  
| DXGI_FORMAT_Y416 | 16-bit per channel packed YUV 4:4:4 video resource format. Valid view formats for this video resource format are DXGI_FORMAT_R16G16B16A16_UNORM and DXGI_FORMAT_R16G16B16A16_UINT. Supported view types are SRV and UAV. One view provides a straightforward mapping of the entire surface. The mapping to the view channel is U-&gt;R16,Y-&gt;G16,V-&gt;B16,and A-&gt;A16.<br/><br/>For more info about YUV formats for video rendering, see <a href="/windows/desktop/medfound/recommended-8-bit-yuv-formats-for-video-rendering">Recommended 8-Bit YUV Formats for Video Rendering</a>. <br/><br/><b>Direct3D 11.1:  </b>This value is not supported until Windows 8. |  
| DXGI_FORMAT_NV12 | Most common YUV 4:2:0 video resource format. Valid luminance data view formats for this video resource format are DXGI_FORMAT_R8_UNORM and DXGI_FORMAT_R8_UINT. Valid chrominance data view formats (width and height are each 1/2 of luminance view) for this video resource format are DXGI_FORMAT_R8G8_UNORM and DXGI_FORMAT_R8G8_UINT. Supported view types are SRV, RTV, and UAV. For luminance data view, the mapping to the view channel is Y-&gt;R8. For chrominance data view, the mapping to the view channel is U-&gt;R8 andV-&gt;G8.<br/><br/>For more info about YUV formats for video rendering, see <a href="/windows/desktop/medfound/recommended-8-bit-yuv-formats-for-video-rendering">Recommended 8-Bit YUV Formats for Video Rendering</a>. <br/><br/>Width and height must be even. Direct3D 11 staging resources and initData parameters for this format use (rowPitch * (height + (height / 2))) bytes. The first (SysMemPitch * height) bytes are the Y plane, the remaining (SysMemPitch * (height / 2)) bytes are the UV plane.<br/><br/>An app using the YUY 4:2:0 formats  must map the luma (Y) plane separately from the chroma (UV) planes. Developers do this by calling <a href="/windows/desktop/api/d3d12/nf-d3d12-id3d12device-createshaderresourceview">ID3D12Device::CreateShaderResourceView</a> twice for the same texture and passing in 1-channel and 2-channel formats. Passing in a 1-channel format compatible with the Y plane maps only the Y plane. Passing in a 2-channel format compatible with the UV planes (together) maps only the U and V planes as a single resource view.<br/><br/><b>Direct3D 11.1:  </b>This value is not supported until Windows 8. |  
| DXGI_FORMAT_P010 | 10-bit per channel planar YUV 4:2:0 video resource format. Valid luminance data view formats for this video resource format are DXGI_FORMAT_R16_UNORM and DXGI_FORMAT_R16_UINT. The runtime does not enforce whether the lowest 6 bits are 0 (given that this video resource format is a 10-bit format that uses 16 bits). If required, application shader code would have to enforce this manually.  From the runtime's point of view, DXGI_FORMAT_P010 is no different than DXGI_FORMAT_P016. Valid chrominance data view formats (width and height are each 1/2 of luminance view) for this video resource format are DXGI_FORMAT_R16G16_UNORM and DXGI_FORMAT_R16G16_UINT. For UAVs, an additional valid chrominance data view format is DXGI_FORMAT_R32_UINT. By using DXGI_FORMAT_R32_UINT for UAVs, you can both read and write as opposed to just write for DXGI_FORMAT_R16G16_UNORM and DXGI_FORMAT_R16G16_UINT. Supported view types are SRV, RTV, and UAV. For luminance data view, the mapping to the view channel is Y-&gt;R16. For chrominance data view, the mapping to the view channel is U-&gt;R16 and V-&gt;G16.<br/><br/>For more info about YUV formats for video rendering, see <a href="/windows/desktop/medfound/recommended-8-bit-yuv-formats-for-video-rendering">Recommended 8-Bit YUV Formats for Video Rendering</a>. <br/><br/>Width and height must be even. Direct3D 11 staging resources and initData parameters for this format use (rowPitch * (height + (height / 2))) bytes. The first (SysMemPitch * height) bytes are the Y plane, the remaining (SysMemPitch * (height / 2)) bytes are the UV plane.<br/><br/>An app using the YUY 4:2:0 formats  must map the luma (Y) plane separately from the chroma (UV) planes. Developers do this by calling <a href="/windows/desktop/api/d3d12/nf-d3d12-id3d12device-createshaderresourceview">ID3D12Device::CreateShaderResourceView</a> twice for the same texture and passing in 1-channel and 2-channel formats. Passing in a 1-channel format compatible with the Y plane maps only the Y plane. Passing in a 2-channel format compatible with the UV planes (together) maps only the U and V planes as a single resource view.<br/><br/><b>Direct3D 11.1:  </b>This value is not supported until Windows 8. |  
| DXGI_FORMAT_P016 | 16-bit per channel planar YUV 4:2:0 video resource format. Valid luminance data view formats for this video resource format are DXGI_FORMAT_R16_UNORM and DXGI_FORMAT_R16_UINT. Valid chrominance data view formats (width and height are each 1/2 of luminance view) for this video resource format are DXGI_FORMAT_R16G16_UNORM and DXGI_FORMAT_R16G16_UINT. For UAVs, an additional valid chrominance data view format is DXGI_FORMAT_R32_UINT. By using DXGI_FORMAT_R32_UINT for UAVs, you can both read and write as opposed to just write for DXGI_FORMAT_R16G16_UNORM and DXGI_FORMAT_R16G16_UINT. Supported view types are SRV, RTV, and UAV. For luminance data view, the mapping to the view channel is Y-&gt;R16. For chrominance data view, the mapping to the view channel is U-&gt;R16 and V-&gt;G16. <br/><br/>For more info about YUV formats for video rendering, see <a href="/windows/desktop/medfound/recommended-8-bit-yuv-formats-for-video-rendering">Recommended 8-Bit YUV Formats for Video Rendering</a>. <br/><br/>Width and height must be even. Direct3D 11 staging resources and initData parameters for this format use (rowPitch * (height + (height / 2))) bytes. The first (SysMemPitch * height) bytes are the Y plane, the remaining (SysMemPitch * (height / 2)) bytes are the UV plane.<br/><br/>An app using the YUY 4:2:0 formats  must map the luma (Y) plane separately from the chroma (UV) planes. Developers do this by calling <a href="/windows/desktop/api/d3d12/nf-d3d12-id3d12device-createshaderresourceview">ID3D12Device::CreateShaderResourceView</a> twice for the same texture and passing in 1-channel and 2-channel formats. Passing in a 1-channel format compatible with the Y plane maps only the Y plane. Passing in a 2-channel format compatible with the UV planes (together) maps only the U and V planes as a single resource view.<br/><br/><b>Direct3D 11.1:  </b>This value is not supported until Windows 8. |  
| DXGI_FORMAT_420_OPAQUE | 8-bit per channel planar YUV 4:2:0 video resource format. This format is subsampled where each pixel has its own Y value, but each 2x2 pixel block shares a single U and V value. The runtime requires that the width and height of all resources that are created with this format are multiples of 2. The runtime also requires that the left, right, top, and bottom members of any RECT that are used for this format are multiples of 2. This format differs from DXGI_FORMAT_NV12 in that the layout of the data within the resource is completely opaque to applications. Applications cannot use the CPU to map the resource and then access the data within the resource. You cannot use shaders with this format. Because of this behavior, legacy hardware that supports a non-NV12 4:2:0 layout (for example, YV12, and so on) can be used. Also, new hardware that has a 4:2:0 implementation better than NV12 can be used when the application does not need the data to be in a standard layout. <br/><br/>For more info about YUV formats for video rendering, see <a href="/windows/desktop/medfound/recommended-8-bit-yuv-formats-for-video-rendering">Recommended 8-Bit YUV Formats for Video Rendering</a>. <br/><br/>Width and height must be even. Direct3D 11 staging resources and initData parameters for this format use (rowPitch * (height + (height / 2))) bytes. <br/><br/>An app using the YUY 4:2:0 formats  must map the luma (Y) plane separately from the chroma (UV) planes. Developers do this by calling <a href="/windows/desktop/api/d3d12/nf-d3d12-id3d12device-createshaderresourceview">ID3D12Device::CreateShaderResourceView</a> twice for the same texture and passing in 1-channel and 2-channel formats. Passing in a 1-channel format compatible with the Y plane maps only the Y plane. Passing in a 2-channel format compatible with the UV planes (together) maps only the U and V planes as a single resource view.<br/><br/><b>Direct3D 11.1:  </b>This value is not supported until Windows 8. |  
| DXGI_FORMAT_YUY2 | Most common YUV 4:2:2 video resource format. Valid view formats for this video resource format are DXGI_FORMAT_R8G8B8A8_UNORM and DXGI_FORMAT_R8G8B8A8_UINT. For UAVs, an additional valid view format is DXGI_FORMAT_R32_UINT. By using DXGI_FORMAT_R32_UINT for UAVs, you can both read and write as opposed to just write for DXGI_FORMAT_R8G8B8A8_UNORM and DXGI_FORMAT_R8G8B8A8_UINT. Supported view types are SRV and UAV. One view provides a straightforward mapping of the entire surface. The mapping to the view channel is Y0-&gt;R8, U0-&gt;G8, Y1-&gt;B8, and V0-&gt;A8.<br/><br/>A unique valid view format for this video resource format is DXGI_FORMAT_R8G8_B8G8_UNORM. With this view format, the width of the view appears to be twice what the DXGI_FORMAT_R8G8B8A8_UNORM or DXGI_FORMAT_R8G8B8A8_UINT view would be when hardware reconstructs RGBA automatically on read and before filtering.  This Direct3D hardware behavior is legacy and is likely not useful any more. With this view format, the mapping to the view channel is Y0-&gt;R8, U0-&gt; G8[0], Y1-&gt;B8, and V0-&gt; G8[1]. <br/><br/>For more info about YUV formats for video rendering, see <a href="/windows/desktop/medfound/recommended-8-bit-yuv-formats-for-video-rendering">Recommended 8-Bit YUV Formats for Video Rendering</a>. <br/><br/>Width must be even.<br/><br/><b>Direct3D 11.1:  </b>This value is not supported until Windows 8. |  
| DXGI_FORMAT_Y210 | 10-bit per channel packed YUV 4:2:2 video resource format. Valid view formats for this video resource format are DXGI_FORMAT_R16G16B16A16_UNORM and DXGI_FORMAT_R16G16B16A16_UINT. The runtime does not enforce whether the lowest 6 bits are 0 (given that this video resource format is a 10-bit format that uses 16 bits). If required, application shader code would have to enforce this manually.  From the runtime's point of view, DXGI_FORMAT_Y210 is no different than DXGI_FORMAT_Y216. Supported view types are SRV and UAV. One view provides a straightforward mapping of the entire surface. The mapping to the view channel is Y0-&gt;R16, U-&gt;G16, Y1-&gt;B16, and V-&gt;A16. <br/><br/>For more info about YUV formats for video rendering, see <a href="/windows/desktop/medfound/recommended-8-bit-yuv-formats-for-video-rendering">Recommended 8-Bit YUV Formats for Video Rendering</a>. <br/><br/>Width must be even.<br/><br/><b>Direct3D 11.1:  </b>This value is not supported until Windows 8. |  
| DXGI_FORMAT_Y216 | 16-bit per channel packed YUV 4:2:2 video resource format. Valid view formats for this video resource format are DXGI_FORMAT_R16G16B16A16_UNORM and DXGI_FORMAT_R16G16B16A16_UINT. Supported view types are SRV and UAV. One view provides a straightforward mapping of the entire surface. The mapping to the view channel is Y0-&gt;R16, U-&gt;G16, Y1-&gt;B16, and V-&gt;A16. <br/><br/>For more info about YUV formats for video rendering, see <a href="/windows/desktop/medfound/recommended-8-bit-yuv-formats-for-video-rendering">Recommended 8-Bit YUV Formats for Video Rendering</a>. <br/><br/>Width must be even.<br/><br/><b>Direct3D 11.1:  </b>This value is not supported until Windows 8. |  
| DXGI_FORMAT_NV11 | Most common planar YUV 4:1:1 video resource format. Valid luminance data view formats for this video resource format are DXGI_FORMAT_R8_UNORM and DXGI_FORMAT_R8_UINT. Valid chrominance data view formats (width and height are each 1/4 of luminance view) for this video resource format are DXGI_FORMAT_R8G8_UNORM and DXGI_FORMAT_R8G8_UINT. Supported view types are SRV, RTV, and UAV. For luminance data view, the mapping to the view channel is Y-&gt;R8. For chrominance data view, the mapping to the view channel is U-&gt;R8 and V-&gt;G8.<br/><br/>For more info about YUV formats for video rendering, see <a href="/windows/desktop/medfound/recommended-8-bit-yuv-formats-for-video-rendering">Recommended 8-Bit YUV Formats for Video Rendering</a>. <br/><br/>Width must be a multiple of 4. Direct3D11 staging resources and initData parameters for this format use (rowPitch * height * 2) bytes. The first (SysMemPitch * height) bytes are the Y plane, the next ((SysMemPitch / 2) * height) bytes are the UV plane, and the remainder is padding. <br/><br/><b>Direct3D 11.1:  </b>This value is not supported until Windows 8. |  
| DXGI_FORMAT_AI44 | 4-bit palletized YUV format that is commonly used for DVD subpicture.<br/><br/>For more info about YUV formats for video rendering, see <a href="/windows/desktop/medfound/recommended-8-bit-yuv-formats-for-video-rendering">Recommended 8-Bit YUV Formats for Video Rendering</a>. <br/><br/><b>Direct3D 11.1:  </b>This value is not supported until Windows 8. |  
| DXGI_FORMAT_IA44 | 4-bit palletized YUV format that is commonly used for DVD subpicture.<br/><br/>For more info about YUV formats for video rendering, see <a href="/windows/desktop/medfound/recommended-8-bit-yuv-formats-for-video-rendering">Recommended 8-Bit YUV Formats for Video Rendering</a>. <br/><br/><b>Direct3D 11.1:  </b>This value is not supported until Windows 8. |  
| DXGI_FORMAT_P8 | 8-bit palletized format that is used for palletized RGB data when the processor processes ISDB-T data and for palletized YUV data when the processor processes BluRay data.<br/><br/>For more info about YUV formats for video rendering, see <a href="/windows/desktop/medfound/recommended-8-bit-yuv-formats-for-video-rendering">Recommended 8-Bit YUV Formats for Video Rendering</a>. <br/><br/><b>Direct3D 11.1:  </b>This value is not supported until Windows 8. |  
| DXGI_FORMAT_A8P8 | 8-bit palletized format with 8 bits of alpha that is used for palletized YUV data when the processor processes BluRay data.<br/><br/>For more info about YUV formats for video rendering, see <a href="/windows/desktop/medfound/recommended-8-bit-yuv-formats-for-video-rendering">Recommended 8-Bit YUV Formats for Video Rendering</a>. <br/><br/><b>Direct3D 11.1:  </b>This value is not supported until Windows 8. |  
| DXGI_FORMAT_B4G4R4A4_UNORM | A four-component, 16-bit unsigned-normalized integer format that supports 4 bits for each channel including alpha.<br/><br/><b>Direct3D 11.1:  </b>This value is not supported until Windows 8. |  
| DXGI_FORMAT_R10G10B10_7E3_A2_FLOAT | 10-bit float for R,G,B with 7-bits of mantissa and 3-bits for exponent. Additional 2-bits of float data for the alpha channel.    |  
| DXGI_FORMAT_R10G10B10_6E4_A2_FLOAT | 10-bit float for R,G,B with 6-bits of mantissa and 4-bits for exponent. Additional 2-bits of float data for the alpha channel.    |  
| DXGI_FORMAT_D16_UNORM_S8_UINT | 16-bits of unsigned normalized depth with 8 bits of unsigned integer stencil.   |  
| DXGI_FORMAT_R16_UNORM_X8_TYPELESS | 16-bits of unsigned normalized data in the red channel with an additional 8 bits of typeless data.   |  
| DXGI_FORMAT_X16_TYPELESS_G8_UINT | 16-bits of typeless data combined with 8-bits of unsigned integer data in the Green channel.    |  
| DXGI_FORMAT_P208 | A video format; an 8-bit version of a hybrid planar 4:2:2 format. |  
| DXGI_FORMAT_V208 | An 8 bit YCbCrA 4:4 rendering format.  |  
| DXGI_FORMAT_V408 | An 8 bit YCbCrA 4:4:4:4 rendering format.  |  
| DXGI_FORMAT_SAMPLER_FEEDBACK_MIN_MIP_OPAQUE | Opaque (device dependent) format used for Sampler Feedback Streaming (SFS). Stores the minimum Mip accessed. |  
| DXGI_FORMAT_SAMPLER_FEEDBACK_MIP_REGION_USED_OPAQUE | Opaque (device dependent) format used for Sampler Feedback Streaming (SFS). Stores the regions of the texture accessed.  |  
| DXGI_FORMAT_R10G10B10_SNORM_A2_UNORM | a four-component format which provides 10-bits of precision for R,G,B in signed normalized format with an addition 2-bits in the alpha channel which is unsigned and normalized.   |  
| DXGI_FORMAT_R4G4_UNORM |  A two-component format that provides 4-bits in the red channel and 4 for the green channel. Unsigned and normalized for both.   |  
| DXGI_FORMAT_R24G8_UNORM | A two-component format that provides 24-bits in the red channel and 8 for the green channel. Unsigned and normalized for both.   |  
| DXGI_FORMAT_FORCE_UINT | Forces this enumeration to compile to 32 bits in size. Without this value, some compilers would allow this enumeration to compile to a size other than 32 bits. This value is not used. |  
  
## Remarks  
  
<h3><a id="Byte_Order__LSB_MSB_"></a><a id="byte_order__lsb_msb_"></a><a id="BYTE_ORDER__LSB_MSB_"></a>Byte Order (LSB/MSB)</h3>
Most formats have byte-aligned components, and the components are in C-array order (the least address comes first).
            For those formats that don't have power-of-2-aligned components, the first named component is in the least-significant bits.
          

<h3><a id="Portable_Coding_for_Endian-Independence"></a><a id="portable_coding_for_endian-independence"></a><a id="PORTABLE_CODING_FOR_ENDIAN-INDEPENDENCE"></a>Portable Coding for Endian-Independence</h3>
Rather than adjusting for whether a system uses big-endian or little-endian byte ordering, you should write portable code, as follows.
          


```

// DXGI_FORMAT_R32G32B32A32_FLOAT
FLOAT* pR32G32B32A32 = ...;
pR32G32B32A32[0] = 1.f;  // R
pR32G32B32A32[1] = 0.f;  // G
pR32G32B32A32[2] = 0.f;  // B
pR32G32B32A32[3] = 0.5f; // A

// DXGI_FORMAT_R10G10B10A2_UNORM
UINT32* pR10G10B10A2 = ...;
pR10G10B10A2 = (0x3ff) | (0x1 << 30);  // R=0x3ff, and A=0x1

```


<h3><a id="Restrictions_and_notes_on_formats"></a><a id="restrictions_and_notes_on_formats"></a><a id="RESTRICTIONS_AND_NOTES_ON_FORMATS"></a>Restrictions and notes on formats</h3>
A few formats have additional restrictions and implied behavior:

<ol>
<li>A resource declared with the DXGI_FORMAT_R32G32B32 family of formats cannot be used simultaneously for vertex and texture data.
              That is, you may not create a buffer resource with the DXGI_FORMAT_R32G32B32 family of formats that uses any of the following bind flags:
              D3D10_BIND_VERTEX_BUFFER, D3D10_BIND_INDEX_BUFFER, D3D10_BIND_CONSTANT_BUFFER, or D3D10_BIND_STREAM_OUTPUT
              (see <a href="/windows/desktop/api/d3d10/ne-d3d10-d3d10_bind_flag">D3D10_BIND_FLAG</a>).
            </li>
<li>DXGI_FORMAT_R1_UNORM is designed specifically for text filtering, and must be used with a format-specific, configurable 8x8 filter mode.
              When calling an HLSL sampling function using this format, the address offset parameter must be set to (0,0).
            </li>
<li>A resource using a sub-sampled format (such as DXGI_FORMAT_R8G8_B8G8) must have a size that is a multiple of 2 in the x dimension.
            </li>
<li>Format is not available in Direct3D 10 and Direct3D 10.1
            </li>
<li>These float formats have an implied 1 added to their mantissa. If the exponent is not 0, 1.0 is added to the mantissa before applying the exponent. </li>
<li>These float formats do not have an implied 1 added to their mantissa. </li>
<li>Denorm support: the 9, 10, 11 and 16 bit float formats support denorms.</li>
<li>No denorm support: the 32 and 64 bit float formats flush denorms to zero. </li>
</ol>
The following topics provide lists of the formats that particular hardware <a href="/windows/desktop/direct3d11/overviews-direct3d-11-devices-downlevel-intro">feature levels</a> support:
            

<ul>
<li>
<a href="/windows/desktop/direct3ddxgi/hardware-support-for-direct3d-12-1-formats">DXGI Format  Support for Direct3D Feature Level 12.1 Hardware</a>
</li>
<li>
<a href="/windows/desktop/direct3ddxgi/hardware-support-for-direct3d-12-0-formats">DXGI Format  Support for Direct3D Feature Level 12.0 Hardware</a>
</li>
<li>
<a href="/windows/desktop/direct3ddxgi/format-support-for-direct3d-11-1-feature-level-hardware">DXGI Format  Support for Direct3D Feature Level 11.1 Hardware</a>
</li>
<li>
<a href="/windows/desktop/direct3ddxgi/format-support-for-direct3d-11-0-feature-level-hardware">DXGI Format  Support for Direct3D Feature Level 11.0 Hardware</a>
</li>
<li>
<a href="/previous-versions/ff471324(v=vs.85)">Hardware Support for Direct3D 10Level9 Formats</a>
</li>
<li>
<a href="/windows/desktop/direct3ddxgi/format-support-for-direct3d-feature-level-10-1-hardware">Hardware Support for Direct3D 10.1 Formats</a>
</li>
<li>
<a href="/windows/desktop/direct3ddxgi/format-support-for-direct3d-feature-level-10-0-hardware">Hardware Support for Direct3D 10 Formats</a>
</li>
</ul>
For a list of the <b>DirectXMath</b> types that map to <b>DXGI_FORMAT</b> values, see <a href="/windows/desktop/dxmath/pg-xnamath-internals">DirectXMath Library Internals</a>.
          

<h3><a id="Format_Modifiers"></a><a id="format_modifiers"></a><a id="FORMAT_MODIFIERS"></a>Format Modifiers</h3>
Each enumeration value contains a format modifier which describes the data type.

<table>
<tr>
<th>Format Modifiers</th>
<th>Description</th>
</tr>
<tr>
<td>_FLOAT</td>
<td>A floating-point value; 32-bit floating-point formats use IEEE 754 single-precision (s23e8 format): sign bit, 8-bit biased (127) exponent,
                and 23-bit mantissa. 16-bit floating-point formats use half-precision (s10e5 format): sign bit, 5-bit biased (15) exponent, and 10-bit mantissa.
              </td>
</tr>
<tr>
<td>_SINT</td>
<td>Two's complement signed integer. For example, a 3-bit SINT represents the values -4, -3, -2, -1, 0, 1, 2, 3.</td>
</tr>
<tr>
<td>_SNORM</td>
<td>Signed normalized integer; which is interpreted in a resource as a signed integer, and is interpreted in a shader as a signed normalized floating-point value in the range [-1, 1]. For an 2's complement number, the maximum value is 1.0f (a 5-bit value 01111 maps to 1.0f), and the minimum value is -1.0f (a 5-bit value 10000 maps to -1.0f). In addition, the second-minimum number maps to -1.0f (a 5-bit value 10001 maps to -1.0f). The resulting integer representations are evenly spaced floating-point values in the range (-1.0f...0.0f), and also a complementary set of representations for numbers in the range (0.0f...1.0f).</td>
</tr>
<tr>
<td>_SRGB</td>
<td>
Standard RGB data, which roughly displays colors in a linear ramp of luminosity levels such that an average observer, under average viewing conditions, can view them on an average display.

All 0's maps to 0.0f, and all 1's maps to 1.0f. The sequence of unsigned integer encodings between all 0's and all 1's represent a nonlinear progression in the floating-point interpretation of the numbers between 0.0f to 1.0f. For more detail, see the SRGB color standard, IEC 61996-2-1, at IEC (International Electrotechnical Commission).</p>Conversion to or from sRGB space is automatically done by D3DX10 or D3DX9 texture-load functions. If a format with _SRGB has an A channel, the A channel is stored in Gamma 1.0f data; the R, G, and B channels in the format are stored in Gamma 2.2f data.</td>
</tr>
<tr>
<td>_TYPELESS</td>
<td>Typeless data, with a defined number of bits. Typeless formats are designed for creating typeless resources; that is, a resource whose size is known, but whose data type is not yet fully defined. When a typeless resource is bound to a shader, the application or shader must resolve the format type (which must match the number of bits per component in the typeless format).

A typeless format contains one or more subformats; each subformat resolves the data type. 
  For example, in the R32G32B32 group, which defines types for three-component 96-bit data, there is one typeless format and three fully typed subformats.



```

DXGI_FORMAT_R32G32B32_TYPELESS,
DXGI_FORMAT_R32G32B32_FLOAT,
DXGI_FORMAT_R32G32B32_UINT,
DXGI_FORMAT_R32G32B32_SINT,

```


</td>
</tr>
<tr>
<td>_UINT</td>
<td>Unsigned integer. For instance, a 3-bit UINT represents the values 0, 1, 2, 3, 4, 5, 6, 7.</td>
</tr>
<tr>
<td>_UNORM</td>
<td>Unsigned normalized integer; which is interpreted in a resource as an unsigned integer, and is interpreted in a shader as an unsigned normalized floating-point value in the range [0, 1]. All 0's maps to 0.0f, and all 1's maps to 1.0f. A sequence of evenly spaced floating-point values from 0.0f to 1.0f are represented. For instance, a 2-bit UNORM represents 0.0f, 1/3, 2/3, and 1.0f.</td>
</tr>
<tr>
<td>_SHAREDEXP</td>
<td>A shared exponent. All the floating point representations in the format share the one exponent.</td>
</tr>
</table>
 

<h3><a id="New_Resource_Formats"></a><a id="new_resource_formats"></a><a id="NEW_RESOURCE_FORMATS"></a>New Resource Formats</h3>
Direct3D 10 offers new data compression formats for compressing high-dynamic range (HDR) lighting data, normal maps and heightfields to a fraction of their original size. These compression types include:
          

<ul>
<li>Shared-Exponent high-dynamic range (HDR) format (RGBE)</li>
<li>New Block-Compressed 1-2 channel UNORM/SNORM formats</li>
</ul>
The block compression formats can be used for any of the 2D or 3D texture types ( Texture2D, Texture2DArray, Texture3D, or TextureCube) including mipmap surfaces. The block compression techniques require texture dimensions to be a multiple of 4 (since the implementation compresses on blocks of 4x4 texels). In the texture sampler, compressed formats are always decompressed before texture filtering.

  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

