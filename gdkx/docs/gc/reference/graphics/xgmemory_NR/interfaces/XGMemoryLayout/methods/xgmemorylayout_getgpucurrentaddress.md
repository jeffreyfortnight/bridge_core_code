---
author: sdgmiller
title: "GetGpuCurrentAddress (Xbox One family)"
description: "Returns, as an XG_GPU_VIRTUAL_ADDRESS (a UINT64), the current virtual address of this layout while it's constructed."
ms.assetid: M:Windows.Xbox.NativeReference.XGMemoryLayout.GetGpuCurrentAddress
kindex:
- GetGpuCurrentAddress method
- XGMemoryLayout--GetGpuCurrentAddress method
ms.author: mattlee
ms.topic: reference
edited: 07/09/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGMemoryLayout::GetGpuCurrentAddress method (Xbox One family)  
Returns, as an XG_GPU_VIRTUAL_ADDRESS (a UINT64), the current virtual address of this layout while it's constructed. 
<a id="syntaxSection"></a>

   

## Syntax  
   
```cpp
XG_GPU_VIRTUAL_ADDRESS GetGpuCurrentAddress(  
)  
```
 
<a id="ID4EP"></a>

   

### Return value  
Type: XG_GPU_VIRTUAL_ADDRESS 

The current GPU virtual address of this layout while it's constructed.  
<a id="remarks"></a>

   

## Remarks  
   
  
Returns the current GPU virtual address of this layout while it's constructed. Calls to the following **Map** APIs will increment the current address:   
   
   *  [XGMemoryLayout::MapFromPattern](./xgmemorylayout_mapfrompattern.md)  
   *  [XGMemoryLayout::MapPagePriorityArray](./xgmemorylayout_mappagepriorityarray.md)  
   *  [XGMemoryLayout::MapRunLengthArray](./xgmemorylayout_maprunlengtharray.md)  
   *  [XGMemoryLayout::MapSimple](./xgmemorylayout_mapsimple.md)  

  
<a id="requirements"></a>

   

## Requirements  
  
**Header:** xgmemory.h
 
<a id="ID4E3B"></a>

   
  
**Supported platforms:** Xbox One family  
  
## See also  
[XGMemoryLayout](./xgmemorylayout_getpagecountremaining.md)

  

