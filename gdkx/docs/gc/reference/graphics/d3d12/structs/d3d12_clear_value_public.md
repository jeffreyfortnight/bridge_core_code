---
author: sdgmiller
title: "D3D12_CLEAR_VALUE"
description: "Describes a value used to optimize clear operations for a particular resource."
kindex: D3D12_CLEAR_VALUE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_clear_value.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_CLEAR_VALUE


Describes a value used to optimize clear operations for a particular resource.



## Syntax

```cpp
typedef struct D3D12_CLEAR_VALUE
{
    DXGI_FORMAT Format;
    FLOAT Color;
    D3D12_DEPTH_STENCIL_VALUE DepthStencil;
} D3D12_CLEAR_VALUE
```

### Members
*Format*  
Type: DXGI_FORMAT

Specifies one member of the [DXGI_FORMAT](https://learn.microsoft.com/windows/desktop/api/dxgiformat/ne-dxgiformat-dxgi_format) enum.

The format of the commonly cleared color follows the same validation rules as a view/ descriptor creation. In general, the format of the clear color can be any format in the same typeless group that the resource format belongs to.

This <i>Format</i> must match the format of the view used during the clear operation. It indicates whether the <i>Color</i> or the <i>DepthStencil</i> member is valid and how to convert the values for usage with the resource.


*Color*  
Type: FLOAT[4]

Specifies a 4-entry array of float values, determining the RGBA value. The order of RGBA matches the order used with [ClearRenderTargetView](../../d3d12_xs/interfaces/ID3D12GraphicsCommandList/methods/id3d12graphicscommandlist_clearrendertargetview_xs.md).


*DepthStencil*  
Type: D3D12_DEPTH_STENCIL_VALUE

Specifies one member of [D3D12_DEPTH_STENCIL_VALUE](./d3d12_depth_stencil_value_public.md). These values match the semantics of <i>Depth</i> and <i>Stencil</i> in [ClearDepthStencilView](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_cleardepthstencilview_public.md).


## Remarks

This structure is optionally passed into the following methods:


<ul>
<li>
[ID3D12Device::CreateCommittedResource](../interfaces/id3d12device/methods/id3d12device_createcommittedresource_public.md)
</li>
<li>
[ID3D12Device::CreatePlacedResource](../interfaces/id3d12device/methods/id3d12device_createplacedresource_public.md)
</li>
<li>
[ID3D12Device::CreateReservedResource](../interfaces/id3d12device/methods/id3d12device_createreservedresource_public.md)
</li>
</ul>

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_CLEAR_VALUE](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-clear-value)



[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

