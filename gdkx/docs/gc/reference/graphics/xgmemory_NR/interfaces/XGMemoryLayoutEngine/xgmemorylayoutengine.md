---
author: sdgmiller
title: "XGMemoryLayoutEngine class (Interface contents) (Xbox One family)"
description: "The memory layout engine for ESRAM and system pages."
ms.assetid: T:Windows.Xbox.NativeReference.XGMemoryLayoutEngine
kindex: XGMemoryLayoutEngine class, about
ms.author: mattlee
ms.topic: conceptual
edited: 07/09/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGMemoryLayoutEngine class (Xbox One family)  
The memory layout engine for ESRAM and system pages. 
<a id="syntaxSection"></a>

   

## Syntax  
   
```cpp
class XGMemoryLayoutEngine : public XGRefCount  
```

  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [XGMemoryLayoutEngine constructor](./constructors/xgmemorylayoutengine_xgmemorylayoutengine.md) | Constructs an instance of **XGMemoryLayoutEngine**. |  
| [CreateMemoryLayout](./methods/xgmemorylayoutengine_creatememorylayout.md) | Creates a new memory layout with a specified name and size. |  
| [GetEsramPageCount](./methods/xgmemorylayoutengine_getesrampagecount.md) | Returns the number of ESRAM pages tracked by this **XGMemoryLayoutEngine**. |  
| [GetEsramPageNumber](./methods/xgmemorylayoutengine_getesrampagenumber.md) | Returns an ESRAM page number by page index. |  
| [GetSystemPageCount](./methods/xgmemorylayoutengine_getsystempagecount.md) | Returns the number of system memory pages tracked by this **XGMemoryLayoutEngine**. |  
| [GetSystemPageNumber](./methods/xgmemorylayoutengine_getsystempagenumber.md) | Returns a system memory page number by page index. |  
| [InitializeWithPageArrays](./methods/xgmemorylayoutengine_initializewithpagearrays.md) | Initializes **XGMemoryLayoutEngine** with preallocated system and ESRAM page number arrays. |  
| [InitializeWithPageCounts](./methods/xgmemorylayoutengine_initializewithpagecounts.md) | Initializes **XGMemoryLayoutEngine** with system page counts and ESRAM page counts. |  

  
<a id="requirements"></a>

   

## Requirements  
  
**Header:** xgmemory.h  
  
**Supported platforms:** Xbox One family  
  
## See also  
[xgmemory](../gc\reference\graphics\xgmemory_NR/xgmemory_members.md) 

   


