---
author: sdgmiller
title: "D3D12_BUFFER_SRV"
description: "Describes the elements in a buffer resource to use in a shader-resource view."
kindex: D3D12_BUFFER_SRV
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8fd507f303384cc8cc9c934824eb5813130ed609
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_buffer_srv.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_BUFFER_SRV


Describes the elements in a buffer resource to use in a shader-resource view.



## Syntax

```cpp
typedef struct D3D12_BUFFER_SRV
{
    UINT64 FirstElement;
    UINT NumElements;
    UINT StructureByteStride;
    D3D12_BUFFER_SRV_FLAGS Flags;
} D3D12_BUFFER_SRV
```

### Members
*FirstElement*  
Type: UINT64

The index of the first element to be accessed by the view.


*NumElements*  
Type: UINT

The number of elements in the resource.


*StructureByteStride*  
Type: UINT

The size of each element in the buffer structure (in bytes) when the buffer represents a structured buffer.


*Flags*  
Type: D3D12_BUFFER_SRV_FLAGS

A [D3D12_BUFFER_SRV_FLAGS](../../d3d12_xs/enums/d3d12_buffer_srv_flags_xs.md)-typed value that identifies view options for the buffer. Currently, the only option is to identify a raw view of the buffer. For more info about raw viewing of buffers, see [Raw Views of Buffers](https://learn.microsoft.com/windows/desktop/direct3d11/overviews-direct3d-11-resources-intro).


## Remarks

This structure is used by [D3D12_SHADER_RESOURCE_VIEW_DESC](./d3d12_shader_resource_view_desc_public.md) to create a view of a buffer.

If the value of *StructureByteStride* is not 0, then a view of a structured buffer is created, and then the *D3D12_SHADER_RESOURCE_VIEW_DESC::Format* field must be **DXGI_FORMAT_UNKNOWN**. If *StructureByteStride* is 0, then a typed view of a buffer is created, and then a format must be supplied. The specified format for the typed view must be supported by the hardware.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

