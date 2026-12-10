---
author: sdgmiller
title: "D3D12_SUBRESOURCE_FOOTPRINT"
description: "Describes the format, width, height, depth, and row-pitch of the subresource into the parent resource."
kindex: D3D12_SUBRESOURCE_FOOTPRINT
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_subresource_footprint.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_SUBRESOURCE_FOOTPRINT


Describes the format, width, height, depth, and row-pitch of the subresource into the parent resource.



## Syntax

```cpp
typedef struct D3D12_SUBRESOURCE_FOOTPRINT
{
    DXGI_FORMAT Format;
    UINT Width;
    UINT Height;
    UINT Depth;
    UINT RowPitch;
} D3D12_SUBRESOURCE_FOOTPRINT
```

### Members
*Format*  
Type: DXGI_FORMAT

A [DXGI_FORMAT](https://learn.microsoft.com/windows/desktop/api/dxgiformat/ne-dxgiformat-dxgi_format)-typed value that  specifies the viewing format.


*Width*  
Type: UINT

The width of the subresource.


*Height*  
Type: UINT

The height of the subresource.


*Depth*  
Type: UINT

The depth of the subresource.


*RowPitch*  
Type: UINT

The row pitch, or width, or physical size, in bytes, of the subresource data.
This must be a multiple of D3D12_TEXTURE_DATA_PITCH_ALIGNMENT (256), and must be greater than or equal to the size of the data within a row.


## Remarks

Use this structure in the [D3D12_PLACED_SUBRESOURCE_FOOTPRINT](./d3d12_placed_subresource_footprint_public.md) structure.


The helper structure is [CD3DX12_SUBRESOURCE_FOOTPRINT](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-subresource-footprint).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_SUBRESOURCE_FOOTPRINT](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-subresource-footprint)



[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

