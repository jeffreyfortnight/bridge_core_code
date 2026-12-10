---
author: sdgmiller
title: "GetCurrentAddress (Xbox One family)"
description: "Returns, as a void pointer, the current virtual address of this layout while it's constructed."
ms.assetid: M:Windows.Xbox.NativeReference.XGMemoryLayout.GetCurrentAddress
kindex:
- GetCurrentAddress method
- XGMemoryLayout--GetCurrentAddress method
ms.author: mattlee
ms.topic: reference
edited: 07/09/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGMemoryLayout::GetCurrentAddress method (Xbox One family)  
Returns, as a void pointer, the current virtual address of this layout while it's constructed. 
<a id="syntaxSection"></a>

   

## Syntax  
   
```cpp
void* GetCurrentAddress(  
)  
```
 
<a id="ID4EP"></a>

   

### Return value  
Type: void *

The current virtual address of this layout while it's constructed.  
<a id="remarks"></a>

   

## Remarks  
   
  
Returns the current virtual address of this layout while it's constructed. Calls to the following **Map** APIs will increment the current address:   
   
   *  [XGMemoryLayout::MapFromPattern](./xgmemorylayout_mapfrompattern.md)  
   *  [XGMemoryLayout::MapPagePriorityArray](./xgmemorylayout_mappagepriorityarray.md)  
   *  [XGMemoryLayout::MapRunLengthArray](./xgmemorylayout_maprunlengtharray.md)  
   *  [XGMemoryLayout::MapSimple](./xgmemorylayout_mapsimple.md)  

  
<a id="requirements"></a>

   

## Requirements  
  
**Header:** xgmemory.h
 
<a id="ID4E4B"></a>

   
  
**Supported platforms:** Xbox One family  
  
## See also  
[XGMemoryLayout](./xgmemorylayout_getpagecountremaining.md)



  

