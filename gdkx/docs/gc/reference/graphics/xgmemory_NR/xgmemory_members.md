---
author: sdgmiller
title: "XGMemory reference (API contents) (Xbox One family)"
description: "The XGMemory helper library manages dynamic mappings for resource memory. It supports mixed ESRAM and system memory layouts for render targets. This allows to flexibly allocate and reuse a fixed set of ESRAM and system memory pages across one or more layouts."
ms.assetid: 69d54955-02ed-c74d-3328-6d7bbc648e95
kindex:
- XGMemory reference
- ESRAM reference (XGMemory.h)
- XGMemory.h (ESRAM)
ms.author: mattlee
ms.topic: conceptual
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGMemory reference (Xbox One family)  
   
  
XGMemory is a helper library that manages dynamic mappings for resource memory: in particular, mixed ESRAM and system memory layouts for render targets. XGMemory is used to flexibly allocate and reuse a fixed set of ESRAM and system memory pages across one or more layouts. Each layout is a unique virtual address range where multiple resources can be placed for rendering.   
   
  
The Xbox Graphics Memory (XGMemory) API provides ESRAM support and is declared in the XGMemory.h header file. The full implementation can be found in that header and the corresponding xgmemory.inl file in the same directory. There's no .lib file; everything in the XGMemory API is defined in xgmemory.inl.   

> Please note that this section might not be up to date with the Microsoft Game Development Kit (GDK) and will be updated in a future release. D3D11 is not supported in the Microsoft Game Development Kit (GDK).
   
  
## Interfaces  
  
| Interface | Description |  
| --- | --- |  
| [XGFreeList](./interfaces/XGFreeList/xgfreelist.md) | Don't use; internal use only. |  
| [XGMemoryLayout](./interfaces/XGMemoryLayout/xgmemorylayout.md) | Represents a single layout of a virtual address range, mapped to ESRAM and/or system memory pages stored within the XGMemoryLayoutEngine. |  
| [XGMemoryLayoutEngine](./interfaces/XGMemoryLayoutEngine/xgmemorylayoutengine.md) | The memory layout engine for ESRAM and system pages. |  
| [XGRefCount](./interfaces/XGRefCount/xgrefcount.md) | Don't use; internal use only. |  
  
## Structures  
  
| Structure | Description |  
| --- | --- |  
| [XGMemoryLayoutMapping](./structs/xgmemorylayoutmapping.md) | Represents a single mapping within a memory layout. |  
| [XGMemoryPageRange](./structs/xgmemorypagerange.md) | Represents a range of 64KB pages in the virtual address space of a layout. |  
  
## Enumerations  
  
| Enumeration | Description |  
| --- | --- |  
| [XG_COPY_MAPPING_FLAGS](./enums/xg_copy_mapping_flags.md) | Flags for controlling **XGMemoryLayout::CopyMapping**, such as whether to replace the mapping of ESRAM pages and of system memory pages. |  
| [XG_LAYOUT_PATTERN_TYPE](./enums/xg_layout_pattern_type.md) | The layout pattern type ID, when receiving an encoded pattern from PIX data. |  
| [XG_RELINQUISH_MAPPING_FLAGS](./enums/xg_relinquish_mapping_flags.md) | Flags for controlling [XGMemoryLayoutEngine::RelinquishMapping](./interfaces/XGMemoryLayout/methods/xgmemorylayout_relinquishmapping.md), such as whether to preserve the mapping of ESRAM pages and of system memory pages. |  

   

## See also  
  
