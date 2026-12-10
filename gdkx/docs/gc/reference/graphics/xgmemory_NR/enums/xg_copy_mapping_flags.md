---
author: sdgmiller
title: "XG_COPY_MAPPING_FLAGS (Xbox One family)"
description: "Flags for controlling **XGMemoryLayout::CopyMapping**, such as whether to replace the mapping of ESRAM pages and of system memory pages."
ms.assetid: T:Windows.Xbox.NativeReference.XG_COPY_MAPPING_FLAGS
kindex: XG_COPY_MAPPING_FLAGS enumeration
ms.author: mattlee
ms.topic: reference
edited: 07/17/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_COPY_MAPPING_FLAGS enumeration (Xbox One family)  
Flags for controlling **XGMemoryLayout::CopyMapping**, such as whether to replace the mapping of ESRAM pages and of system memory pages. 
<a id="syntaxSection"></a>

   

## Syntax  
```cpp
enum XG_COPY_MAPPING_FLAGS
{
    XG_COPY_MAPPING_REPLACE_ESRAM_PAGES = 1,
    XG_COPY_MAPPING_REPLACE_SYSTEM_MEMORY_PAGES = 2,  
}  
```
 
<a id="ID4E2"></a>

   

## Constants  

| Constant| Description| 
| --- | --- | 
| XG_COPY_MAPPING_REPLACE_ESRAM_PAGES| Replaces ESRAM page mappings in the source mapping with the newly allocated system memory pages in the destination mapping. | 
| XG_COPY_MAPPING_REPLACE_SYSTEM_MEMORY_PAGES| Replaces ESRAM page mappings in the source mapping with the newly allocated system memory pages in the destination mapping. | 

 
<a id="remarks"></a>

   

## Remarks  
   
  
This enumeration is used by the *Flags* parameter of [XGMemoryLayout::CopyMapping](../interfaces/XGMemoryLayout/methods/xgmemorylayout_copymapping.md).   
  
<a id="requirements"></a>

   

## Requirements  
  
**Header:** xgmemory.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[xgmemory](../gc\reference\graphics\xgmemory_NR/xgmemory_members.md)  

