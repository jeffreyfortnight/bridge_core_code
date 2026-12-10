---
author: sdgmiller
title: "D3D12XBOX_SHADER_RESOURCE_VIEW_DESC (Xbox One family)"
description: "Describes a shader resource view (SRV)."
kindex: D3D12XBOX_SHADER_RESOURCE_VIEW_DESC
ms.author: mattbron
ms.topic: reference
edited: 07/12/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_SHADER_RESOURCE_VIEW_DESC (Xbox One family)  

Describes a shader resource view (SRV).

## Syntax  
  
```cpp
typedef struct D3D12XBOX_SHADER_RESOURCE_VIEW_DESC {  
    DXGI_FORMAT Format;  
    D3D12_SRV_DIMENSION ViewDimension;  
    UINT Shader4ComponentMapping;  
    union  
    {  
        D3D12_BUFFER_SRV Buffer;  
        D3D12_TEX1D_SRV Texture1D;  
        D3D12_TEX1D_ARRAY_SRV Texture1DArray;  
        D3D12_TEX2D_SRV Texture2D;  
        D3D12_TEX2D_ARRAY_SRV Texture2DArray;  
        D3D12_TEX2DMS_SRV Texture2DMS;  
        D3D12_TEX2DMS_ARRAY_SRV Texture2DMSArray;  
        D3D12_TEX3D_SRV Texture3D;  
        D3D12_TEXCUBE_SRV TextureCube;  
        D3D12_TEXCUBE_ARRAY_SRV TextureCubeArray;  
    };  
    D3D12_GPU_VIRTUAL_ADDRESS ResourceLocation;  
    D3D12XBOX_DATA_FORMAT DataFormat;  
    D3D12XBOX_NUMBER_FORMAT NumberFormat;  
    UINT MemoryType;  
    FLOAT TextureWarnLevelOfDetail;  
    INT TexturePerfModulation;  
} D3D12XBOX_SHADER_RESOURCE_VIEW_DESC  
```
  
### Members  
  
*Format*  
Type: DXGI_FORMAT  
  
The viewing format of the resource. For more information, see the Remarks section.
  
*ViewDimension*  
Type: [D3D12_SRV_DIMENSION](../enums/d3d12_srv_dimension.md)  
  
The shader resource type of the view. This type is the same as the resource type of the underlying resource. This member determines the type of data that is stored in the Buffer/Texture1D/Texture2D/etc union below.
  
*Shader4ComponentMapping*  
Type: UINT  
  
A [D3D12_SHADER_COMPONENT_MAPPING](https://learn.microsoft.com/windows/desktop/api/d3d12/ne-d3d12-d3d12_shader_component_mapping) enumeration constant that specifies how a shader resource view (SRV) routes memory for the return components in a shader after a memory fetch.  
  
*Buffer*  
Type: [D3D12_BUFFER_SRV](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_buffer_srv)  
  
A **D3D12_BUFFER_SRV** structure that views the resource as a buffer.  
  
*Texture1D*  
Type: [D3D12_TEX1D_SRV](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_tex1d_srv)  
  
A **D3D12_TEX1D_SRV** structure that views the resource as a 1D texture.  
  
*Texture1DArray*  
Type: [D3D12_TEX1D_ARRAY_SRV](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_tex1d_array_srv)  
  
A **D3D12_TEX1D_ARRAY_SRV** structure that views the resource as a 1D-texture array.  
  
*Texture2D*  
Type: [D3D12_TEX2D_SRV](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_tex2d_srv)  
  
A **D3D12_TEX2D_SRV** structure that views the resource as a 2D texture.  
  
*Texture2DArray*  
Type: [D3D12_TEX2D_ARRAY_SRV](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_tex2d_array_srv)  
  
A **D3D12_TEX2D_ARRAY_SRV** structure that views the resource as a 2D-texture array.  
  
*Texture2DMS*  
Type: [D3D12_TEX2DMS_SRV](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_tex2dms_srv)  
  
A **D3D12_TEX2DMS_SRV** structure that views the resource as a 2D-multisampled texture.  
  
*Texture2DMSArray*  
Type: [D3D12_TEX2DMS_ARRAY_SRV](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_tex2dms_array_srv)  
  
A **D3D12_TEX2DMS_ARRAY_SRV** structure that views the resource as a 2D-multisampled-texture array.  
  
*Texture3D*  
Type: [D3D12_TEX3D_SRV](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_tex3d_srv)  
  
A **D3D12_TEX3D_SRV** structure that views the resource as a 3D texture.  
  
*TextureCube*  
Type: [D3D12_TEXCUBE_SRV](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_texcube_srv)  
  
A **D3D12_TEXCUBE_SRV** structure that views the resource as a 3D-cube texture.  
  
*TextureCubeArray*  
Type: [D3D12_TEXCUBE_ARRAY_SRV](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_texcube_array_srv)  
  
A **D3D12_TEXCUBE_ARRAY_SRV** structure that views the resource as a 3D-cube-texture array.  
  
*ResourceLocation*  
Type: [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12_gpu_virtual_address)  
  
(Xbox One; not on PC) The location of the resource.  
  
*DataFormat*  
Type: [D3D12XBOX_DATA_FORMAT](../enums/d3d12xbox_data_format.md)  
  
(Xbox One; not on PC) The data format as a **D3D12XBOX_DATA_FORMAT** enumeration constant.  
  
*NumberFormat*  
Type: [D3D12XBOX_NUMBER_FORMAT](../enums/d3d12xbox_number_format.md)  
  
(Xbox One; not on PC) The number format as a **D3D12XBOX_NUMBER_FORMAT** enumeration constant.  
  
*MemoryType*  
Type: UINT  
  
(Xbox One; not on PC) The type of memory. Reserved and set to zero.  
  
*TextureWarnLevelOfDetail*  
Type: FLOAT  
  
(Xbox One; not on PC) The level of detail for a texture at which a warning message is issued.  
  
*TexturePerfModulation*  
Type: INT  
  
(Xbox One; not on PC) The texture performance modulation.  
  
## Remarks  

A view is a format-specific way of looking at the data in a resource. The view determines what data to look at and how it is cast when read.

When viewing a resource, the resource-view description must specify a typed format that is compatible with the resource format. So that means that you cannot create a resource-view description using any format with _TYPELESS in the name. You can however view a typeless resource by specifying a typed format for the view. For example, a **DXGI_FORMAT_R32G32B32_TYPELESS** resource can be viewed with one of these typed formats: **DXGI_FORMAT_R32G32B32_FLOAT**, **DXGI_FORMAT_R32G32B32_UINT**, and **DXGI_FORMAT_R32G32B32_SINT**, since these typed formats are compatible with the typeless resource. For more information on resource view formats, see [DXGI_FORMAT](https://learn.microsoft.com/windows/desktop/api/dxgiformat/ne-dxgiformat-dxgi_format).
  
This structure is used by [ID3D12Device::CreatePlacedShaderResourceViewX](../interfaces/id3d12device/methods/id3d12device_createplacedshaderresourceviewx.md) and [ID3D12Device::CreatePlacedRawShaderResourceViewX](../interfaces/id3d12device/methods/id3d12device_createplacedrawshaderresourceviewx.md).  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
[DXGI_FORMAT](https://learn.microsoft.com/windows/desktop/api/dxgiformat/ne-dxgiformat-dxgi_format)
  

