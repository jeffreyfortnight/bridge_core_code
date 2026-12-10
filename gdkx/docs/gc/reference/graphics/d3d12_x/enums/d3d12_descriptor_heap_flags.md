---
author: sdgmiller
title: "D3D12_DESCRIPTOR_HEAP_FLAGS (Xbox One family)"
description: "Specifies the options for a descriptor heap."
kindex: D3D12_DESCRIPTOR_HEAP_FLAGS
ms.author: mattbron
ms.topic: reference
edited: 07/25/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_DESCRIPTOR_HEAP_FLAGS (Xbox One family)  

Specifies the options for a descriptor heap.  

## Syntax  
  
```cpp
typedef enum D3D12_DESCRIPTOR_HEAP_FLAGS
{  
    D3D12_DESCRIPTOR_HEAP_FLAG_NONE = 0x0,  
    D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE = 0x1  
} D3D12_DESCRIPTOR_HEAP_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_DESCRIPTOR_HEAP_FLAG_NONE | The default usage of a heap. |  
| D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE | Specifies that the descriptor heap is to indicate that it's bound on a command list for reference by shaders. |  
  
## Remarks  
  
[Descriptor heaps](https://learn.microsoft.com/windows/desktop/direct3d12/descriptor-heaps) created without the **D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE** flag give applications the option to stage descriptors in CPU memory before copying them to a shader-visible descriptor heap. Titles can also create descriptors directly in shader-visible descriptor heaps, with no requirement to stage the descriptors in the CPU memory.

This flag is applicable only to CBV, SRV, UAV, and samplers. It's not applicable to other descriptor heap types, because shaders don't reference the other types directly.

The [D3D12_DESCRIPTOR_HEAP_DESC](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_descriptor_heap_desc) structure uses this enumeration.

## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  

