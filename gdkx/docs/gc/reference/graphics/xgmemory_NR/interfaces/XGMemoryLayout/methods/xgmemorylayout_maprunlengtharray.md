---
author: sdgmiller
title: "MapRunLengthArray (Xbox One family)"
description: "Maps pages by using a run-length array of tokens."
ms.assetid: M:Windows.Xbox.NativeReference.XGMemoryLayout.MapRunLengthArray(XGMemoryLayoutMapping@,USHORT,UINT32,UINT32,UINT32)
kindex:
- MapRunLengthArray method
- XGMemoryLayout--MapRunLengthArray method
ms.author: mattlee
ms.topic: reference
edited: 07/09/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGMemoryLayout::MapRunLengthArray method (Xbox One family)  
Maps pages by using a run-length array of tokens. 
<a id="syntaxSection"></a>

   

## Syntax  
   
```cpp
HRESULT MapRunLengthArray(
         XGMemoryLayoutMapping *pMapping,
         const USHORT *pTokens,
         UINT32 TokenCount,
         UINT32 PageCount,
         UINT32 MaxEsramPageCount
)  
```
 
<a id="ID4EG"></a>

   

### Parameters  
  
*pMapping* &nbsp;&nbsp;\_Inout\_  
Type: XGMemoryLayoutMapping *

The updated mapping result as a pointer to an [XGMemoryLayoutMapping](../../../structs/xgmemorylayoutmapping.md) structure. 
  
  
*pTokens* &nbsp;&nbsp;\_In\_reads\_(TokenCount)  
Type: USHORT*  

The run-length array of tokens. 
  
  
*TokenCount* &nbsp;&nbsp;  
Type: UINT32  

The number of tokens in the run-length array of tokens. Each token represents a block of ESRAM or system pages. 
  
  
*PageCount* &nbsp;&nbsp;  
Type: UINT32  

The total number of pages in the run-length array of tokens, including system pages and ESRAM pages. This count will adjust the decoded run-length array in length and/or ESRAM usage. If the decoded run-length array is not large enough to span the entire mapping, then system pages will be used to pad to the end of the mapping.    
  
If *PageCount* is XG_ALL_REMAINING_PAGES, then [XGMemoryLayout::GetPageCountRemaining](./xgmemorylayout_getpagecountremaining.md) is substituted.   
 
  
  
*MaxEsramPageCount*  
Type: UINT32 

The maximum number of ESRAM pages in the run-length array of tokens. This count will adjust the decoded run-length array in length and/or ESRAM usage. If the decoded run-length array is not large enough to span the entire mapping, then system pages will be used to pad to the end of the mapping.    
  
If *MaxEsramPageCount* is XG_ALL_REMAINING_PAGES, then [XGMemoryLayout::GetFreeEsramPageCount](./xgmemorylayout_getfreeesrampagecount.md) is substituted.   
 

<a id="ID4EP"></a>

   

### Return value  
Type: HRESULT 

S_OK, E_INVALIDARG, or E_OUTOFMEMORY.  
<a id="remarks"></a>

   

## Remarks  
   
  
This method maps pages by using a run-length array of tokens. Each token represents a block of ESRAM or system pages; for details, see the **EsramToken** and **SystemToken** #define macros in xgmemory.h.  
   
  
The mapping is created with a specific page count and max ESRAM page count. These counts will adjust the decoded run-length array in length and/or ESRAM usage. If the decoded run-length array is not large enough to span the entire mapping, then system pages will be used to pad to the end of the mapping.   
  
<a id="requirements"></a>

   

## Requirements  
  
**Header:** xgmemory.h
 
<a id="ID4EED"></a>

   
  
**Supported platforms:** Xbox One family  
  
## See also  
[XGMemoryLayout](./xgmemorylayout_getpagecountremaining.md)

  

