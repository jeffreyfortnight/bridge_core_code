---
author: sdgmiller
title: "D3D12XBOX_RESOURCE_DESC (Xbox One family)"
description: "Describes a resource such as a texture."
kindex: D3D12XBOX_RESOURCE_DESC
ms.author: mattbron
ms.topic: reference
edited: 07/17/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_RESOURCE_DESC (Xbox One family)  

Describes a resource, such as a texture.  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_RESOURCE_DESC {  
    D3D12_RESOURCE_DIMENSION Dimension;  
    UINT64 Alignment;  
    UINT64 Width;  
    UINT Height;  
    UINT16 DepthOrArraySize;  
    UINT16 MipLevels;  
    DXGI_FORMAT Format;  
    DXGI_SAMPLE_DESC SampleDesc;  
    D3D12_TEXTURE_LAYOUT Layout;  
    D3D12_RESOURCE_FLAGS Flags;  
    D3D12XBOX_DCC_OPTIONS DccOptions;  
} D3D12XBOX_RESOURCE_DESC  
```
  
### Members  
  
*Dimension*  
Type: [D3D12_RESOURCE_DIMENSION](../enums/d3d12_resource_dimension.md)  
  
This member of [D3D12_RESOURCE_DIMENSION](https://learn.microsoft.com/windows/desktop/api/d3d12/ne-d3d12-d3d12_resource_dimension) specifies the dimensions of the resource (for example, **D3D12_RESOURCE_DIMENSION_TEXTURE1D**) or whether it's a buffer (D3D12_RESOURCE_DIMENSION_BUFFER).  
  
*Alignment*  
Type: UINT64  
  
The alignment.  
  
*Width*  
Type: UINT64  
  
The width of the resource.  
  
*Height*  
Type: UINT  
  
The height of the resource.  
  
*DepthOrArraySize*  
Type: UINT16  
  
The depth of the resource if it's three-dimensional (3D), or the array size if it's an array of one-dimensional (1D) or two-dimensional (2D) resources.  
  
*MipLevels*  
Type: UINT16  
  
The number of mip levels.  
  
*Format*  
Type: DXGI_FORMAT  
  
One member of **DXGI_FORMAT**.  
  
*SampleDesc*  
Type: DXGI_SAMPLE_DESC  
  
Multisampling configuration of the resource. Configuration parameters are defined by the **DXGI_SAMPLE_DESC** structure.  
  
*Layout*  
Type: [D3D12_TEXTURE_LAYOUT](../enums/d3d12_texture_layout.md)  
  
One member of **D3D12_TEXTURE_LAYOUT**.  
  
*Flags*  
Type: [D3D12_RESOURCE_FLAGS](../enums/d3d12_resource_flags.md)  
  
Flags that describe the resource in detail. Valid flags are defined by the **D3D12_RESOURCE_FLAGS** enumeration.  
  
*DccOptions*  
Type: [D3D12XBOX_DCC_OPTIONS](./d3d12xbox_dcc_options.md)  
  
DCC configuration of the resource. Configuration options are defined by the [D3D12XBOX_DCC_OPTIONS](./d3d12xbox_dcc_options.md) structure.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  
  


