---
author: sdgmiller
title: "XG_FORMAT (Xbox One family)"
description: "Resource data formats which includes fully-typed and typeless formats."
ms.assetid: T:Windows.Xbox.NativeReference.XG_FORMAT
kindex: XG_FORMAT
ms.author: mattlee
ms.topic: reference
edited: 07/02/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_FORMAT (Xbox One family)  
  
Resource data formats that include fully typed and typeless formats. For a more detailed description of each format type, see the list of format modifiers at the bottom of the page.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
enum XG_FORMAT
{
    XG_FORMAT_UNKNOWN = 0,
    XG_FORMAT_R32G32B32A32_TYPELESS = 1,
    XG_FORMAT_R32G32B32A32_FLOAT = 2,
    XG_FORMAT_R32G32B32A32_UINT = 3,
    XG_FORMAT_R32G32B32A32_SINT = 4,
    XG_FORMAT_R32G32B32_TYPELESS = 5,
    XG_FORMAT_R32G32B32_FLOAT = 6,
    XG_FORMAT_R32G32B32_UINT = 7,
    XG_FORMAT_R32G32B32_SINT = 8,
    XG_FORMAT_R16G16B16A16_TYPELESS = 9,
    XG_FORMAT_R16G16B16A16_FLOAT = 10,
    XG_FORMAT_R16G16B16A16_UNORM = 11,
    XG_FORMAT_R16G16B16A16_UINT = 12,
    XG_FORMAT_R16G16B16A16_SNORM = 13,
    XG_FORMAT_R16G16B16A16_SINT = 14,
    XG_FORMAT_R32G32_TYPELESS = 15,
    XG_FORMAT_R32G32_FLOAT = 16,
    XG_FORMAT_R32G32_UINT = 17,
    XG_FORMAT_R32G32_SINT = 18,
    XG_FORMAT_R32G8X24_TYPELESS = 19,
    XG_FORMAT_D32_FLOAT_S8X24_UINT = 20,
    XG_FORMAT_R32_FLOAT_X8X24_TYPELESS = 21,
    XG_FORMAT_X32_TYPELESS_G8X24_UINT = 22,
    XG_FORMAT_R10G10B10A2_TYPELESS = 23,
    XG_FORMAT_R10G10B10A2_UNORM = 24,
    XG_FORMAT_R10G10B10A2_UINT = 25,
    XG_FORMAT_R11G11B10_FLOAT = 26,
    XG_FORMAT_R8G8B8A8_TYPELESS = 27,
    XG_FORMAT_R8G8B8A8_UNORM = 28,
    XG_FORMAT_R8G8B8A8_UNORM_SRGB = 29,
    XG_FORMAT_R8G8B8A8_UINT = 30,
    XG_FORMAT_R8G8B8A8_SNORM = 31,
    XG_FORMAT_R8G8B8A8_SINT = 32,
    XG_FORMAT_R16G16_TYPELESS = 33,
    XG_FORMAT_R16G16_FLOAT = 34,
    XG_FORMAT_R16G16_UNORM = 35,
    XG_FORMAT_R16G16_UINT = 36,
    XG_FORMAT_R16G16_SNORM = 37,
    XG_FORMAT_R16G16_SINT = 38,
    XG_FORMAT_R32_TYPELESS = 39,
    XG_FORMAT_D32_FLOAT = 40,
    XG_FORMAT_R32_FLOAT = 41,
    XG_FORMAT_R32_UINT = 42,
    XG_FORMAT_R32_SINT = 43,
    XG_FORMAT_R24G8_TYPELESS = 44,
    XG_FORMAT_D24_UNORM_S8_UINT = 45,
    XG_FORMAT_R24_UNORM_X8_TYPELESS = 46,
    XG_FORMAT_X24_TYPELESS_G8_UINT = 47,
    XG_FORMAT_R8G8_TYPELESS = 48,
    XG_FORMAT_R8G8_UNORM = 49,
    XG_FORMAT_R8G8_UINT = 50,
    XG_FORMAT_R8G8_SNORM = 51,
    XG_FORMAT_R8G8_SINT = 52,
    XG_FORMAT_R16_TYPELESS = 53,
    XG_FORMAT_R16_FLOAT = 54,
    XG_FORMAT_D16_UNORM = 55,
    XG_FORMAT_R16_UNORM = 56,
    XG_FORMAT_R16_UINT = 57,
    XG_FORMAT_R16_SNORM = 58,
    XG_FORMAT_R16_SINT = 59,
    XG_FORMAT_R8_TYPELESS = 60,
    XG_FORMAT_R8_UNORM = 61,
    XG_FORMAT_R8_UINT = 62,
    XG_FORMAT_R8_SNORM = 63,
    XG_FORMAT_R8_SINT = 64,
    XG_FORMAT_A8_UNORM = 65,
    XG_FORMAT_R1_UNORM = 66,
    XG_FORMAT_R9G9B9E5_SHAREDEXP = 67,
    XG_FORMAT_R8G8_B8G8_UNORM = 68,
    XG_FORMAT_G8R8_G8B8_UNORM = 69,
    XG_FORMAT_BC1_TYPELESS = 70,
    XG_FORMAT_BC1_UNORM = 71,
    XG_FORMAT_BC1_UNORM_SRGB = 72,
    XG_FORMAT_BC2_TYPELESS = 73,
    XG_FORMAT_BC2_UNORM = 74,
    XG_FORMAT_BC2_UNORM_SRGB = 75,
    XG_FORMAT_BC3_TYPELESS = 76,
    XG_FORMAT_BC3_UNORM = 77,
    XG_FORMAT_BC3_UNORM_SRGB = 78,
    XG_FORMAT_BC4_TYPELESS = 79,
    XG_FORMAT_BC4_UNORM = 80,
    XG_FORMAT_BC4_SNORM = 81,
    XG_FORMAT_BC5_TYPELESS = 82,
    XG_FORMAT_BC5_UNORM = 83,
    XG_FORMAT_BC5_SNORM = 84,
    XG_FORMAT_B5G6R5_UNORM = 85,
    XG_FORMAT_B5G5R5A1_UNORM = 86,
    XG_FORMAT_B8G8R8A8_UNORM = 87,
    XG_FORMAT_B8G8R8X8_UNORM = 88,
    XG_FORMAT_R10G10B10_XR_BIAS_A2_UNORM = 89,
    XG_FORMAT_B8G8R8A8_TYPELESS = 90,
    XG_FORMAT_B8G8R8A8_UNORM_SRGB = 91,
    XG_FORMAT_B8G8R8X8_TYPELESS = 92,
    XG_FORMAT_B8G8R8X8_UNORM_SRGB = 93,
    XG_FORMAT_BC6H_TYPELESS = 94,
    XG_FORMAT_BC6H_UF16 = 95,
    XG_FORMAT_BC6H_SF16 = 96,
    XG_FORMAT_BC7_TYPELESS = 97,
    XG_FORMAT_BC7_UNORM = 98,
    XG_FORMAT_BC7_UNORM_SRGB = 99,
    XG_FORMAT_AYUV = 100,
    XG_FORMAT_Y410 = 101,
    XG_FORMAT_Y416 = 102,
    XG_FORMAT_NV12 = 103,
    XG_FORMAT_P010 = 104,
    XG_FORMAT_P016 = 105,
    XG_FORMAT_420_OPAQUE = 106,
    XG_FORMAT_YUY2 = 107,
    XG_FORMAT_Y210 = 108,
    XG_FORMAT_Y216 = 109,
    XG_FORMAT_NV11 = 110,
    XG_FORMAT_AI44 = 111,
    XG_FORMAT_IA44 = 112,
    XG_FORMAT_P8 = 113,
    XG_FORMAT_A8P8 = 114,
    XG_FORMAT_B4G4R4A4_UNORM = 115,
    XG_FORMAT_R10G10B10_7E3_A2_FLOAT = 116,
    XG_FORMAT_R10G10B10_6E4_A2_FLOAT = 117,
    XG_FORMAT_D16_UNORM_S8_UINT = 118,
    XG_FORMAT_R16_UNORM_X8_TYPELESS = 119,
    XG_FORMAT_X16_TYPELESS_G8_UINT = 120,
    XG_FORMAT_FORCE_UINT = 0xffffffff
}  
```
  
<a id="ID4EWCAE"></a>
  
## Constants  
  
| Constant | Description |
| -------- | ----------- |
| XG_FORMAT_UNKNOWN | The format is not known. |
| XG_FORMAT_R32G32B32A32_TYPELESS | A 4-component, 128-bit, typeless format that supports 32 bits per channel, including alpha. <sup>1</sup> |
| XG_FORMAT_R32G32B32A32_FLOAT | A 4-component, 128-bit, floating-point format that supports 32 bits per channel, including alpha. <sup>1</sup> |
| XG_FORMAT_R32G32B32A32_UINT | A 4-component, 128-bit, unsigned-integer format that supports 32 bits per channel, including alpha. <sup>1</sup> |
| XG_FORMAT_R32G32B32A32_SINT | A 4-component, 128-bit, signed-integer format that supports 32 bits per channel, including alpha. <sup>1</sup> |
| XG_FORMAT_R32G32B32_TYPELESS | A 3-component, 96-bit, typeless format that supports 32 bits per color channel. |
| XG_FORMAT_R32G32B32_FLOAT | A 3-component, 96-bit, floating-point format that supports 32 bits per color channel. |
| XG_FORMAT_R32G32B32_UINT | A 3-component, 96-bit, unsigned-integer format that supports 32 bits per color channel. |
| XG_FORMAT_R32G32B32_SINT | A 3-component, 96-bit, signed-integer format that supports 32 bits per color channel. |
| XG_FORMAT_R16G16B16A16_TYPELESS | A 4-component, 64-bit, typeless format that supports 16 bits per channel, including alpha. |
| XG_FORMAT_R16G16B16A16_FLOAT | A 4-component, 64-bit, floating-point format that supports 16 bits per channel, including alpha. |
| XG_FORMAT_R16G16B16A16_UNORM | A 4-component, 64-bit, unsigned-normalized-integer format that supports 16 bits per channel, including alpha. |
| XG_FORMAT_R16G16B16A16_UINT | A 4-component, 64-bit, unsigned-integer format that supports 16 bits per channel, including alpha. |
| XG_FORMAT_R16G16B16A16_SNORM | A 4-component, 64-bit, signed-normalized-integer format that supports 16 bits per channel, including alpha. |
| XG_FORMAT_R16G16B16A16_SINT | A 4-component, 64-bit, signed-integer format that supports 16 bits per channel, including alpha. |
| XG_FORMAT_R32G32_TYPELESS | A 2-component, 64-bit, typeless format that supports 32 bits for the red channel and 32 bits for the green channel. |
| XG_FORMAT_R32G32_FLOAT | A 2-component, 64-bit, floating-point format that supports 32 bits for the red channel and 32 bits for the green channel. |
| XG_FORMAT_R32G32_UINT | A 2-component, 64-bit, unsigned-integer format that supports 32 bits for the red channel and 32 bits for the green channel. |
| XG_FORMAT_R32G32_SINT | A 2-component, 64-bit, signed-integer format that supports 32 bits for the red channel and 32 bits for the green channel. |
| XG_FORMAT_R32G8X24_TYPELESS | A 2-component, 64-bit, typeless format that supports 32 bits for the red channel and 8 bits for the green channel; 24 bits are not used. |
| XG_FORMAT_D32_FLOAT_S8X24_UINT | A 32-bit floating-point component, and 2 unsigned-integer components with additional 32 bits. This format supports 32-bit depth and 8-bit stencil; 24 bits are not used. |
| XG_FORMAT_R32_FLOAT_X8X24_TYPELESS | A 32-bit floating-point component, and 2 typeless components with additional 32 bits. This format supports a 32-bit red channel, and 8 bits and 24 bits are not used. |
| XG_FORMAT_X32_TYPELESS_G8X24_UINT | A 32-bit typeless component, and 2 unsigned-integer components with additional 32 bits. This format has 32 bits that are not used, 8 bits for the green channel, and 24 bits that are not used. |
| XG_FORMAT_R10G10B10A2_TYPELESS | A 4-component, 32-bit, typeless format that supports 10 bits for each color and 2 bits for alpha. |
| XG_FORMAT_R10G10B10A2_UNORM | A 4-component, 32-bit, unsigned-normalized-integer format that supports 10 bits for each color and 2 bits for alpha. |
| XG_FORMAT_R10G10B10A2_UINT | A 4-component, 32-bit, unsigned-integer format that supports 10 bits for each color and 2 bits for alpha. |
| XG_FORMAT_R11G11B10_FLOAT | Three partial-precision, floating-point numbers encoded into a single 32-bit value: a variant of s10e5, which is a sign bit, a 10-bit mantissa, and a 5-bit biased (15) exponent. There are no sign bits, and there is a 5-bit biased (15) exponent for each channel, a 6-bit mantissa for R and G, and a 5-bit mantissa for B, as shown in this illustration: <br/> **Figure 1.  Illustration of the bits in the three partial-precision, floating-point numbers**<br/>![Diagram that shows the bit assignments for a 32-bit value that represents three partial-precision, floating-point numbers.](r11g11b10_float.png)  |
| XG_FORMAT_R8G8B8A8_TYPELESS | A 4-component, 32-bit, typeless format that supports 8 bits per channel, including alpha. |
| XG_FORMAT_R8G8B8A8_UNORM | A 4-component, 32-bit, unsigned-normalized-integer format that supports 8 bits per channel, including alpha. |
| XG_FORMAT_R8G8B8A8_UNORM_SRGB | A 4-component, 32-bit, unsigned-normalized integer sRGB format that supports 8 bits per channel, including alpha. |
| XG_FORMAT_R8G8B8A8_UINT | A 4-component, 32-bit, unsigned-integer format that supports 8 bits per channel, including alpha. |
| XG_FORMAT_R8G8B8A8_SNORM | A 4-component, 32-bit, signed-normalized-integer format that supports 8 bits per channel, including alpha. |
| XG_FORMAT_R8G8B8A8_SINT | A 4-component, 32-bit, signed-integer format that supports 8 bits per channel, including alpha. |
| XG_FORMAT_R16G16_TYPELESS | A 2-component, 32-bit, typeless format that supports 16 bits for the red channel and 16 bits for the green channel. |
| XG_FORMAT_R16G16_FLOAT | A 2-component, 32-bit, floating-point format that supports 16 bits for the red channel and 16 bits for the green channel. |
| XG_FORMAT_R16G16_UNORM | A 2-component, 32-bit, unsigned-normalized-integer format that supports 16 bits for the green channel and 16 bits for the red channel. |
| XG_FORMAT_R16G16_UINT | A 2-component, 32-bit, unsigned-integer format that supports 16 bits for the red channel and 16 bits for the green channel. |
| XG_FORMAT_R16G16_SNORM | A 2-component, 32-bit, signed-normalized-integer format that supports 16 bits for the red channel and 16 bits for the green channel. |
| XG_FORMAT_R16G16_SINT | A 2-component, 32-bit, signed-integer format that supports 16 bits for the red channel and 16 bits for the green channel. |
| XG_FORMAT_R32_TYPELESS | A single-component, 32-bit, typeless format that supports 32 bits for the red channel. |
| XG_FORMAT_D32_FLOAT | A single-component, 32-bit, floating-point format that supports 32 bits for depth. |
| XG_FORMAT_R32_FLOAT | A single-component, 32-bit, floating-point format that supports 32 bits for the red channel. |
| XG_FORMAT_R32_UINT | A single-component, 32-bit, unsigned-integer format that supports 32 bits for the red channel. |
| XG_FORMAT_R32_SINT | A single-component, 32-bit, signed-integer format that supports 32 bits for the red channel. |
| XG_FORMAT_R24G8_TYPELESS | A 2-component, 32-bit, typeless format that supports 24 bits for the red channel and 8 bits for the green channel. |
| XG_FORMAT_D24_UNORM_S8_UINT | A 32-bit, z-buffer format that supports 24 bits for depth and 8 bits for stencil. |
| XG_FORMAT_R24_UNORM_X8_TYPELESS | A 32-bit format that contains a 24-bit, single-component, unsigned-normalized integer with additional typeless 8 bits. This format has a 24-bit red channel and 8 bits that are not used. |
| XG_FORMAT_X24_TYPELESS_G8_UINT | A 32-bit format that contains a 24-bit, single-component, typeless format, with an additional 8-bit, unsigned-integer component. This format has 24 bits that are not used and an 8-bit green channel. |
| XG_FORMAT_R8G8_TYPELESS | A 2-component, 16-bit, typeless format that supports 8 bits for the red channel and 8 bits for the green channel. |
| XG_FORMAT_R8G8_UNORM | A 2-component, 16-bit, unsigned-normalized-integer format that supports 8 bits for the red channel and 8 bits for the green channel. |
| XG_FORMAT_R8G8_UINT | A 2-component, 16-bit, unsigned-integer format that supports 8 bits for the red channel and 8 bits for the green channel. |
| XG_FORMAT_R8G8_SNORM | A 2-component, 16-bit, signed-normalized-integer format that supports 8 bits for the red channel and 8 bits for the green channel. |
| XG_FORMAT_R8G8_SINT | A 2-component, 16-bit, signed-integer format that supports 8 bits for the red channel and 8 bits for the green channel. |
| XG_FORMAT_R16_TYPELESS | A single-component, 16-bit, typeless format that supports 16 bits for the red channel. |
| XG_FORMAT_R16_FLOAT | A single-component, 16-bit, floating-point format that supports 16 bits for the red channel. |
| XG_FORMAT_D16_UNORM | A single-component, 16-bit, unsigned-normalized-integer format that supports 16 bits for depth. |
| XG_FORMAT_R16_UNORM | A single-component, 16-bit, unsigned-normalized-integer format that supports 16 bits for the red channel. |
| XG_FORMAT_R16_UINT | A single-component, 16-bit, unsigned-integer format that supports 16 bits for the red channel. |
| XG_FORMAT_R16_SNORM | A single-component, 16-bit, signed-normalized-integer format that supports 16 bits for the red channel. |
| XG_FORMAT_R16_SINT | A single-component, 16-bit, signed-integer format that supports 16 bits for the red channel. |
| XG_FORMAT_R8_TYPELESS | A single-component, 8-bit, typeless format that supports 8 bits for the red channel. |
| XG_FORMAT_R8_UNORM | A single-component, 8-bit, unsigned-normalized-integer format that supports 8 bits for the red channel. |
| XG_FORMAT_R8_UINT | A single-component, 8-bit, unsigned-integer format that supports 8 bits for the red channel. |
| XG_FORMAT_R8_SNORM | A single-component, 8-bit, signed-normalized-integer format that supports 8 bits for the red channel. |
| XG_FORMAT_R8_SINT | A single-component, 8-bit, signed-integer format that supports 8 bits for the red channel. |
| XG_FORMAT_A8_UNORM | A single-component, 8-bit, unsigned-normalized-integer format for alpha only. |
| XG_FORMAT_R1_UNORM | A single-component, 1-bit, unsigned-normalized-integer format that supports 1 bit for the red channel. <sup>2</sup>. |
| XG_FORMAT_R9G9B9E5_SHAREDEXP | Three partial-precision, floating-point numbers encoded into a single 32-bit value and all sharing the same 5-bit exponent: a variant of s10e5, which is a sign bit, a 10-bit mantissa, and a 5-bit biased (15) exponent. There is no sign bit, but there is a shared, 5-bit biased (15) exponent and a 9-bit mantissa for each channel, as shown in this illustration: <sup>2</sup>.  **Figure 2.  Illustration of the bits in the three partial-precision, floating-point numbers**![Diagram that shows the bit assignments for a 32-bit value that represents three partial-precision, floating-point numbers, all of which share the same 5-bit exponent.](rgbe.png) |
| XG_FORMAT_R8G8_B8G8_UNORM | A 4-component, 32-bit, unsigned-normalized-integer format. This packed RGB format is analogous to the UYVY format. Each 32-bit block describes a pair of pixels: (R8, G8, B8) and (R8, G8, B8), where the R8 and B8 values are repeated and the G8 values are unique to each pixel. <sup>3</sup> |
| XG_FORMAT_G8R8_G8B8_UNORM | A 4-component, 32-bit, unsigned-normalized-integer format. This packed RGB format is analogous to the YUY2 format. Each 32-bit block describes a pair of pixels: (R8, G8, B8) and (R8, G8, B8), where the R8 and B8 values are repeated and the G8 values are unique to each pixel. <sup>3</sup> |
| XG_FORMAT_BC1_TYPELESS | 4-component, typeless block-compression format. For info about block-compression formats, see [Texture Block Compression in Direct3D 11](https://msdn.microsoft.com/library/hh308955.aspx). |
| XG_FORMAT_BC1_UNORM | 4-component block-compression format. For info about block-compression formats, see [Texture Block Compression in Direct3D 11](https://msdn.microsoft.com/library/hh308955.aspx). |
| XG_FORMAT_BC1_UNORM_SRGB | 4-component block-compression format for sRGB data. For info about block-compression formats, see [Texture Block Compression in Direct3D 11](https://msdn.microsoft.com/library/hh308955.aspx). |
| XG_FORMAT_BC2_TYPELESS | 4-component, typeless block-compression format. For info about block-compression formats, see [Texture Block Compression in Direct3D 11](https://msdn.microsoft.com/library/hh308955.aspx). |
| XG_FORMAT_BC2_UNORM | 4-component block-compression format. For info about block-compression formats, see [Texture Block Compression in Direct3D 11](https://msdn.microsoft.com/library/hh308955.aspx). |
| XG_FORMAT_BC2_UNORM_SRGB | 4-component block-compression format for sRGB data. For info about block-compression formats, see [Texture Block Compression in Direct3D 11](https://msdn.microsoft.com/library/hh308955.aspx). |
| XG_FORMAT_BC3_TYPELESS | 4-component, typeless block-compression format. For info about block-compression formats, see [Texture Block Compression in Direct3D 11](https://msdn.microsoft.com/library/hh308955.aspx). |
| XG_FORMAT_BC3_UNORM | 4-component block-compression format. For info about block-compression formats, see [Texture Block Compression in Direct3D 11](https://msdn.microsoft.com/library/hh308955.aspx). |
| XG_FORMAT_BC3_UNORM_SRGB | 4-component block-compression format for sRGB data. For info about block-compression formats, see [Texture Block Compression in Direct3D 11](https://msdn.microsoft.com/library/hh308955.aspx). |
| XG_FORMAT_BC4_TYPELESS | 1-component, typeless block-compression format. For info about block-compression formats, see [Texture Block Compression in Direct3D 11](https://msdn.microsoft.com/library/hh308955.aspx). |
| XG_FORMAT_BC4_UNORM | 1-component block-compression format. For info about block-compression formats, see [Texture Block Compression in Direct3D 11](https://msdn.microsoft.com/library/hh308955.aspx). |
| XG_FORMAT_BC4_SNORM | 1-component block-compression format. For info about block-compression formats, see [Texture Block Compression in Direct3D 11](https://msdn.microsoft.com/library/hh308955.aspx). |
| XG_FORMAT_BC5_TYPELESS | 2-component, typeless block-compression format. For info about block-compression formats, see [Texture Block Compression in Direct3D 11](https://msdn.microsoft.com/library/hh308955.aspx). |
| XG_FORMAT_BC5_UNORM | 2-component block-compression format. For info about block-compression formats, see [Texture Block Compression in Direct3D 11](https://msdn.microsoft.com/library/hh308955.aspx). |
| XG_FORMAT_BC5_SNORM | 2-component block-compression format. For info about block-compression formats, see [Texture Block Compression in Direct3D 11](https://msdn.microsoft.com/library/hh308955.aspx). |
| XG_FORMAT_B5G6R5_UNORM | A 3-component, 16-bit, unsigned-normalized-integer format that supports 5 bits for blue, 6 bits for green, and 5 bits for red. |
| XG_FORMAT_B5G5R5A1_UNORM | A 4-component, 16-bit, unsigned-normalized-integer format that supports 5 bits for each color channel and a 1-bit alpha. |
| XG_FORMAT_B8G8R8A8_UNORM | A 4-component, 32-bit, unsigned-normalized-integer format that supports 8 bits for each color channel and an 8-bit alpha. |
| XG_FORMAT_B8G8R8X8_UNORM | A 4-component, 32-bit, unsigned-normalized-integer format that supports 8 bits for each color channel and 8 bits that are not used. |
| XG_FORMAT_R10G10B10_XR_BIAS_A2_UNORM | A 4-component, 32-bit, 2.8-biased, fixed-point format that supports 10 bits for each color channel and a 2-bit alpha. |
| XG_FORMAT_B8G8R8A8_TYPELESS | A 4-component, 32-bit, typeless format that supports 8 bits for each channel, including alpha. <sup>4</sup> |
| XG_FORMAT_B8G8R8A8_UNORM_SRGB | A 4-component, 32-bit, unsigned-normalized standard RGB format that supports 8 bits for each channel, including alpha. <sup>4</sup> |
| XG_FORMAT_B8G8R8X8_TYPELESS | A 4-component, 32-bit, typeless format that supports 8 bits for each color channel, with 8 bits that are not used. <sup>4</sup> |
| XG_FORMAT_B8G8R8X8_UNORM_SRGB | A 4-component, 32-bit, unsigned-normalized standard RGB format that supports 8 bits for each color channel, with 8 bits that are not used. <sup>4</sup> |
| XG_FORMAT_BC6H_TYPELESS | A typeless block-compression format. <sup>4</sup> For info about block-compression formats, see [Texture Block Compression in Direct3D 11](https://msdn.microsoft.com/library/hh308955.aspx). |
| XG_FORMAT_BC6H_UF16 | A block-compression format. <sup>4</sup> For info about block-compression formats, see [Texture Block Compression in Direct3D 11](https://msdn.microsoft.com/library/hh308955.aspx). |
| XG_FORMAT_BC6H_SF16 | A block-compression format. <sup>4</sup> For info about block-compression formats, see [Texture Block Compression in Direct3D 11](https://msdn.microsoft.com/library/hh308955.aspx). |
| XG_FORMAT_BC7_TYPELESS | A typeless block-compression format. <sup>4</sup> For info about block-compression formats, see [Texture Block Compression in Direct3D 11](https://msdn.microsoft.com/library/hh308955.aspx). |
| XG_FORMAT_BC7_UNORM | A block-compression format. <sup>4</sup> For info about block-compression formats, see [Texture Block Compression in Direct3D 11](https://msdn.microsoft.com/library/hh308955.aspx). |
| XG_FORMAT_BC7_UNORM_SRGB | A block-compression format. <sup>4</sup> For info about block-compression formats, see [Texture Block Compression in Direct3D 11](https://msdn.microsoft.com/library/hh308955.aspx). |
| XG_FORMAT_AYUV | Most common YUV 4:4:4 video resource format. The valid view formats for this video resource format are DXGI_FORMAT_R8G8B8A8_UNORM and DXGI_FORMAT_R8G8B8A8_UINT; for UAVs, an additional valid view format is DXGI_FORMAT_R32_UINT. Using DXGI_FORMAT_R32_UINT for UAVs lets you read as well as write, not just write, as is the case with DXGI_FORMAT_R8G8B8A8_UNORM and DXGI_FORMAT_R8G8B8A8_UINT. Supported view types are SRV, RTV, and UAV. One view provides a straightforward mapping of the entire surface. The mapping to the view channel is V->R8, U->G8, Y->B8, and A->A8. For more info about YUV formats for video rendering, see [Recommended 8-Bit YUV Formats for Video Rendering](https://msdn.microsoft.com/library/dd206750.aspx).  |
| XG_FORMAT_Y410 | 10-bit per channel, packed YUV 4:4:4 video resource format. The valid view formats for this video resource format are DXGI_FORMAT_R10G10B10A2_UNORM and DXGI_FORMAT_R10G10B10A2_UINT; for UAVs, an additional valid view format is DXGI_FORMAT_R32_UINT. Using DXGI_FORMAT_R32_UINT for UAVs lets you read as well as write, not just write, as is the case with DXGI_FORMAT_R10G10B10A2_UNORM and DXGI_FORMAT_R10G10B10A2_UINT. Supported view types are SRV and UAV. One view provides a straightforward mapping of the entire surface. The mapping to the view channel is U->R10, Y->G10, V->B10, and A->A2. For more info about YUV formats for video rendering, see [Recommended 8-Bit YUV Formats for Video Rendering](https://msdn.microsoft.com/library/dd206750.aspx).  |
| XG_FORMAT_Y416 | 16-bit per channel, packed YUV 4:4:4 video resource format. The valid view formats for this video resource format are DXGI_FORMAT_R16G16B16A16_UNORM and DXGI_FORMAT_R16G16B16A16_UINT. Supported view types are SRV and UAV. One view provides a straightforward mapping of the entire surface. The mapping to the view channel is U->R16, Y->G16, V->B16, and A->A16. For more info about YUV formats for video rendering, see [Recommended 8-Bit YUV Formats for Video Rendering](https://msdn.microsoft.com/library/dd206750.aspx).  |
| XG_FORMAT_NV12 | Most common YUV 4:2:0 video resource format. Valid luminance data view formats for this video resource format are DXGI_FORMAT_R8_UNORM and DXGI_FORMAT_R8_UINT. Valid chrominance data view formats (where width and height are each 1/2 of the luminance view) for this video resource format are DXGI_FORMAT_R8G8_UNORM and DXGI_FORMAT_R8G8_UINT. Supported view types are SRV, RTV, and UAV. For luminance data view, the mapping to the view channel is Y->R8. For chrominance data view, the mapping to the view channel is U->R8 and V->G8. For more info about YUV formats for video rendering, see [Recommended 8-Bit YUV Formats for Video Rendering](https://msdn.microsoft.com/library/dd206750.aspx).  |
| XG_FORMAT_P010 | 10-bit per channel, planar YUV 4:2:0 video resource format. Valid luminance data view formats for this video resource format are DXGI_FORMAT_R16_UNORM and DXGI_FORMAT_R16_UINT. The runtime does not enforce whether the lowest 6 bits are 0; this assumes that this video resource format is a 10-bit format that uses 16 bits. If required, application shader code would have to enforce this manually. From the runtime's point of view, DXGI_FORMAT_P010 is no different from DXGI_FORMAT_P016. Valid chrominance data view formats (where width and height are each 1/2 of the luminance view) for this video resource format are DXGI_FORMAT_R16G16_UNORM and DXGI_FORMAT_R16G16_UINT. For UAVs, an additional valid chrominance data view format is DXGI_FORMAT_R32_UINT. Using DXGI_FORMAT_R32_UINT for UAVs lets you read as well as write, not just write, as is the case with DXGI_FORMAT_R16G16_UNORM and DXGI_FORMAT_R16G16_UINT. Supported view types are SRV, RTV, and UAV. For luminance data view, the mapping to the view channel is Y->R16. For chrominance data view, the mapping to the view channel is U->R16 and V->G16. For more info about YUV formats for video rendering, see [Recommended 8-Bit YUV Formats for Video Rendering](https://msdn.microsoft.com/library/dd206750.aspx).  |
| XG_FORMAT_P016 | 16-bit per channel, planar YUV 4:2:0 video resource format. Valid luminance data view formats for this video resource format are DXGI_FORMAT_R16_UNORM and DXGI_FORMAT_R16_UINT. Valid chrominance data view formats (where width and height are each 1/2 of the luminance view) for this video resource format are DXGI_FORMAT_R16G16_UNORM and DXGI_FORMAT_R16G16_UINT. For UAVs, an additional valid chrominance data view format is DXGI_FORMAT_R32_UINT. Using DXGI_FORMAT_R32_UINT for UAVs lets you read as well as write, not just write, as is the case with DXGI_FORMAT_R16G16_UNORM and DXGI_FORMAT_R16G16_UINT. Supported view types are SRV, RTV, and UAV. For luminance data view, the mapping to the view channel is Y->R16. For chrominance data view, the mapping to the view channel is U->R16 and V->G16. For more info about YUV formats for video rendering, see [Recommended 8-Bit YUV Formats for Video Rendering](https://msdn.microsoft.com/library/dd206750.aspx).  |
| XG_FORMAT_420_OPAQUE | 8-bit per channel, planar YUV 4:2:0 video resource format. This format is subsampled where each pixel has its own Y value but each 2x2 pixel block shares a single U and V value. The runtime requires that the width and height of all resources created with this format are multiples of 2. The runtime also requires that the left, right, top, and bottom members of any RECT used for this format are multiples of 2. This format differs from DXGI_FORMAT_NV12 in that the layout of the data within the resource is completely opaque to applications. Applications can't use the CPU to map the resource and then access the data within the resource. You can't use shaders with this format. Because of this behavior, legacy hardware that supports a non-NV12 4:2:0 layout (for example, YV12) can be used. Also, new hardware that has a 4:2:0 implementation better than NV12 can be used when the application does not need the data to be in a standard layout. For more info about YUV formats for video rendering, see [Recommended 8-Bit YUV Formats for Video Rendering](https://msdn.microsoft.com/library/dd206750.aspx).  |
| XG_FORMAT_YUY2 | Most common YUV 4:2:2 video resource format. The valid view formats for this video resource format are DXGI_FORMAT_R8G8B8A8_UNORM and DXGI_FORMAT_R8G8B8A8_UINT; for UAVs, an additional valid view format is DXGI_FORMAT_R32_UINT. Using DXGI_FORMAT_R32_UINT for UAVs lets you read as well as write, not just write, as is the case with DXGI_FORMAT_R8G8B8A8_UNORM and DXGI_FORMAT_R8G8B8A8_UINT. Supported view types are SRV and UAV. One view provides a straightforward mapping of the entire surface. The mapping to the view channel is Y0->R8, U0->G8, Y1->B8, and V0->A8. A unique valid view format for this video resource format is DXGI_FORMAT_R8G8_B8G8_UNORM. With this view format, the width of the view appears to be twice what the DXGI_FORMAT_R8G8B8A8_UNORM or DXGI_FORMAT_R8G8B8A8_UINT view would be when hardware reconstructs RGBA automatically on read and before filtering. This Direct3D hardware behavior is legacy and is likely not useful anymore. With this view format, the mapping to the view channel is Y0->R8, U0-> G8[0], Y1->B8, and V0-> G8[1]. For more info about YUV formats for video rendering, see [Recommended 8-Bit YUV Formats for Video Rendering](https://msdn.microsoft.com/library/dd206750.aspx).  |
| XG_FORMAT_Y210 | 10-bit per channel, packed YUV 4:2:2 video resource format. The valid view formats for this video resource format are DXGI_FORMAT_R16G16B16A16_UNORM and DXGI_FORMAT_R16G16B16A16_UINT. The runtime does not enforce whether the lowest 6 bits are 0; this assumes that this video resource format is a 10-bit format that uses 16 bits. If required, application shader code would have to enforce this manually. From the runtime's point of view, DXGI_FORMAT_Y210 is no different from DXGI_FORMAT_Y216. Supported view types are SRV and UAV. One view provides a straightforward mapping of the entire surface. The mapping to the view channel is Y0->R16, U->G16, Y1->B16, and V->A16. For more info about YUV formats for video rendering, see [Recommended 8-Bit YUV Formats for Video Rendering](https://msdn.microsoft.com/library/dd206750.aspx).  |
| XG_FORMAT_Y216 | 16-bit per channel, packed YUV 4:2:2 video resource format. The valid view formats for this video resource format are DXGI_FORMAT_R16G16B16A16_UNORM and DXGI_FORMAT_R16G16B16A16_UINT. Supported view types are SRV and UAV. One view provides a straightforward mapping of the entire surface. The mapping to the view channel is Y0->R16, U->G16, Y1->B16, and V->A16. For more info about YUV formats for video rendering, see [Recommended 8-Bit YUV Formats for Video Rendering](https://msdn.microsoft.com/library/dd206750.aspx).  |
| XG_FORMAT_NV11 | Most common planar YUV 4:1:1 video resource format. Valid luminance data view formats for this video resource format are DXGI_FORMAT_R8_UNORM and DXGI_FORMAT_R8_UINT. Valid chrominance data view formats (width and height are each 1/4 of the luminance view) for this video resource format are DXGI_FORMAT_R8G8_UNORM and DXGI_FORMAT_R8G8_UINT. Supported view types are SRV, RTV, and UAV. For luminance data view, the mapping to the view channel is Y->R8. For chrominance data view, the mapping to the view channel is U->R8 and V->G8. For more info about YUV formats for video rendering, see [Recommended 8-Bit YUV Formats for Video Rendering](https://msdn.microsoft.com/library/dd206750.aspx).  |
| XG_FORMAT_AI44 | 4-bit palletized YUV format commonly used for DVD subpicture. For more info about YUV formats for video rendering, see [Recommended 8-Bit YUV Formats for Video Rendering](https://msdn.microsoft.com/library/dd206750.aspx).  |
| XG_FORMAT_IA44 | 4-bit palletized YUV format commonly used for DVD subpicture. For more info about YUV formats for video rendering, see [Recommended 8-Bit YUV Formats for Video Rendering](https://msdn.microsoft.com/library/dd206750.aspx).  |
| XG_FORMAT_P8 | 8-bit palletized format used for palletized RGB data when the processor processes ISDB-T data and for palletized YUV data when the processor processes BluRay data. For more info about YUV formats for video rendering, see [Recommended 8-Bit YUV Formats for Video Rendering](https://msdn.microsoft.com/library/dd206750.aspx).  |
| XG_FORMAT_A8P8 | 8-bit palletized format with 8 bits of alpha that's used for palletized YUV data when the processor processes BluRay data. For more info about YUV formats for video rendering, see [Recommended 8-Bit YUV Formats for Video Rendering](https://msdn.microsoft.com/library/dd206750.aspx).  |
| XG_FORMAT_B4G4R4A4_UNORM | A 4-component, 16-bit, unsigned-normalized-integer format that supports 4 bits for each channel, including alpha. |
| XG_FORMAT_R10G10B10_7E3_A2_FLOAT | Xbox One specific. A 4-component, packed, 32-bit, floating-point render target that includes 30 bits of color and 2 bits of alpha. The 10-bit color channels are formatted by using an unsigned 7e3f, floating-point representation; however, the 2-bit alpha channel is formatted by using an unsigned, normalized integer. The floating-point color values support denormals (often called subnormal numbers), to prevent underflow. |
| XG_FORMAT_R10G10B10_6E4_A2_FLOAT | Xbox One specific. A 4-component, packed, 32-bit floating-point render target that includes 30 bits of color and 2 bits of alpha. The 10-bit color channels are formatted by using an unsigned 6e4, floating-point representation; however, the 2-bit alpha channel is formatted by using an unsigned, normalized integer. The floating-point color values support denormals (often called subnormal numbers), to prevent underflow. |
| XG_FORMAT_D16_UNORM_S8_UINT | A 24-bit z-buffer format that supports 16 bits for depth and 8 bits for stencil. |
| XG_FORMAT_R16_UNORM_X8_TYPELESS | A 24-bit format that contains a 16-bit, single-component, unsigned-normalized integer, with additional typeless 8 bits. This format has 16 bits of the red channel and 8 bits that are not used. |
| XG_FORMAT_X16_TYPELESS_G8_UINT | A 24-bit format that contains a 16-bit, single-component, typeless format, with an additional 8-bit, unsigned-integer component. This format has 16 bits that are not used, and an 8-bit green channel. |
| XG_FORMAT_FORCE_UINT | Forces this enumeration to compile to 32 bits in size. Without this value, some compilers would allow this enumeration to compile to a size other than 32 bits. This value is not used. |
  
## Remarks  
  
XG_FORMAT is identical to DXGI_FORMAT on Xbox. XG_FORMAT is a superset of [DXGI_FORMAT](https://learn.microsoft.com/windows/desktop/api/dxgiformat/ne-dxgiformat-dxgi_format) for Direct3D 11.1 on Windows 8.   
  
A few formats have additional restrictions.  
  
1. A resource declared with the DXGI_FORMAT_R32G32B32 family of formats can't be used simultaneously for vertex and texture data. That is, you may not create a buffer resource with the DXGI_FORMAT_R32G32B32 family of formats that uses any one of the following bind flags: D3D10_BIND_VERTEX_BUFFER, D3D10_BIND_INDEX_BUFFER, D3D10_BIND_CONSTANT_BUFFER, or D3D10_BIND_STREAM_OUTPUT (see [D3D10_BIND_FLAG](https://msdn.microsoft.com/library/757882a6-146a-4b3b-ba4d-b9b0215be5b8)).  

1. DXGI_FORMAT_R1_UNORM is designed specifically for text filtering and must be used with a format-specific, configurable 8x8 filter mode. When calling an HLSL sampling function using this format, the address offset parameter must be set to (0,0).  

1. A resource that uses a subsampled format (such as DXGI_FORMAT_R8G8_B8G8) must have a size that's a multiple of 2 in the x dimension.  

1. Format is not available in Direct3D 10 and Direct3D 10.1.  
  
The following topics provide lists of the formats supported by particular hardware [feature levels](https://msdn.microsoft.com/library/ff476876.aspx):  
  
  * [Hardware Support for Direct3D 11.1 Formats](https://msdn.microsoft.com/library/hh404483.aspx)  
  * [Hardware Support for Direct3D 11 Formats](https://msdn.microsoft.com/library/ff471325.aspx)  
  * [Hardware Support for Direct3D 10.1 Formats](https://msdn.microsoft.com/library/dc8655e8-219e-4f21-9f6e-ebec0e0e22cb)  
  * [Hardware Support for Direct3D 10 Formats](https://msdn.microsoft.com/library/34b79f33-dc3e-4f9a-93e7-70ec617512a5)  
  * [Hardware Support for Direct3D 10Level9 Formats](https://msdn.microsoft.com/library/ff471324.aspx)  
  
For a list of the **DirectXMath** types that map to the [DXGI_FORMAT](https://learn.microsoft.com/windows/desktop/api/dxgiformat/ne-dxgiformat-dxgi_format) values, see [DirectXMath Library Internals](https://msdn.microsoft.com/library/ee418728.aspx).   
  
<a id="Format_Modifiers"></a>
  
### Format modifiers  
  
Each enumeration value contains a format modifier that describes the data type.  
  
| Format modifiers | Description |
| ---------------- | ----------- |
| _FLOAT | A floating-point value. 32-bit floating-point formats use IEEE 754, single-precision (s23e8 format): sign bit, 8-bit biased (127) exponent, and 23-bit mantissa. 16-bit floating-point formats use half-precision (s10e5 format): sign bit, 5-bit biased (15) exponent, and 10-bit mantissa. |
| _SINT | Two's complement signed integer. For example, a 3-bit SINT represents the values -4, -3, -2, -1, 0, 1, 2, and 3. |
| _SNORM | Signed, normalized integer that's interpreted in a resource as a signed integer and is interpreted in a shader as a signed, normalized, floating-point value in the range of [-1, 1]. For a 2's complement number, the maximum value is 1.0f (a 5-bit value 01111 maps to 1.0f), and the minimum value is -1.0f (a 5-bit value 10000 maps to -1.0f). In addition, the second-minimum number maps to -1.0f (a 5-bit value 10001 maps to -1.0f). The resulting integer representations are evenly spaced floating-point values in the range of (-1.0f...0.0f), as well as a complementary set of representations for numbers in the range of (0.0f...1.0f). |
| _SRGB | Standard RGB data, which roughly displays colors in a linear ramp of luminosity levels such that an average observer, under average viewing conditions, can view them on an average display. All 0s map to 0.0f, and all 1s map to 1.0f. The sequence of unsigned integer encodings between all 0s and all 1s represent a nonlinear progression in the floating-point interpretation of the numbers between 0.0f and 1.0f. For more details, see the SRGB color standard, IEC 61996-2-1, at IEC (International Electrotechnical Commission). Conversion to or from sRGB space is automatically done by D3DX10 or D3DX9 texture-load functions. If the format has an alpha channel, the alpha data is treated as linear. |
| _TYPELESS | Typeless data with a defined number of bits. Typeless formats are designed for creating typeless resources: that is, resources whose size is known but whose data type is not yet fully defined. When a typeless resource is bound to a shader, the application or shader must resolve the format type, which must match the number of bits per component in the typeless format. A typeless format contains one or more subformats, and each subformat resolves the data type. For example, in the R32G32B32 group, which defines types for 3-component 96-bit data, there is one typeless format and three fully typed subformats:  <br/>DXGI_FORMAT_R32G32B32_TYPELESS<br/>DXGI_FORMAT_R32G32B32_FLOAT<br/>DXGI_FORMAT_R32G32B32_UINT<br/>DXGI_FORMAT_R32G32B32_SINT<br/> |
| _UINT | Unsigned integer. For instance, a 3-bit UINT represents the values 0, 1, 2, 3, 4, 5, 6, and 7. |
| _UNORM | Unsigned, normalized integer that's interpreted in a resource as an unsigned integer, and in a shader as an unsigned, normalized floating-point value in the range of [0, 1]. All 0s map to 0.0f, and all 1s map to 1.0f. A sequence of evenly spaced floating-point values from 0.0f to 1.0f are represented. For instance, a 2-bit UNORM represents 0.0f, 1/3, 2/3, and 1.0f. |
  
<a id="New_Resource_Formats"></a>
  
### New Resource Formats  
  
Direct3D 10 offers new data compression formats for compressing high-dynamic-range (HDR) lighting data, normal maps, and heightfields to a fraction of their original size. These compression types include:  
  
  * Shared-exponent HDR format (RGBE)  
  * New block-compressed, 1-2 channel UNORM/SNORM formats  
  
The block compression formats can be used for any 2D or 3D texture type (Texture2D, Texture2DArray, Texture3D, or TextureCube), including mipmap surfaces. The block compression techniques require texture dimensions to be a multiple of 4, because the implementation compresses on blocks of 4x4 texels. In the texture sampler, compressed formats are always decompressed before texture filtering.  
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
## See also  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  
[DXGI_FORMAT](https://learn.microsoft.com/windows/desktop/api/dxgiformat/ne-dxgiformat-dxgi_format)  
[DirectXMath Library Internals](https://msdn.microsoft.com/library/ee418728.aspx)  
[D3D10_BIND_FLAG](https://msdn.microsoft.com/library/757882a6-146a-4b3b-ba4d-b9b0215be5b8)  
[Hardware feature levels](https://msdn.microsoft.com/library/ff476876.aspx)  
[Hardware Support for Direct3D 11.1 Formats](https://msdn.microsoft.com/library/hh404483.aspx)  
[Hardware Support for Direct3D 11 Formats](https://msdn.microsoft.com/library/ff471325.aspx)  
[Hardware Support for Direct3D 10.1 Formats](https://msdn.microsoft.com/library/dc8655e8-219e-4f21-9f6e-ebec0e0e22cb)  
[Hardware Support for Direct3D 10 Formats](https://msdn.microsoft.com/library/34b79f33-dc3e-4f9a-93e7-70ec617512a5)  
[Hardware Support for Direct3D 10Level9 Formats](https://msdn.microsoft.com/library/ff471324.aspx)  

