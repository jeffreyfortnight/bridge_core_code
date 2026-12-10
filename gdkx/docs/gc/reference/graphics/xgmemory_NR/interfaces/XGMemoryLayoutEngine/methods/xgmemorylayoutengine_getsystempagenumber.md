---
author: sdgmiller
title: "GetSystemPageNumber (Xbox One family)"
description: "Returns a system memory page number by page index."
ms.assetid: M:Windows.Xbox.NativeReference.XGMemoryLayoutEngine.GetSystemPageNumber(UINT32)
kindex:
- GetSystemPageNumber method
- XGMemoryLayoutEngine--GetSystemPageNumber method
ms.author: mattlee
ms.topic: reference
edited: 07/09/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGMemoryLayoutEngine::GetSystemPageNumber method (Xbox One family)  
Returns a system memory page number by page index. 
<a id="syntaxSection"></a>

   

## Syntax  
   
```cpp
ULONG_PTR GetSystemPageNumber(
         UINT32 Index
)  
```
 
<a id="ID4EG"></a>

   

### Parameters  
  
*Index*  
Type: UINT32 

The page index. 

<a id="ID4EP"></a>

   

### Return value  
Type: ULONG_PTR 

The system memory page number for the specified page index.  
<a id="requirements"></a>

   

## Requirements  
  
**Header:** xgmemory.h
 
<a id="ID4E4"></a>

   
  
**Supported platforms:** Xbox One family  
  
## See also  
[XGMemoryLayoutEngine](./xgmemorylayoutengine_getesrampagecount.md)

