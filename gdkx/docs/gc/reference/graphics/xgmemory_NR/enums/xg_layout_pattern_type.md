---
author: sdgmiller
title: "XG_LAYOUT_PATTERN_TYPE (Xbox One family)"
description: "The layout pattern type ID, when receiving an encoded pattern from PIX data."
ms.assetid: T:Windows.Xbox.NativeReference.XG_LAYOUT_PATTERN_TYPE
kindex: XG_LAYOUT_PATTERN_TYPE enumeration
ms.author: mattlee
ms.topic: reference
edited: 07/17/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_LAYOUT_PATTERN_TYPE enumeration (Xbox One family)  
The layout pattern type ID, when receiving an encoded pattern from PIX data. 

<a id="syntaxSection"></a>

   

## Syntax  
```cpp
enum XG_LAYOUT_PATTERN_TYPE  : UINT32  
{
    XG_LAYOUT_PATTERN_UNKNOWN = 0,
    XG_LAYOUT_PATTERN_ALL_ESRAM = 1,
    XG_LAYOUT_PATTERN_ALL_SYSTEM = 2,
    XG_LAYOUT_PATTERN_RUN_LENGTH = 3,
    XG_LAYOUT_PATTERN_PRIORITY = 4,  
}  
```
 
<a id="ID4EHB"></a>

   

## Constants  

| Constant| Description| 
| --- | --- | 
| XG_LAYOUT_PATTERN_UNKNOWN| Pattern type is unknown. | 
| XG_LAYOUT_PATTERN_ALL_ESRAM| Pattern is all ESRAM pages. | 
| XG_LAYOUT_PATTERN_ALL_SYSTEM| Pattern is all system pages. | 
| XG_LAYOUT_PATTERN_RUN_LENGTH| Pattern is a run-length encoded array of tokens. | 
| XG_LAYOUT_PATTERN_PRIORITY| Pattern is a page priority map. | 

 
<a id="remarks"></a>

   

## Remarks  
   
  
This enumeration is used by [XGMemoryLayout::MapFromPattern](../interfaces/XGMemoryLayout/methods/xgmemorylayout_mapfrompattern.md).   
  
<a id="requirements"></a>

   

## Requirements  
  
**Header:** xgmemory.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[xgmemory](../gc\reference\graphics\xgmemory_NR/xgmemory_members.md)  

