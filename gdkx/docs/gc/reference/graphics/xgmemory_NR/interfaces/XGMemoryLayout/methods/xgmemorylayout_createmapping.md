---
author: sdgmiller
title: "CreateMapping (Xbox One family)"
description: "Creates a new mapping with the specified name."
ms.assetid: M:Windows.Xbox.NativeReference.XGMemoryLayout.CreateMapping(WCHAR,XGMemoryLayoutMapping@,UINT32)
kindex:
- CreateMapping method
- XGMemoryLayout--CreateMapping method
ms.author: mattlee
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGMemoryLayout::CreateMapping method (Xbox One family)  
Creates a new mapping with the specified name. 
<a id="syntaxSection"></a>

   

## Syntax  
   
```cpp
HRESULT CreateMapping(
         const WCHAR *strName,
         XGMemoryLayoutMapping *pMapping,
         UINT32 AlignmentBytes= 0  
)  
```
 
<a id="ID4EG"></a>

   

### Parameters  
  
*strName* &nbsp;&nbsp;\_In\_z\_  
Type: WCHAR*  

The name of the new mapping. 
  
  
*pMapping* &nbsp;&nbsp;\_Out\_  
Type: XGMemoryLayoutMapping *

The new mapping as a pointer to an [XGMemoryLayoutMapping](../../../structs/xgmemorylayoutmapping.md) structure. 
  
  
*AlignmentBytes* &nbsp;&nbsp;\_In\_  
Type: UINT32  

The alignment of the mapping's virtual address, in bytes. Specify 0 for the default alignment of `XG_GPU_PAGE_SIZE_BYTES`. 

<a id="ID4EP"></a>

   

### Return value  
Type: HRESULT 

S_OK, E_INVALIDARG, or E_OUTOFMEMORY.
<a id="remarks"></a>

   

## Remarks  
   
  
Creates a new mapping with the given name. Set AlignmentBytes to 0 to use the default alignment, `XG_GPU_PAGE_SIZE_BYTES`, for the mapping's virtual address alignment.   
  
This constant represents the size, in bytes, of an XG GPU page.   
  
This size is typically 64 KB, which can be verified via the [XGMemoryLayout::GetPageSizeBytes](./xgmemorylayout_getpagesizebytes.md) method.   
  
The new mapping is created as a pointer to an [XGMemoryLayoutMapping](../../../structs/xgmemorylayoutmapping.md) structure. This method is similar to the [XGMemoryLayout::MapFromPattern](./xgmemorylayout_mapfrompattern.md) method, with the difference that `MapFromPattern` maps pages by using a predefined pattern passed as a byte array.   
  
<a id="requirements"></a>

   

## Requirements  
  
**Header:** xgmemory.h
 
<a id="ID4EWB"></a>

   
  
**Supported platforms:** Xbox One family  
  
## See also  
[XGMemoryLayout](./xgmemorylayout_getpagecountremaining.md)

