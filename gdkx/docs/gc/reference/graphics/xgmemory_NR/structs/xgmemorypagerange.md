---
author: sdgmiller
title: "XGMemoryPageRange (Xbox One family)"
description: "Represents a range of 64KB pages in the virtual address space of a layout."
ms.assetid: T:Windows.Xbox.NativeReference.XGMemoryPageRange
kindex: XGMemoryPageRange structure
ms.author: mattlee
ms.topic: reference
edited: 07/09/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGMemoryPageRange structure (Xbox One family)  
Represents a range of 64KB pages in the virtual address space of a layout. 
<a id="syntaxSection"></a>

   

## Syntax  
```cpp
typedef struct XGMemoryPageRange {  
    UINT32 StartIndex;
    UINT32 PageCount;
} XGMemoryPageRange  
```

<a id="ID4EG"></a>

   

### Members  
  
*StartIndex*  
Type: UINT32  

The starting 64KB page index of the virtual address range within the layout. 
  
  
*PageCount*  
Type: UINT32  

The number of 64KB pages in the virtual address range. 
 
<a id="remarks"></a>

   

## Remarks  
   
  
This structure is used by the [XGMemoryLayout::GetEsramPageRanges](../interfaces/XGMemoryLayout/methods/xgmemorylayout_getesrampageranges.md) method.   
  
<a id="requirements"></a>

   

## Requirements  
  
**Header:** xgmemory.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[xgmemory](../gc\reference\graphics\xgmemory_NR/xgmemory_members.md)  

