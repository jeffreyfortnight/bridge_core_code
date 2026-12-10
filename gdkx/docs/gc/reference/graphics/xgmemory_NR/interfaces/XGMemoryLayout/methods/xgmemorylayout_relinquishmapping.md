---
author: sdgmiller
title: "RelinquishMapping (Xbox One family)"
description: "Relinquishes a previously defined mapping and places its ESRAM and system pages back on the free lists."
ms.assetid: M:Windows.Xbox.NativeReference.XGMemoryLayout.RelinquishMapping(XGMemoryLayoutMapping,UINT32)
kindex:
- RelinquishMapping method
- XGMemoryLayout--RelinquishMapping method
ms.author: mattlee
ms.topic: reference
edited: 07/09/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGMemoryLayout::RelinquishMapping method (Xbox One family)  
Relinquishes a previously defined mapping and places its ESRAM and system pages back on the free lists. 
<a id="syntaxSection"></a>

   

## Syntax  
   
```cpp
HRESULT RelinquishMapping(
         const XGMemoryLayoutMapping *pMapping,
         UINT32 Flags
)  
```
 
<a id="ID4EG"></a>

   

### Parameters  
  
*pMapping* &nbsp;&nbsp;\_In\_  
Type: XGMemoryLayoutMapping *

The previously defined mapping to be relinquished, as a pointer to an [XGMemoryLayoutMapping](../../../structs/xgmemorylayoutmapping.md) structure. 
  
  
*Flags* &nbsp;&nbsp;  
Type: UINT32 

Flags for controlling this method, as bitwise-OR'd combinations of [XG_RELINQUISH_MAPPING_FLAGS](../../../enums/xg_relinquish_mapping_flags.md) enumeration constants that indicate whether to preserve the mapping of ESRAM pages and of system memory pages. 

<a id="ID4EP"></a>

   

### Return value  
Type: HRESULT 

S_OK, E_INVALIDARG, or E_OUTOFMEMORY.  
<a id="remarks"></a>

   

## Remarks  
   
  
This method relinquishes a previously defined mapping and places its ESRAM and system pages back on the free lists. This does not unmap the pages, which are recycled for use in creating future mappings in this layout. Therefore, consider relinquishing a mapping as a barrier; the use of memory in the relinquished mapping must strictly precede the use of any of that memory in future mappings.   
  
<a id="requirements"></a>

   

## Requirements  
  
**Header:** xgmemory.h
 
<a id="ID4EVB"></a>

   
  
**Supported platforms:** Xbox One family  
  
## See also  
[XGMemoryLayout](./xgmemorylayout_getpagecountremaining.md)

  

