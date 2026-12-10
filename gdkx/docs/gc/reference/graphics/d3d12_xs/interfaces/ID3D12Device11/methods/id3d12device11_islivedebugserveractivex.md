---
author: deebhag
title: "ID3D12Device11::IsLiveDebugServerActiveX (Xbox Series consoles)"
description: "Allows querying if the live debug server is active"
kindex: ID3D12Device11::IsLiveDebugServerActiveX
ms.author: deepabh
ms.topic: reference
edited: 00/00/0000
ms.date: 02/13/2024
permissioned-type: secret
---

# ID3D12Device11::IsLiveDebugServerActiveX (Xbox Series consoles)  

This API is provided to query if the live debug server is running. The live debug server starts as soon as there are shader waves on a hang, exception or when on-demand debugging is requested. You can start the live debug session in PIX. The debug server remains active till the debug session ends. Titles can check if the debug server is active and handle the title watchdog accordingly.

This API is available on validated and instrumented flavors of the graphics driver.

## Syntax  

```cpp
BOOL IsLiveDebugServerActiveX(
)
```
  
### Parameters  
  
This method has no parameters.


### Return value
Type: BOOL  
  
Returns TRUE if successful; otherwise returns FALSE.


## Remarks  
This API is available on Xbox series platform only.


## Requirements  

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  

## See also  

[d3d12_xs members](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md) 

[Live Shader Debugging for Xbox Hang Investigation](https://learn.microsoft.com/gaming/gdk/_content/gc/tools-console/xbox-tools-and-apis/hix/live-debugging)

[Live Debugging on Shader Exceptions in PIX](https://learn.microsoft.com/gaming/gdk/_content/gc/tools-console/xbox-tools-and-apis/pix/pix-shader-exceptions-live-debugging)

[On-demand Live Debugging in PIX](https://learn.microsoft.com/gaming/gdk/_content/gc/tools-console/xbox-tools-and-apis/pix/pix-on-demand-live-debugging)


