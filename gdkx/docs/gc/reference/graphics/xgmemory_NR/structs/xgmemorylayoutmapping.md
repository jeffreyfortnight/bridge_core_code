---
author: sdgmiller
title: "XGMemoryLayoutMapping (Xbox One family)"
description: "Represents a single mapping within a memory layout."
ms.assetid: T:Windows.Xbox.NativeReference.XGMemoryLayoutMapping
kindex: XGMemoryLayoutMapping structure
ms.author: mattlee
ms.topic: reference
edited: 07/09/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGMemoryLayoutMapping structure (Xbox One family)  
Represents a single mapping within a memory layout. 
<a id="syntaxSection"></a>

   

## Syntax  
```cpp
typedef struct XGMemoryLayoutMapping {  
    UINT32 StartPageIndex;
    UINT32 PageCount;
    XG_GPU_VIRTUAL_ADDRESS MappingBaseAddress;
    UINT32 EsramPageCount;
} XGMemoryLayoutMapping  
```

<a id="ID4EG"></a>

   

### Members  
  
*StartPageIndex*  
Type: UINT32  

The starting 64KB page index of this mapping's virtual address range within the layout. 
  
  
*PageCount*  
Type: UINT32  

The number of 64KB pages in the virtual address range of this mapping. 
  
  
*MappingBaseAddress*  
Type: XG_GPU_VIRTUAL_ADDRESS  

The base virtual address of the mapping, as an XG_GPU_VIRTUAL_ADDRESS. 
  
  
*EsramPageCount*  
Type: UINT32  

The number of ESRAM pages that have been mapped to this mapping. 
 
<a id="remarks"></a>

   

## Remarks  
   
  
This structure is used by the following methods:   
   
   *  [XGMemoryLayout::CopyMapping](../interfaces/XGMemoryLayout/methods/xgmemorylayout_copymapping.md)  
   *  [XGMemoryLayout::CreateMapping](../interfaces/XGMemoryLayout/methods/xgmemorylayout_createmapping.md)  
   *  [XGMemoryLayout::GetEsramPageRanges](../interfaces/XGMemoryLayout/methods/xgmemorylayout_getesrampageranges.md)  
   *  [XGMemoryLayout::MapFromPattern](../interfaces/XGMemoryLayout/methods/xgmemorylayout_mapfrompattern.md)  
   *  [XGMemoryLayout::MapPagePriorityArray](../interfaces/XGMemoryLayout/methods/xgmemorylayout_mappagepriorityarray.md)  
   *  [XGMemoryLayout::MapRunLengthArray](../interfaces/XGMemoryLayout/methods/xgmemorylayout_maprunlengtharray.md)  
   *  [XGMemoryLayout::MapSimple](../interfaces/XGMemoryLayout/methods/xgmemorylayout_mapsimple.md)  
   *  [XGMemoryLayout::RelinquishMapping](../interfaces/XGMemoryLayout/methods/xgmemorylayout_relinquishmapping.md)  

  
<a id="requirements"></a>

   

## Requirements  
  
**Header:** xgmemory.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[xgmemory](../gc\reference\graphics\xgmemory_NR/xgmemory_members.md)  

