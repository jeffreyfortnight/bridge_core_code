---
author: sdgmiller
title: "GetEsramPageNumber (Xbox One family)"
description: "Returns an ESRAM page number by page index."
ms.assetid: M:Windows.Xbox.NativeReference.XGMemoryLayoutEngine.GetEsramPageNumber(UINT32)
kindex:
- GetEsramPageNumber method
- XGMemoryLayoutEngine--GetEsramPageNumber method
ms.author: mattlee
ms.topic: reference
edited: 07/09/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGMemoryLayoutEngine::GetEsramPageNumber method (Xbox One family)  
Returns an ESRAM page number by page index. 
<a id="syntaxSection"></a>

   

## Syntax  
   
```cpp
UINT32 GetEsramPageNumber(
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
Type: UINT32 

The ESRAM page number for the specified page index.  
<a id="requirements"></a>

   

## Requirements  
  
**Header:** xgmemory.h
 
<a id="ID4E4"></a>

   
  
**Supported platforms:** Xbox One family  
  
## See also  
[XGMemoryLayoutEngine](./xgmemorylayoutengine_getesrampagecount.md)

