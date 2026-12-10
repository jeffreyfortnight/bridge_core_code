---
author: sdgmiller
title: "InitializeWithPageArrays (Xbox One family)"
description: "Initializes **XGMemoryLayoutEngine** with preallocated system and ESRAM page number arrays."
ms.assetid: M:Windows.Xbox.NativeReference.XGMemoryLayoutEngine.InitializeWithPageArrays(ULONG_PTR,UINT32,UINT32,UINT32)
kindex:
- InitializeWithPageArrays method
- XGMemoryLayoutEngine--InitializeWithPageArrays method
ms.author: mattlee
ms.topic: reference
edited: 07/09/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGMemoryLayoutEngine::InitializeWithPageArrays method (Xbox One family)  
Initializes **XGMemoryLayoutEngine** with preallocated system and ESRAM page number arrays. 
<a id="syntaxSection"></a>

   

## Syntax  
   
```cpp
HRESULT InitializeWithPageArrays(
         const ULONG_PTR *pSystemPageList,
         UINT32 SystemPageCount,
         const UINT32 *pEsramPageList,
         UINT32 EsramPageCount
)  
```
 
<a id="ID4EJ"></a>

   

### Parameters  
  
*pSystemPageList* &nbsp;&nbsp;\_In\_reads\_(SystemPageCount)  
Type: ULONG_PTR*  

The list of system pages. 
  
  
*SystemPageCount* &nbsp;&nbsp;  
Type: UINT32  

The number of system pages. 
  
  
*pEsramPageList* &nbsp;&nbsp;\_In\_reads\_(EsramPageCount)  
Type: UINT32*  

The list of ESRAM pages. 
  
  
*EsramPageCount* &nbsp;&nbsp;  
Type: UINT32  

The number of ESRAM pages. 

<a id="ID4ES"></a>

   

### Return value  
Type: HRESULT 

S_OK, E_INVALIDARG, or E_OUTOFMEMORY.  
<a id="requirements"></a>
   


## Requirements  
  
**Header:** xgmemory.h
 
<a id="ID4EWB"></a>

   
  
**Supported platforms:** Xbox One family  
  
## See also  
[XGMemoryLayoutEngine](./xgmemorylayoutengine_getesrampagecount.md)

