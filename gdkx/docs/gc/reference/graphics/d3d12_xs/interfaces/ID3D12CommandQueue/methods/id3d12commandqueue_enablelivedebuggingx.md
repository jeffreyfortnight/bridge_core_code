---
author: deepabh
title: "ID3D12Commandqueue::EnableLiveDebuggingX (Xbox Series consoles)"
description: "Programmatically enables live GPU debugging on Xbox Series consoles."
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Commandqueue::EnableLiveDebuggingX (Xbox Series consoles)  

Programmatically enables live GPU debugging on Xbox Series consoles. Live debugging is limited to shader debugging currently. There are plans to extend it beyond shaders and provide live command buffer debugging as well in the near future.  

This API is provided to enable live debugging whenever required, not just when there is a GPU hang with shader waves present. Live debugging can be used to check how the GPU is executing and to inspect the payload. Call this API before ExecuteCommandLists whose shader needs to be debugged.

This API is available on validated and instrumented flavors of the graphics driver. Live debugging is enabled programatically if a CPU debugger is already attached or PIX is connected to the devkit at the time of the call.

A similar API is provided to detect shaders throwing exceptions and debug them in real-time. See [EnableLiveDebuggingX](../../ID3D12Device11/methods/id3d12device11_enablelivedebuggingx.md)

## Syntax  

```cpp
HRESULT EnableLiveDebuggingX(
  D3D12XBOX_LIVE_DEBUGGING_PARAMETERS * pDebugParams
)
```

### Parameters  

*pDebugParams* &nbsp;&nbsp;\_In\_opt\_  
Type:  [D3D12XBOX_LIVE_DEBUGGING_PARAMETERS](../../../structs/d3d12xbox_live_debugging_parameters.md)

Allows setting the type of live debugging and parameters specific to that debug type. Live debugging is limited to shader debugging currently. There are plans to extend it beyond shaders and provide live command buffer debugging as well in the near future.
  
### Return value
Type: HRESULT  
  
Returns S_OK if successful; otherwise, returns E_FAIL.

Returns E_NOINTERFACE if a CPU debugger is not attached and PIX is not connected.

Returns E_NOTIMPL on the retail flavor of the driver as this is a developer feature.
  
## Remarks  
No-op if neither the CPU debugger is attached nor PIX is connected to the devkit at the time the API is executed. 

The GPU halts and searches for the shader of specified type and parameters. When found, a live debug session must be started. If not found, the GPU unhalts and the title continues to execute. A messsage is displayed in both the cases in Visual Studio Output window.

Live debugging is disabled after the live debug session ends. It can also be disabled explicitly by calling the API with D3D12XBOX_LIVE_DEBUGGING_NONE type.

A similar API is provided to detect shaders throwing exceptions and debug them in real-time. See [EnableLiveDebuggingX](../../ID3D12Device11/methods/id3d12device11_enablelivedebuggingx.md)

## Requirements  
[ReportGpuHaltX](../../ID3D12Device11/methods/id3d12device11_reportgpuhaltx.md) must be called to detect the GPU halt and start live debugging.

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  

## See also  

[d3d12_xs members](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)

[ID3D12CommandQueue](../gc\reference\graphics\d3d12_x\interfaces\id3d12commandqueue/id3d12commandqueue.md)

[ReportGpuHaltX](../../ID3D12Device11/methods/id3d12device11_reportgpuhaltx.md)

[EnableLiveDebuggingX](../../ID3D12Device11/methods/id3d12device11_enablelivedebuggingx.md)

[On-demand Live Debugging in PIX](https://learn.microsoft.com/gaming/gdk/_content/gc/tools-console/xbox-tools-and-apis/pix/pix-on-demand-live-debugging)

[Live Debugging on Shader Exceptions in PIX](https://learn.microsoft.com/gaming/gdk/_content/gc/tools-console/xbox-tools-and-apis/pix/pix-shader-exceptions-live-debugging)


