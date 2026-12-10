---
author: sdgmiller
title: "CopyMapping (Xbox One family)"
description: "Copies a source mapping into a destination mapping. Gives the option to replace ESRAM page mappings in the source mapping with the newly allocated system memory pages in the destination mapping."
ms.assetid: M:Windows.Xbox.NativeReference.XGMemoryLayout.CopyMapping(XGMemoryLayoutMapping,XGMemoryLayoutMapping,UINT32)
kindex:
- CopyMapping method
- XGMemoryLayout--CopyMapping method
ms.author: mattlee
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGMemoryLayout::CopyMapping method (Xbox One family)  
Copies a source mapping into a destination mapping. Gives the option to replace ESRAM page mappings in the source mapping with the newly allocated system memory pages in the destination mapping. 
<a id="syntaxSection"></a>

   

## Syntax  
   
```cpp
HRESULT CopyMapping(
         XGMemoryLayoutMapping *pDestMapping,
         const XGMemoryLayoutMapping *pSourceMapping,
         UINT32 Flags
)  
```
 
<a id="ID4EG"></a>

   

### Parameters  
  
*pDestMapping* &nbsp;&nbsp;\_In\_  
Type: XGMemoryLayoutMapping *

The destination mapping as a pointer to an [XGMemoryLayoutMapping](../../../structs/xgmemorylayoutmapping.md) structure. 
  
  
*pSourceMapping* &nbsp;&nbsp;\_In\_  
Type: XGMemoryLayoutMapping *

The source mapping as a pointer to an [XGMemoryLayoutMapping](../../../structs/xgmemorylayoutmapping.md) structure. 
  
  
*Flags* &nbsp;&nbsp;  
Type: UINT32  

Flags for controlling this method, such as whether to replace the mapping of ESRAM pages and of system memory pages. A bitwise-OR'd combination of [XG_COPY_MAPPING_FLAGS](../../../enums/xg_copy_mapping_flags.md) enumeration constants. 

<a id="ID4EP"></a>

   

### Return value  
Type: HRESULT 

S_OK, E_INVALIDARG, or E_OUTOFMEMORY<a id="requirements"></a>

   

## Requirements  
  
**Header:** xgmemory.h
 
<a id="ID4E1B"></a>

   
  
**Supported platforms:** Xbox One family  
  
## See also  
[XGMemoryLayout](./xgmemorylayout_getpagecountremaining.md)

