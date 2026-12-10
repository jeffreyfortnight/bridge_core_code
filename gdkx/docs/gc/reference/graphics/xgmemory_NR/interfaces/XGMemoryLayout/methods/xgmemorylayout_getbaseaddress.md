---
author: sdgmiller
title: "GetBaseAddress (Xbox One family)"
description: "Returns, as a **void** pointer, the base GPU virtual address of this layout."
ms.assetid: M:Windows.Xbox.NativeReference.XGMemoryLayout.GetBaseAddress
kindex:
- GetBaseAddress method
- XGMemoryLayout--GetBaseAddress method
ms.author: mattlee
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGMemoryLayout::GetBaseAddress method (Xbox One family)  
Returns, as a **void** pointer, the base GPU virtual address of this layout. 
<a id="syntaxSection"></a>

   

## Syntax  
   
```cpp
void* GetBaseAddress(  
)  
```
 
<a id="ID4ES"></a>

   

### Return value  
Type: void *

The base GPU virtual address of this layout, as a **void** pointer.  
<a id="remarks"></a>

   

## Remarks  
   
  
This method returns the base GPU virtual address of a memory layout as a void pointer.   
  
By comparison, the [XGMemoryLayout::GetGpuBaseAddress](./xgmemorylayout_getgpubaseaddress.md) method returns the same value, but as an `XG_GPU_VIRTUAL_ADDRESS`, a typed 64-bit unsigned integer (**UINT64**).   
  
The interaction between `GetBaseAddress` and **GetGpuBaseAddress** is similar to the interaction between [XGMemoryLayout::GetCurrentAddress](./xgmemorylayout_getcurrentaddress.md) and [XGMemoryLayout::GetGpuCurrentAddress](./xgmemorylayout_getgpucurrentaddress.md).   

  
<a id="requirements"></a>

   

## Requirements  
  
**Header:** xgmemory.h
 
<a id="ID4EAB"></a>

   
  
**Supported platforms:** Xbox One family  
  
## See also  
[XGMemoryLayout](./xgmemorylayout_getpagecountremaining.md)

