---
author: sdgmiller
title: "GetGpuBaseAddress (Xbox One family)"
description: "Returns, as an XG_GPU_VIRTUAL_ADDRESS (a UINT64), the base GPU virtual address of this layout."
ms.assetid: M:Windows.Xbox.NativeReference.XGMemoryLayout.GetGpuBaseAddress
kindex:
- GetGpuBaseAddress method
- XGMemoryLayout--GetGpuBaseAddress method
ms.author: mattlee
ms.topic: reference
edited: 07/09/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGMemoryLayout::GetGpuBaseAddress method (Xbox One family)  
Returns, as an XG_GPU_VIRTUAL_ADDRESS (a UINT64), the base GPU virtual address of this layout. 
<a id="syntaxSection"></a>

   

## Syntax  
   
```cpp
XG_GPU_VIRTUAL_ADDRESS GetGpuBaseAddress(  
)  
```
 
<a id="ID4EP"></a>

   

### Return value  
Type: XG_GPU_VIRTUAL_ADDRESS 

The base GPU virtual address of this layout, as an XG_GPU_VIRTUAL_ADDRESS (a UINT64).  
<a id="requirements"></a>

   

## Requirements  
  
**Header:** xgmemory.h
 
<a id="ID4EZ"></a>

   
  
**Supported platforms:** Xbox One family  
  
## See also  
[XGMemoryLayout](./xgmemorylayout_getpagecountremaining.md)

