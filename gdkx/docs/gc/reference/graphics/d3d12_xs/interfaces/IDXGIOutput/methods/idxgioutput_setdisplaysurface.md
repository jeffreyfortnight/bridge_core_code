---
author: sdgmiller
title: "SetDisplaySurface (Xbox Series consoles)"
description: "Changes the display mode."
kindex: IDXGIOutput::SetDisplaySurface
ms.author: copritch
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIOutput::SetDisplaySurface (Xbox Series consoles)  

Changes the display mode.    

## Syntax  
  
```cpp
HRESULT SetDisplaySurface(  
         IDXGISurface *pScanoutSurface  
)  
```  
  
### Parameters  
  
**pScanoutSurface* &nbsp;&nbsp;\_In\_  
Type: IDXGISurface      
  
  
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

  
  

