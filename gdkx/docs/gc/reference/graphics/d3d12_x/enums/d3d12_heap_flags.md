---
author: sdgmiller
title: "D3D12_HEAP_FLAGS (Xbox One family)"
description: "Specifies heap options, such as whether the heap can contain textures, and whether resources are shared across adapters."
kindex: D3D12_HEAP_FLAGS
ms.author: mattbron
ms.topic: reference
edited: 07/25/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_HEAP_FLAGS (Xbox One family)  

Specifies heap options, such as whether the heap can contain textures, and whether resources are shared across adapters.  

## Syntax  
  
```cpp
typedef enum D3D12_HEAP_FLAGS
{  
    D3D12_HEAP_FLAG_NONE = 0x0,  
    D3D12_HEAP_FLAG_SHARED = 0x1,  
    D3D12XBOX_HEAP_FLAG_ALLOW_INDIRECT_BUFFERS = 0x2,  
    D3D12_HEAP_FLAG_DENY_BUFFERS = 0x4,  
    D3D12_HEAP_FLAG_ALLOW_DISPLAY = 0x8,  
    D3D12_HEAP_FLAG_SHARED_CROSS_ADAPTER = 0x20,  
    D3D12_HEAP_FLAG_DENY_RT_DS_TEXTURES = 0x40,  
    D3D12_HEAP_FLAG_DENY_NON_RT_DS_TEXTURES = 0x80,  
    D3D12_HEAP_FLAG_HARDWARE_PROTECTED = 0x100,  
    D3D12_HEAP_FLAG_ALLOW_WRITE_WATCH = 0x200,  
    D3D12_HEAP_FLAG_ALLOW_ALL_BUFFERS_AND_TEXTURES = 0x0,  
    D3D12_HEAP_FLAG_ALLOW_ONLY_BUFFERS = 0xC0,  
    D3D12_HEAP_FLAG_ALLOW_ONLY_NON_RT_DS_TEXTURES = 0x44,  
    D3D12_HEAP_FLAG_ALLOW_ONLY_RT_DS_TEXTURES = 0x84,  
} D3D12_HEAP_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_HEAP_FLAG_NONE | No options are specified. |  
| D3D12_HEAP_FLAG_SHARED | The heap is shared. For more information, see [Shared Heaps](https://learn.microsoft.com/windows/desktop/direct3d12/shared-heaps). |  
| D3D12XBOX_HEAP_FLAG_ALLOW_INDIRECT_BUFFERS | The heap is allowed to store indirect buffers. |  
| D3D12_HEAP_FLAG_DENY_BUFFERS | The heap isn't allowed to contain buffers. |  
| D3D12_HEAP_FLAG_ALLOW_DISPLAY | The heap is allowed to contain swap-chain surfaces. |  
| D3D12_HEAP_FLAG_SHARED_CROSS_ADAPTER | The heap is allowed to share resources across adapters. For more information, see [Shared Heaps](https://learn.microsoft.com/windows/desktop/direct3d12/shared-heaps). |  
| D3D12_HEAP_FLAG_DENY_RT_DS_TEXTURES | The heap is not allowed to store Render Target (RT) or Depth-Stencil (DS) textures. |  
| D3D12_HEAP_FLAG_DENY_NON_RT_DS_TEXTURES | The heap is not allowed to contain resources with **D3D12_RESOURCE_DIMENSION_TEXTURE1D**, **D3D12_RESOURCE_DIMENSION_TEXTURE2D**, or **D3D12_RESOURCE_DIMENSION_TEXTURE3D** unless either **D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET** or **D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL** is present. For more information, see [D3D12_RESOURCE_DIMENSION](https://learn.microsoft.com/windows/desktop/api/d3d12/ne-d3d12-d3d12_resource_dimension) and [D3D12_RESOURCE_FLAGS](https://learn.microsoft.com/windows/desktop/api/d3d12/ne-d3d12-d3d12_resource_flags). |  
| D3D12_HEAP_FLAG_HARDWARE_PROTECTED | Unsupported. Do not use. |  
| D3D12_HEAP_FLAG_ALLOW_WRITE_WATCH | The heap supports the **MEM_WRITE_WATCH** functionality, which causes the system to track the pages that are written to in the committed memory region. This flag can't be combined with the **D3D12_HEAP_TYPE_DEFAULT** or **D3D12_CPU_PAGE_PROPERTY_UNKNOWN** flag. Titles are discouraged from using this flag, because it prevents tools from using the **MEM_WRITE_WATCH** functionality. |  
| D3D12_HEAP_FLAG_ALLOW_ALL_BUFFERS_AND_TEXTURES | The heap is allowed to store all types of buffers and textures. This is an alias; for more information, see "Aliases" in the Remarks section of [D3D12_HEAP_FLAGS](https://msdn.microsoft.com/library/windows/desktop/dn986730(v=vs.85).aspx). |  
| D3D12_HEAP_FLAG_ALLOW_ONLY_BUFFERS | The heap is allowed to store only buffers. This is an alias; for more information, see "Aliases" in the Remarks section of [D3D12_HEAP_FLAGS](https://msdn.microsoft.com/library/windows/desktop/dn986730(v=vs.85).aspx). |  
| D3D12_HEAP_FLAG_ALLOW_ONLY_NON_RT_DS_TEXTURES | The heap is allowed to store only non-RT and non-DS textures. This is an alias; for more information, see "Aliases" in the Remarks section of [D3D12_HEAP_FLAGS](https://msdn.microsoft.com/library/windows/desktop/dn986730(v=vs.85).aspx). |  
| D3D12_HEAP_FLAG_ALLOW_ONLY_RT_DS_TEXTURES | The heap is allowed to store only RT and/or DS textures. This is an alias; for more information, see "Aliases" in the Remarks section of [D3D12_HEAP_FLAGS](https://msdn.microsoft.com/library/windows/desktop/dn986730(v=vs.85).aspx). |  
  
## Remarks  
  
The Microsoft Game Development Kit (GDK) for Xbox One defines the **D3D12XBOX_HEAP_FLAG_ALLOW_INDIRECT_BUFFERS** extension member in this enumeration. For the non-Xbox&ndash;specific version of this enumeration, see [D3D12_HEAP_FLAGS](https://learn.microsoft.com/windows/desktop/api/d3d12/ne-d3d12-d3d12_heap_flags).

For more information on heap flags, see the Remarks section of **D3D12_HEAP_FLAGS**.

## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
[Shared Heaps](https://learn.microsoft.com/windows/desktop/direct3d12/shared-heaps)  
[D3D12_HEAP_TYPE](https://learn.microsoft.com/windows/desktop/api/d3d12/ne-d3d12-d3d12_heap_type)

