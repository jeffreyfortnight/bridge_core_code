---
author: sdgmiller
title: "GetAspectRatio (Xbox Series consoles)"
description: "Gets the display aspect ratio."
kindex: IDXGIOutput::GetAspectRatio
ms.author: copritch
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIOutput::GetAspectRatio (Xbox Series consoles)  

Gets the display aspect ratio.    

## Syntax  
  
```cpp
HRESULT GetAspectRatio(  
         DXGI_RATIONAL* pAspectRatio  
)  
```  
  
### Parameters  
  
*pAspectRatio* &nbsp;&nbsp;\_Out\_  
Type: DXGI_RATIONAL*  
  
A pointer to the aspect ratio information.
  
  
### Return value  
Type: HRESULT
  
Returns S_OK on success or E_INVALIDARG when called with invalid parameters.
  
## Remarks  
  
This method will always return the value 16:9 on Xbox Series X&#124;S.
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIOutput](./idxgioutput_takeownership.md)

  
  

