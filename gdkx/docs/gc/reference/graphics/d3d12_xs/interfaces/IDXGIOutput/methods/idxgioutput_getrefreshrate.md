---
author: sdgmiller
title: "GetRefreshRate (Xbox Series consoles)"
description: "Gets the display refresh rate."
kindex: IDXGIOutput::GetRefreshRate
ms.author: copritch
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIOutput::GetRefreshRate (Xbox Series consoles)  

Gets the display refresh rate.    

## Syntax  
  
```cpp
HRESULT GetRefreshRate(  
         DXGI_RATIONAL* pRefreshRate  
)  
```  
  
### Parameters  
  
*pRefreshRate* &nbsp;&nbsp;\_Out\_  
Type: DXGI_RATIONAL*      
  
  
### Return value  
Type: HRESULT
  
Returns DXGI_ERROR_UNSUPPORTED. 
  
## Remarks  
  
This method is not supported on Xbox Series X&#124;S.  
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIOutput](./idxgioutput_takeownership.md)

  
  

