---
author: sdgmiller
title: "InitializeWithPageCounts (Xbox One family)"
description: "Initializes **XGMemoryLayoutEngine** with system page counts and ESRAM page counts."
ms.assetid: M:Windows.Xbox.NativeReference.XGMemoryLayoutEngine.InitializeWithPageCounts(UINT32,UINT32,UINT32)
kindex:
- InitializeWithPageCounts method
- XGMemoryLayoutEngine--InitializeWithPageCounts method
ms.author: mattlee
ms.topic: reference
edited: 07/09/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGMemoryLayoutEngine::InitializeWithPageCounts method (Xbox One family)  
Initializes **XGMemoryLayoutEngine** with system page counts and ESRAM page counts. 
<a id="syntaxSection"></a>

   

## Syntax  
   
```cpp
HRESULT InitializeWithPageCounts(
         UINT32 SystemPageCount,
         UINT32 EsramPageCount,
         UINT32 EsramPageOffset
)  
```
 
<a id="ID4EJ"></a>

   

### Parameters  
  
*SystemPageCount*  
Type: UINT32 

The number of system pages. 
  
  
*EsramPageCount*  
Type: UINT32 

The number of ESRAM pages. 
  
  
*EsramPageOffset*  
Type: UINT32 

The offset of the start of the ESRAM pages. 

<a id="ID4ES"></a>

   

### Return value  
Type: HRESULT 

S_OK, E_INVALIDARG, or E_OUTOFMEMORY.  
<a id="remarks"></a>
   


## Remarks  
   
  
Pages will be allocated by this method and freed when the memory layout engine is released.   
  
<a id="requirements"></a>

   

## Requirements  
  
**Header:** xgmemory.h
 
<a id="ID4ERB"></a>

   
  
**Supported platforms:** Xbox One family  
  
## See also  
[XGMemoryLayoutEngine](./xgmemorylayoutengine_getesrampagecount.md)

