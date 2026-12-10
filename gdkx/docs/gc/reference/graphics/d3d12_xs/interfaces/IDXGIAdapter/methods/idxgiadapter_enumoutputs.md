---
author: sdgmiller
title: "EnumOutputs (Xbox Series consoles)"
description: "Enumerate adapter (video card) outputs."
kindex: IDXGIAdapter::EnumOutputs
ms.author: copritch
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIAdapter::EnumOutputs (Xbox Series consoles)  

Enumerate adapter (video card) outputs.    

## Syntax  
  
```cpp
HRESULT EnumOutputs(  
         UINT Output,  
         IDXGIOutput** ppOutput  
)  
```  
  
### Parameters  
  
*Output* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The index of the output.  This should always be 0 on Xbox Series X&#124;S.
  
*ppOutput* &nbsp;&nbsp;\_Out\_  
Type: IDXGIOutput**  
  
The address of a pointer to an IDXGIOutput interface at the position specified by the Output parameter.    
  
  
### Return value  
Type: HRESULT
  
A code that indicates success or failure (see DXGI_ERROR). DXGI_ERROR_NOT_FOUND is returned if the index is greater than the number of outputs.  
  
## Remarks  
  
There is only a single output on Xbox Series X&#124;S.
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIAdapter](./idxgiadapter2_getdesc2.md)

  
  

