---
author: sdgmiller
title: "IsCurrent (Xbox Series consoles)"
description: "Informs an application of the possible need to re-enumerate adapters."
kindex: IDXGIFactory1::IsCurrent
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIFactory1::IsCurrent (Xbox Series consoles)  
  
Informs an application of the possible need to re-enumerate adapters.  
  
## Syntax  
  
```cpp
BOOL IsCurrent(  
)  
```  
  
### Parameters  
  
None.  
  
### Return value  
Type: BOOL
  
Returns **TRUE** if there are no adapter changes; otherwise, returns **FALSE** if a new adapter is becoming available or the current adapter is going away.  
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIFactory1](./idxgifactory1_enumadapters1.md)

  
  

