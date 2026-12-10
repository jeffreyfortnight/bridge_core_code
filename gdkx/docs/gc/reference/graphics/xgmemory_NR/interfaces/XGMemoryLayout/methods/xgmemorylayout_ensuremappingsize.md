---
author: sdgmiller
title: "EnsureMappingSize (Xbox One family)"
description: "Checks whether the layout has virtual address space remaining for a mapping of the specified size, in pages."
ms.assetid: M:Windows.Xbox.NativeReference.XGMemoryLayout.EnsureMappingSize(UINT32)
kindex:
- EnsureMappingSize method
- XGMemoryLayout--EnsureMappingSize method
ms.author: mattlee
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGMemoryLayout::EnsureMappingSize method (Xbox One family)  
Checks whether the layout has virtual address space remaining for a mapping of the specified size, in pages. 
<a id="syntaxSection"></a>

   

## Syntax  
   
```cpp
bool EnsureMappingSize(
         UINT32 PageCount
)  
```
 
<a id="ID4EG"></a>

   

### Parameters  
  
*PageCount*  
Type: UINT32 

The number of pages to be tested for availability. 

<a id="ID4EP"></a>

   

### Return value  
Type: bool 

**true** if the layout has virtual address space remaining for a mapping of the specified size, in pages; **false** otherwise.  
<a id="remarks"></a>

   

## Remarks  
   
  
This method returns **true** if the number of pages specified in *PageCount* added to the value of [XGMemoryLayout::GetCurrentPageOffset](../gc\reference\graphics\xgmemory_NR\interfaces\XGMemoryLayout/xgmemorylayout.md) is less than or equal to the total number of memory pages for the memory layout, returned by the [XGMemoryLayout::GetPageCount](./xgmemorylayout_getpagecountremaining.md) method.   
  
This method differs from [XGMemoryLayout::GetPageCountRemaining](./xgmemorylayout_getpagecountremaining.md) in that `GetPageCountRemaining` returns the number of unmapped pages remaining in the layout rather than a boolean value.   
  
The `EnsureMappingSize` method can be used more directly to validate arguments.   
  
<a id="requirements"></a>

   

## Requirements  
  
**Header:** xgmemory.h
 
<a id="ID4ECB"></a>

   
  
**Supported platforms:** Xbox One family  
  
## See also  
[XGMemoryLayout](./xgmemorylayout_getpagecountremaining.md)


