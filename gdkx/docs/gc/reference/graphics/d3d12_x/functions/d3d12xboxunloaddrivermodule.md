---
author: mstrgram
title: "D3D12XboxUnloadDriverModule (Xbox One family, Xbox Series consoles)"
description: "Unloads the currently loaded user-mode graphics driver from the process."
kindex: D3D12XboxUnloadDriverModule
ms.author: trgram
ms.topic: reference
edited: 05/13/2022
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XboxUnloadDriverModule (Xbox One family, Xbox Series consoles)  

Unloads the currently loaded user-mode graphics driver from the process.

## Syntax

```cpp
void D3D12XboxUnloadDriverModule()
```  
  
### Parameters  
None

### Return value
None

## Remarks

This is a utility function intended for developer use-cases where there is a need to switch between different flavors of the user-mode graphics driver (retail, instrumented and debug). Since the runtime doesn't support multiple flavors of the driver at the same time, you must explicitly manage the unload yourself.

> **Important:**    
> Before trying to unload the user-mode driver module, you must release all devices and other interfaces obtained from those devices.

## Requirements  
  
**Header:** d3d12_x.h (Xbox One), d3d12_xs.h (Xbox Series)

**Library:** d3d12_x.lib (Xbox One), d3d12_xs.lib (Xbox Series)
  
**Supported platforms:** Xbox One family, Xbox Series consoles  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
[D3D12CreateDevice](./d3d12createdevice.md)
[D3D12XboxCreateDevice](./d3d12xboxcreatedevice.md)


