---
author: deepabh
title: "ID3D12Device11::EnableLiveDebuggingX (Xbox Series consoles)"
description: "Programmatically enables live GPU debugging on exceptions on Xbox Series consoles."
kindex: ID3D12Device11::EnableLiveDebuggingX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: 02/07/2023
permissioned-type: secret
---

# ID3D12Device11::EnableLiveDebuggingX (Xbox Series consoles)  

Programmatically enables live GPU debugging on Xbox Series consoles. Live debugging is limited to shader debugging currently. There are plans to extend it beyond shaders and provide live command buffer debugging as well in the near future.

This API is provided to detect shaders throwing exceptions and debug them in real-time. It allocates 64 KB tooling memory. Call this API with appropriate shader type and exception flags. The shader execution halts whenever the specified exception is thrown by any shader of the specified type.

This API is available on validated and instrumented flavors of the graphics driver. Live debugging is enabled programatically if a CPU debugger is already attached or PIX is connected to the devkit at the time of the call.

A similar API is provided to debug shaders in real-time on-demand. See [EnableLiveDebuggingX](../../ID3D12CommandQueue/methods/id3d12commandqueue_enablelivedebuggingx.md)

## Syntax  

```cpp
HRESULT EnableLiveDebuggingX(
  D3D12XBOX_LIVE_DEBUGGING_GLOBAL_PARAMETERS* pDebugParams
)
```
  
### Parameters  
  
*pDebugParams* &nbsp;&nbsp;\_In\_opt\_  
Type: [D3D12XBOX_LIVE_DEBUGGING_GLOBAL_PARAMETERS](../../../structs/d3d12xbox_live_debugging_global_parameters.md)

Allows setting the type and flags specifying the condition for which live debugging should be enabled. Live debugging is limited to shader debugging currently. There are plans to extend it beyond shaders and provide live command buffer debugging as well in the near future.
  

### Return value
Type: HRESULT  
  
Returns S_OK if successful; otherwise, returns E_FAIL.

Returns E_OUTOFMEMORY if tooling memory is not available while enabling live debugging on exceptions.

Returns E_NOINTERFACE if a CPU debugger is not attached and PIX is not connected.

Returns E_NOTIMPL on the retail flavor of the driver as this is a developer feature.
  
## Remarks  
No-op if neither the CPU debugger is attached nor PIX is connected to the devkit at the time the API is executed. 

The GPU halts if and when any shader of specified type throws the specified exception. This can be immediately after calling the API or after several minutes. A live debug session must be started when the GPU halts.

The GPU does not halt and the title continues execution if no shader of specified type throws the specified exception.

Starting with the October 2023 GDK, live debugging on exceptions remains enabled after the live debug session ends. It can be disabled explicitly by calling the API with D3D12XBOX_LIVE_DEBUGGING_NONE type.

Example - Enable live debugging when any shader throws a NaN exception
```cpp
D3D12XBOX_LIVE_DEBUGGING_GLOBAL_PARAMETERS liveDebugParams{ 0 };
liveDebugParams.Type = D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_ANY;
liveDebugParams.Flags = D3D12XBOX_LIVE_DEBUGGING_SHADER_GLOBAL_FLAGS_NAN;
pDevice11->EnableLiveDebuggingX(&liveDebugParams);
```

A similar API is provided to debug shaders in real-time on-demand. See [EnableLiveDebuggingX](../../ID3D12CommandQueue/methods/id3d12commandqueue_enablelivedebuggingx.md)

## Requirements  
[ReportGpuHaltX](./id3d12device11_reportgpuhaltx.md) must be called to detect the GPU halt on shader exceptions and start live debugging.

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  

## See also  

[d3d12_xs members](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md) 

[ReportGpuHaltX](./id3d12device11_reportgpuhaltx.md)

[EnableLiveDebuggingX](../../ID3D12CommandQueue/methods/id3d12commandqueue_enablelivedebuggingx.md)

[Live Debugging on Shader Exceptions in PIX](https://learn.microsoft.com/gaming/gdk/_content/gc/tools-console/xbox-tools-and-apis/pix/pix-shader-exceptions-live-debugging)

[On-demand Live Debugging in PIX](https://learn.microsoft.com/gaming/gdk/_content/gc/tools-console/xbox-tools-and-apis/pix/pix-on-demand-live-debugging)


