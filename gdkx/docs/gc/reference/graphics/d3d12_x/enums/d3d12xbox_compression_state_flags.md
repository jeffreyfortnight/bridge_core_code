---
author: sdgmiller
title: "D3D12XBOX_COMPRESSION_STATE_FLAGS (Xbox One family)"
description: "Enable or disable color compression on render target resources, and depth and/or stencil on depth target resources."
kindex: D3D12XBOX_COMPRESSION_STATE_FLAGS
ms.author: mattbron
ms.topic: reference
edited: 07/25/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_COMPRESSION_STATE_FLAGS (Xbox One family)  
  
Enable or disable color compression on render target resources, and depth and/or stencil on depth target resources.  
  
## Syntax
  
```cpp
typedef enum D3D12XBOX_COMPRESSION_STATE_FLAGS  : UINT  
{  
    D3D12XBOX_COMPRESSION_STATE_FLAG_NONE = 0x0,  
    D3D12XBOX_COMPRESSION_STATE_FLAG_ENABLE_COLOR = 0x1,  
    D3D12XBOX_COMPRESSION_STATE_FLAG_ENABLE_DEPTH = 0x1,  
    D3D12XBOX_COMPRESSION_STATE_FLAG_ENABLE_STENCIL = 0x2,  
    D3D12XBOX_COMPRESSION_STATE_FLAG_ENABLE_DEPTH_STENCIL = ( D3D12XBOX_COMPRESSION_STATE_FLAG_ENABLE_DEPTH | D3D12XBOX_COMPRESSION_STATE_FLAG_ENABLE_STENCIL ),  
} D3D12XBOX_COMPRESSION_STATE_FLAGS  
```  
  
## Constants
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_COMPRESSION_STATE_FLAG_NONE | No flags are set. |  
| D3D12XBOX_COMPRESSION_STATE_FLAG_ENABLE_COLOR | Enables compression of the color buffer. Also enables the indirect clear color and scattered color FMask. |  
| D3D12XBOX_COMPRESSION_STATE_FLAG_ENABLE_DEPTH | Enables compression of the depth buffer. |  
| D3D12XBOX_COMPRESSION_STATE_FLAG_ENABLE_STENCIL | Enables compression of the stencil buffer. |  
| D3D12XBOX_COMPRESSION_STATE_FLAG_ENABLE_DEPTH_STENCIL | Enables compression of the depth buffer as well as of the stencil buffer. |  
  
## Remarks
  
`D3D12XBOX_COMPRESSION_STATE_FLAGS` are used to enable or disable color compression on render target resources, and depth and/or stencil on depth target resources. If the `ENABLE` flag is included, the resource is updated to reflect that it is in a compressed state. If it is not included, the resource is updated to reflect that it is in an uncompressed state.
  
The enum is used in conjunction with the `SetResourceCompressionStateX` API to allow developers to manually control the resource compression state (as recognized by the D3D runtime) when explicitly applying compression and/or decompression to the resource data.
  
This structure is used as a parameter to the [ID3D12GraphicsCommandList.SetResourceCompressionStateX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_setresourcecompressionstatex.md) member function.  
For more information about DCC compression level, see [D3D12XBOX_DCC_COMPRESSION_LEVEL](./d3d12xbox_dcc_compression_level_xs.md).  
  
## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also  
  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  


