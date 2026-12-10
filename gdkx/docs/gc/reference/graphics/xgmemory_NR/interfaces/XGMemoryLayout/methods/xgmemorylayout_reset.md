---
author: sdgmiller
title: "XGMemoryLayout::Reset (Xbox One family)"
description: "Resets the layout, decommits all pages from the virtual address range, returns all ESRAM and system memory pages to the free lists, and invalidates all mappings made upon this layout."
ms.assetid: M:Windows.Xbox.NativeReference.XGMemoryLayout.Reset
kindex:
- Reset method
- XGMemoryLayout--Reset method
ms.author: mattlee
ms.topic: reference
edited: 07/09/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGMemoryLayout::Reset method (Xbox One family)  
Resets the layout, decommits all pages from the virtual address range, returns all ESRAM and system memory pages to the free lists, and invalidates all mappings made upon this layout. 
<a id="syntaxSection"></a>

   

## Syntax  
   
```cpp
HRESULT Reset(  
)  
```
 
<a id="ID4EP"></a>

   

### Return value  
Type: HRESULT 

S_OK, E_INVALIDARG, or E_OUTOFMEMORY.  
<a id="remarks"></a>

   

## Remarks  
   
  
Before calling **Reset**, verify that the layout is not in use by the GPU.   
  
<a id="requirements"></a>

   

## Requirements  
  
**Header:** xgmemory.h
 
<a id="ID4EFB"></a>

   
  
**Supported platforms:** Xbox One family  
  
## See also  
[XGMemoryLayout](./xgmemorylayout_getpagecountremaining.md)

  

