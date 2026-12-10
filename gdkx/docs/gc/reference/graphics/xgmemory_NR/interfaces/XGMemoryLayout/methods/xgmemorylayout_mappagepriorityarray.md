---
author: sdgmiller
title: "MapPagePriorityArray (Xbox One family)"
description: "Maps pages by using a page priority array."
ms.assetid: M:Windows.Xbox.NativeReference.XGMemoryLayout.MapPagePriorityArray(XGMemoryLayoutMapping@,UINT32,UINT32,UINT32,UINT32)
kindex:
- MapPagePriorityArray method
- XGMemoryLayout--MapPagePriorityArray method
ms.author: mattlee
ms.topic: reference
edited: 07/09/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGMemoryLayout::MapPagePriorityArray method (Xbox One family)  
Maps pages by using a page priority array. 
<a id="syntaxSection"></a>

   

## Syntax  
   
```cpp
HRESULT MapPagePriorityArray(
         XGMemoryLayoutMapping *pMapping,
         const UINT32 *pPagePriorityValues,
         UINT32 PagePriorityCount,
         UINT32 PageCount,
         UINT32 MaxEsramPageCount
)  
```
 
<a id="ID4EG"></a>

   

### Parameters  
  
*pMapping* &nbsp;&nbsp;\_Inout\_  
Type: XGMemoryLayoutMapping *

[in, out] The updated mapping result as a pointer to an [XGMemoryLayoutMapping](../../../structs/xgmemorylayoutmapping.md) structure. 
  
  
*pPagePriorityValues* &nbsp;&nbsp;\_In\_reads\_(PagePriorityCount)  
Type: UINT32*  

[in] The priority values in the page priority array. 
  
  
*PagePriorityCount* &nbsp;&nbsp;  
Type: UINT32  

The number of page priority entries. 
  
  
*PageCount* &nbsp;&nbsp;  
Type: UINT32  

The total number of pages in the page priority array, including system pages and ESRAM pages. This count will adjust the mapping in length and/or ESRAM usage. If the page priority value array is not large enough to span the entire mapping, then system pages will be used to pad to the end of the mapping.    
  
If *PageCount* is XG_ALL_REMAINING_PAGES, then [XGMemoryLayout::GetPageCountRemaining](./xgmemorylayout_getpagecountremaining.md) is substituted as the value of *PageCount*.   
 
  
  
*MaxEsramPageCount*  
Type: UINT32 

The maximum number of ESRAM pages in the page priority array. This count will adjust the mapping in length and/or ESRAM usage. If the page priority value array is not large enough to span the entire mapping, then system pages will be used to pad to the end of the mapping.    
  
If *MaxEsramPageCount* is XG_ALL_REMAINING_PAGES, then [XGMemoryLayout::GetFreeEsramPageCount](./xgmemorylayout_getfreeesrampagecount.md) is substituted as the value of *MaxEsramPageCount*.   
 

<a id="ID4EP"></a>

   

### Return value  
Type: HRESULT 

S_OK, E_INVALIDARG, or E_OUTOFMEMORY.  
<a id="remarks"></a>

   

## Remarks  
   
  
This method maps pages by using a page priority array. Each value in the page priority array corresponds to one page, arranged according to the virtual address.   
   
  
Values are user-defined, with larger values indicating higher priority.   
   
  
Before the mapping is applied, the maximum ESRAM page count is translated into a minimum priority value. Any of the array's priority values greater than or equal to the minimum priority value are mapped by using ESRAM pages. Translation from a maximum ESRAM page count to a minimum priority value is an O(*n* log *n*) operation on the mapping page count.   
   
  
The mapping is created with the specified page count and maximum ESRAM page count. These counts will adjust the mapping in length and/or ESRAM usage. If the page priority value array is not large enough to span the entire mapping, then system pages will be used to pad to the end of the mapping.   
  
<a id="requirements"></a>

   

## Requirements  
  
**Header:** xgmemory.h
 
<a id="ID4EMD"></a>

   
  
**Supported platforms:** Xbox One family  
  
## See also  
[XGMemoryLayout](./xgmemorylayout_getpagecountremaining.md)

  

