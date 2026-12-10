---
author: sdgmiller
title: "CreateMemoryLayout (Xbox One family)"
description: "Creates a new memory layout with a specified name and size."
ms.assetid: M:Windows.Xbox.NativeReference.XGMemoryLayoutEngine.CreateMemoryLayout(WCHAR,SIZE_T,XG_GPU_VIRTUAL_ADDRESS,XGMemoryLayout@)
kindex:
- CreateMemoryLayout method
- XGMemoryLayoutEngine--CreateMemoryLayout method
ms.author: mattlee
ms.topic: reference
edited: 07/09/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGMemoryLayoutEngine::CreateMemoryLayout method (Xbox One family)  
Creates a new memory layout with a specified name and size. 
<a id="syntaxSection"></a>

   

## Syntax  
   
```cpp
HRESULT CreateMemoryLayout(
         const WCHAR *strName,
         SIZE_T LayoutSizeBytes,
         XG_GPU_VIRTUAL_ADDRESS DesiredVirtualAddress,
         XGMemoryLayout **ppLayout
)  
```
 
<a id="ID4EG"></a>

   

### Parameters  
  
*strName* &nbsp;&nbsp;\_In\_z\_  
Type: WCHAR*  

The name of the new memory layout. 
  
  
*LayoutSizeBytes* &nbsp;&nbsp;  
Type: SIZE_T  

The size of the new memory layout. 
  
  
*DesiredVirtualAddress* &nbsp;&nbsp;  
Type: XG_GPU_VIRTUAL_ADDRESS  

The virtual address to try to use (a UINT64)
. To automatically assign a virtual address, pass 0. 
  
  
*ppLayout* &nbsp;&nbsp;\_Out\_  
Type: XGMemoryLayout**  

The resulting new memory layout. 

<a id="ID4EP"></a>

   

### Return value  
Type: HRESULT 

S_OK, E_INVALIDARG, or E_OUTOFMEMORY.  
<a id="requirements"></a>



## Requirements  
  
**Header:** xgmemory.h
 
<a id="ID4ESB"></a>

   
  
**Supported platforms:** Xbox One family  
  
## See also  
[XGMemoryLayoutEngine](./xgmemorylayoutengine_getesrampagecount.md)

