---
author: sdgmiller
title: "GetFrameStatistics (Xbox Series consoles)"
description: "Gets statistics about recently rendered frames."
kindex: IDXGIOutput::GetFrameStatistics
ms.author: copritch
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIOutput::GetFrameStatistics (Xbox Series consoles)  

Gets statistics about recently rendered frames.    

## Syntax  
  
```cpp
HRESULT GetFrameStatistics(  
         DXGI_FRAME_STATISTICS *pStats  
)  
```  
  
### Parameters  
  
**pStats* &nbsp;&nbsp;\_Out\_  
Type: DXGI_FRAME_STATISTICS  
 
  
  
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

  
  

