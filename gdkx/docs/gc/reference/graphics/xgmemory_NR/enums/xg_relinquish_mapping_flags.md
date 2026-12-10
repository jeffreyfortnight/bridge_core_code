---
author: sdgmiller
title: "XG_RELINQUISH_MAPPING_FLAGS (Xbox One family)"
description: "Flags for controlling XGMemoryLayoutEngine::RelinquishMapping, such as whether to preserve the mapping of ESRAM pages and of system memory pages."
ms.assetid: T:Windows.Xbox.NativeReference.XG_RELINQUISH_MAPPING_FLAGS
kindex: XG_RELINQUISH_MAPPING_FLAGS enumeration
ms.author: mattlee
ms.topic: reference
edited: 07/17/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_RELINQUISH_MAPPING_FLAGS enumeration (Xbox One family)  
Flags for controlling [XGMemoryLayoutEngine::RelinquishMapping](../interfaces/XGMemoryLayout/methods/xgmemorylayout_relinquishmapping.md), such as whether to preserve the mapping of ESRAM pages and of system memory pages.   
<a id="syntaxSection"></a>

   

## Syntax  
```cpp
enum XG_RELINQUISH_MAPPING_FLAGS
{
    XG_RELINQUISH_MAPPING_PRESERVE_ESRAM_PAGES = 1,
    XG_RELINQUISH_MAPPING_PRESERVE_SYSTEM_MEMORY_PAGES = 2,  
}  
```
 
<a id="ID4E2"></a>

   

## Constants  

| Constant| Description| 
| --- | --- | 
| XG_RELINQUISH_MAPPING_PRESERVE_ESRAM_PAGES| Preserves mappings for ESRAM pages. | 
| XG_RELINQUISH_MAPPING_PRESERVE_SYSTEM_MEMORY_PAGES| Preserves mappings for system memory pages. | 
  
<a id="remarks"></a>

   

## Remarks  
   
  
This enumeration is used by the *Flags* parameter of [XGMemoryLayout::RelinquishMapping](../interfaces/XGMemoryLayout/methods/xgmemorylayout_relinquishmapping.md).   
  
It's used in a set of bitwise-OR'd flags that indicate whether the method should act on ESRAM, system, or both pages (to preserve them, per `RelinquishMapping`, or replace them, per `CopyMapping`.)   
  
The `XG_RELINQUISH_MAPPING_FLAGS` enumeration is to `XGMemoryLayout::RelinquishMapping` what the [XG_COPY_MAPPING_FLAGS](./xg_copy_mapping_flags.md) enumeration is to [XGMemoryLayout::CopyMapping](../interfaces/XGMemoryLayout/methods/xgmemorylayout_copymapping.md).   

  
<a id="requirements"></a>

   

## Requirements  
  
**Header:** xgmemory.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[xgmemory](../gc\reference\graphics\xgmemory_NR/xgmemory_members.md)  


