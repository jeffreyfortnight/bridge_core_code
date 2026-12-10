---
author: sdgmiller
title: "GetMaxUsedSystemPageCount (Xbox One family)"
description: "Returns the maximum number of system memory pages in use in this layout at the same time."
ms.assetid: M:Windows.Xbox.NativeReference.XGMemoryLayout.GetMaxUsedSystemPageCount
kindex:
- GetMaxUsedSystemPageCount method
- XGMemoryLayout--GetMaxUsedSystemPageCount method
ms.author: mattlee
ms.topic: reference
edited: 07/09/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGMemoryLayout::GetMaxUsedSystemPageCount method (Xbox One family)  
Returns the maximum number of system memory pages in use in this layout at the same time. 
<a id="syntaxSection"></a>

   

## Syntax  
   
```cpp
UINT32 GetMaxUsedSystemPageCount(  
)  
```
 
<a id="ID4EP"></a>

   

### Return value  
Type: UINT32 

The maximum number of system memory pages in use in this layout at the same time.  
<a id="remarks"></a>

   

## Remarks  
   
  
Returns the maximum number of system memory pages in use in this layout at the same time. Due to released mappings, this number might not correlate with the current count of free system memory pages.   
  
<a id="requirements"></a>

   

## Requirements  
  
**Header:** xgmemory.h
 
<a id="ID4E5"></a>

   
  
**Supported platforms:** Xbox One family  
  
## See also  
[XGMemoryLayout](./xgmemorylayout_getpagecountremaining.md)

