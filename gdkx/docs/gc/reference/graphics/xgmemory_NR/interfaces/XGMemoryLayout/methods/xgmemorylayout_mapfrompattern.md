---
author: sdgmiller
title: "MapFromPattern (Xbox One family)"
description: "Maps pages by using a predefined pattern passed as a byte array."
ms.assetid: M:Windows.Xbox.NativeReference.XGMemoryLayout.MapFromPattern(XGMemoryLayoutMapping@,UINT32,BYTE,SIZE_T,UINT32)
kindex:
- MapFromPattern method
- XGMemoryLayout--MapFromPattern method
ms.author: mattlee
ms.topic: reference
edited: 07/09/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGMemoryLayout::MapFromPattern method (Xbox One family)  
Maps pages by using a predefined pattern passed as a byte array. 
<a id="syntaxSection"></a>

   

## Syntax  
   
```cpp
HRESULT MapFromPattern(
         XGMemoryLayoutMapping *pMapping,
         UINT32 PageCount,
         const BYTE *pPattern,
         SIZE_T PatternSizeBytes,
         UINT32 MaxEsramPageCount
)  
```
 
<a id="ID4EG"></a>

   

### Parameters  
  
*pMapping* &nbsp;&nbsp;\_Inout\_  
Type: XGMemoryLayoutMapping *

The updated mapping result as a pointer to an [XGMemoryLayoutMapping](../../../structs/xgmemorylayoutmapping.md) structure. 
  
  
*PageCount* &nbsp;&nbsp;  
Type: UINT32  

The number of pages to create this mapping with, including ESRAM pages and system pages. This count will adjust the pattern in length and/or ESRAM usage. If the pattern is not large enough to span the entire mapping, then system pages will be used to pad to the end of the mapping.    
  
If *PageCount* is XG_ALL_REMAINING_PAGES, then [XGMemoryLayout::GetPageCountRemaining](./xgmemorylayout_getpagecountremaining.md) is substituted as the *PageCount*.   
 
  
*pPattern* &nbsp;&nbsp;\_In\_reads\_(PatternSizeBytes)  
Type: BYTE*  

The predefined pattern, as a byte array. 
  
  
*PatternSizeBytes* &nbsp;&nbsp;  
Type: SIZE_T  

The size of the predefined pattern. 
  
  
*MaxEsramPageCount* &nbsp;&nbsp;  
Type: UINT32  

The maximum number of ESRAM pages with which the mapping is to be created. This count will adjust the pattern in length and/or ESRAM usage. If the pattern is not large enough to span the entire mapping, then system pages will be used to pad to the end of the mapping.    
  
If *MaxEsramPageCount* is XG_ALL_REMAINING_PAGES, then [XGMemoryLayout::GetFreeEsramPageCount](./xgmemorylayout_getfreeesrampagecount.md) is substituted as the *MaxEsramPageCount*.   
 

<a id="ID4EP"></a>

   

### Return value  
Type: HRESULT 

S_OK, E_INVALIDARG, or E_OUTOFMEMORY.
<a id="remarks"></a>

   

## Remarks  
   
  
The mapping is created with a specific page count and max ESRAM page count. These counts will adjust the pattern in length and/or ESRAM usage. If the pattern is not large enough to span the entire mapping, then system pages will be used to pad to the end of the mapping.   
  
<a id="requirements"></a>

   

## Requirements  
  
**Header:** xgmemory.h
 
<a id="ID4E5C"></a>

   
  
**Supported platforms:** Xbox One family  
  
## See also  
[XGMemoryLayout](./xgmemorylayout_getpagecountremaining.md)

  

