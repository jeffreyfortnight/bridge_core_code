---
author: sdgmiller
title: "GetEsramPageRanges (Xbox One family)"
description: "Returns a set of page ranges within the mapping that are mapped to ESRAM pages."
ms.assetid: M:Windows.Xbox.NativeReference.XGMemoryLayout.GetEsramPageRanges(XGMemoryLayoutMapping,XGMemoryPageRange@,UINT32@)
kindex:
- GetEsramPageRanges method
- XGMemoryLayout--GetEsramPageRanges method
ms.author: mattlee
ms.topic: reference
edited: 07/09/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGMemoryLayout::GetEsramPageRanges method (Xbox One family)  
Returns a set of page ranges within the mapping that are mapped to ESRAM pages. 
<a id="syntaxSection"></a>

   

## Syntax  
   
```cpp
HRESULT GetEsramPageRanges(
         const XGMemoryLayoutMapping *pMapping,
         XGMemoryPageRange *pRanges,
         UINT32 *pRangeCount
)  
```
 
<a id="ID4EG"></a>

   

### Parameters  
  
*pMapping* &nbsp;&nbsp;\_In\_  
Type: XGMemoryLayoutMapping *

The mapping as a pointer to an [XGMemoryLayoutMapping](../../../structs/xgmemorylayoutmapping.md) structure. 
  
  
*pRanges* &nbsp;&nbsp;\_Out\_writes\_(*pRangeCount)  
Type: XGMemoryPageRange *

An array of [XGMemoryPageRange](../../../structs/xgmemorypagerange.md) structures. 
  
  
*pRangeCount* &nbsp;&nbsp;\_Inout\_  
Type: UINT32*  

When calling this method, pass in a pointer to the number of range structs in the *pRanges* array. After the call returns, this is a pointer to the number of page ranges with valid contents that were output. 

<a id="ID4EP"></a>

   

### Return value  
Type: HRESULT 

S_OK, E_INVALIDARG, or E_OUTOFMEMORY. If the page range array is of a size insufficient to describe all of the ESRAM ranges, this method returns E_INVALIDARG.  
<a id="requirements"></a>

   

## Requirements  
  
**Header:** xgmemory.h
 
<a id="ID4E3B"></a>

   
  
**Supported platforms:** Xbox One family  
  
## See also  
[XGMemoryLayout](./xgmemorylayout_getpagecountremaining.md)

  

