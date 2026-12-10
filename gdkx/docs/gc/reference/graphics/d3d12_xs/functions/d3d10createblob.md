---
author: sdgmiller
title: "D3D10CreateBlob (Xbox Series consoles)"
description: "Creates a buffer."
kindex: D3D10CreateBlob
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D10CreateBlob (Xbox Series consoles)  

Creates a buffer.    

## Syntax  
  
```cpp
HRESULT D3D10CreateBlob(  
         SIZE_T NumBytes,  
         LPD3D10BLOB* ppBuffer  
)  
```  
  
### Parameters  
  
*NumBytes* &nbsp;&nbsp;\_In\_  
Type: SIZE_T  
  
The number of bytes in the buffer.    
  
*ppBuffer* &nbsp;&nbsp;\_Out\_opt\_  
Type: LPD3D10BLOB*  
  
The address of a pointer to the [ID3D10Blob](../interfaces/ID3D10Blob/id3d10blob.md) interface that is used to retrieve the buffer.  
  
### Return value
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).  
  
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

