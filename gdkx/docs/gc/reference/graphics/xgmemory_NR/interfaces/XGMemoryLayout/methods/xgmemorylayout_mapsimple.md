---
author: sdgmiller
title: "MapSimple (Xbox One family)"
description: "Maps pages by using a simple arrangement of ESRAM pages, followed by system memory pages."
ms.assetid: M:Windows.Xbox.NativeReference.XGMemoryLayout.MapSimple(XGMemoryLayoutMapping@,UINT32,UINT32)
kindex:
- MapSimple method
- XGMemoryLayout--MapSimple method
ms.author: mattlee
ms.topic: reference
edited: 07/09/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGMemoryLayout::MapSimple method (Xbox One family)  
Maps pages by using a simple arrangement of ESRAM pages, followed by system memory pages. 
<a id="syntaxSection"></a>

   

## Syntax  
   
```cpp
HRESULT MapSimple(
         XGMemoryLayoutMapping *pMapping,
         UINT32 PageCount,
         UINT32 EsramPageCount
)  
```
 
<a id="ID4EG"></a>

   

### Parameters  
  
*pMapping* &nbsp;&nbsp;\_Inout\_  
Type: XGMemoryLayoutMapping *

[in, out] The updated mapping result as a pointer to an [XGMemoryLayoutMapping](../../../structs/xgmemorylayoutmapping.md) structure. 
  
  
*PageCount* &nbsp;&nbsp;  
Type: UINT32 

The total number of pages, including system pages and ESRAM pages.    
  
If *PageCount* is XG_ALL_REMAINING_PAGES, then [XGMemoryLayout::GetPageCountRemaining](./xgmemorylayout_getpagecountremaining.md) is substituted as *PageCount*.   
 
  
  
*EsramPageCount*  
Type: UINT32 

The number of ESRAM pages.    
  
If *EsramPageCount* is XG_ALL_REMAINING_PAGES, then [XGMemoryLayout::GetFreeEsramPageCount](./xgmemorylayout_getfreeesrampagecount.md) is substituted as  *EsramPageCount*.   
 

<a id="ID4EP"></a>

   

### Return value  
Type: HRESULT 

S_OK, E_INVALIDARG, or E_OUTOFMEMORY.  
<a id="remarks"></a>

   

## Remarks  
   
  
This method maps pages by using a simple arrangement of *EsramPageCount* ESRAM pages, followed by (*PageCount* - *EsramPageCount*) system memory pages.   
  
<a id="requirements"></a>

   

## Requirements  
  
**Header:** xgmemory.h
 
<a id="ID4E1C"></a>

   
  
**Supported platforms:** Xbox One family  
  
## See also  
[XGMemoryLayout](./xgmemorylayout_getpagecountremaining.md)

  

