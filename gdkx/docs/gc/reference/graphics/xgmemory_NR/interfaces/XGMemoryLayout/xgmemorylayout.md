---
author: sdgmiller
title: "XGMemoryLayout class (Interface contents) (Xbox One family)"
description: "Represents a single layout of a virtual address range, mapped to ESRAM and/or system memory pages stored within the XGMemoryLayoutEngine."
ms.assetid: T:Windows.Xbox.NativeReference.XGMemoryLayout
kindex: XGMemoryLayout class, about
ms.author: mattlee
ms.topic: conceptual
edited: 07/09/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGMemoryLayout class (Xbox One family)  
Represents a single layout of a virtual address range, mapped to ESRAM and/or system memory pages stored within [XGMemoryLayoutEngine](../XGMemoryLayoutEngine/xgmemorylayoutengine.md). 
<a id="syntaxSection"></a>

   

## Syntax  
   
```cpp
class XGMemoryLayout : public XGRefCount  
```

  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [CopyMapping](./methods/xgmemorylayout_copymapping.md) | Copies a source mapping into a destination mapping. Gives the option to replace ESRAM page mappings in the source mapping with the newly allocated system memory pages in the destination mapping. |  
| [CreateMapping](./methods/xgmemorylayout_createmapping.md) | Creates a new mapping with the specified name. |  
| [EnsureMappingSize](./methods/xgmemorylayout_ensuremappingsize.md) | Checks whether the layout has virtual address space remaining for a mapping of the specified size, in pages. |  
| [GetBaseAddress](./methods/xgmemorylayout_getbaseaddress.md) | Returns, as a **void** pointer, the base GPU virtual address of this layout. |  
| [GetCurrentAddress](./methods/xgmemorylayout_getcurrentaddress.md) | Returns, as a void pointer, the current virtual address of this layout while it's constructed. |  
| [GetCurrentPageOffset](./methods/xgmemorylayout_getcurrentpageoffset.md) | Returns the current page offset of this layout while it's constructed. |  
| [GetEsramPageRanges](./methods/xgmemorylayout_getesrampageranges.md) | Returns a set of page ranges within the mapping that are mapped to ESRAM pages. |  
| [GetFreeEsramPageCount](./methods/xgmemorylayout_getfreeesrampagecount.md) | Returns the number of free ESRAM pages remaining. |  
| [GetFreeSystemPageCount](./methods/xgmemorylayout_getfreesystempagecount.md) | Returns the number of free system memory pages remaining. |  
| [GetGpuBaseAddress](./methods/xgmemorylayout_getgpubaseaddress.md) | Returns, as an XG_GPU_VIRTUAL_ADDRESS (a UINT64), the base GPU virtual address of this layout. |  
| [GetGpuCurrentAddress](./methods/xgmemorylayout_getgpucurrentaddress.md) | Returns, as an XG_GPU_VIRTUAL_ADDRESS (a UINT64), the current virtual address of this layout while it's constructed. |  
| [GetMaxUsedEsramPageCount](./methods/xgmemorylayout_getmaxusedesrampagecount.md) | Returns the max number of ESRAM pages in use in this layout at the same time. |  
| [GetMaxUsedSystemPageCount](./methods/xgmemorylayout_getmaxusedsystempagecount.md) | Returns the maximum number of system memory pages in use in this layout at the same time. |  
| [GetPageCount](./methods/xgmemorylayout_getpagecount.md) | Returns the number of pages in the layout. |  
| [GetPageCountRemaining](./methods/xgmemorylayout_getpagecountremaining.md) | Returns the number of unmapped pages remaining in this layout. |  
| [GetPageSizeBytes](./methods/xgmemorylayout_getpagesizebytes.md) | Returns the size, in bytes, of one page in this layout. |  
| [IsValid](./methods/xgmemorylayout_isvalid.md) | Returns true if the current layout is valid. |  
| [MapFromPattern](./methods/xgmemorylayout_mapfrompattern.md) | Maps pages by using a predefined pattern passed as a byte array. |  
| [MapPagePriorityArray](./methods/xgmemorylayout_mappagepriorityarray.md) | Maps pages by using a page priority array. |  
| [MapRunLengthArray](./methods/xgmemorylayout_maprunlengtharray.md) | Maps pages by using a run-length array of tokens. |  
| [MapSimple](./methods/xgmemorylayout_mapsimple.md) | Maps pages by using a simple arrangement of ESRAM pages, followed by system memory pages. |  
| [RelinquishMapping](./methods/xgmemorylayout_relinquishmapping.md) | Relinquishes a previously defined mapping and places its ESRAM and system pages back on the free lists. |  
| [XGMemoryLayout::Reset](./methods/xgmemorylayout_reset.md) | Resets the layout, decommits all pages from the virtual address range, returns all ESRAM and system memory pages to the free lists, and invalidates all mappings made upon this layout. |  

  
<a id="requirements"></a>

   

## Requirements  
  
**Header:** xgmemory.h  
  
**Supported platforms:** Xbox One family  
  
## See also  
[xgmemory](../gc\reference\graphics\xgmemory_NR/xgmemory_members.md)  


   


