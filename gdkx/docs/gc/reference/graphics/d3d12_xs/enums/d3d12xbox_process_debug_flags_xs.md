---
author: sdgmiller
title: "D3D12XBOX_PROCESS_DEBUG_FLAGS (Xbox Series consoles)"
description: "Defines the flags used to debug a process."
kindex: D3D12XBOX_PROCESS_DEBUG_FLAGS
ms.author: mattbron
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PROCESS_DEBUG_FLAGS (Xbox Series consoles)  
  
Defines the flags used to debug a process.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_PROCESS_DEBUG_FLAGS
{  
    D3D12XBOX_PROCESS_DEBUG_FLAG_NONE = 0x0,  
    D3D12XBOX_PROCESS_DEBUG_FLAG_DEBUG = 0x00000001,  
    D3D12_PROCESS_DEBUG_FLAG_DEBUG_LAYER_ENABLED = D3D12XBOX_PROCESS_DEBUG_FLAG_DEBUG,  
    D3D12XBOX_PROCESS_DEBUG_FLAG_INSTRUMENTED = 0x00100000,  
    D3D12XBOX_PROCESS_DEBUG_FLAG_VALIDATED = D3D12XBOX_PROCESS_DEBUG_FLAG_DEBUG,  
    D3D12XBOX_PROCESS_DEBUG_FLAG_NULL_GPU = 0x00400000,  
    D3D12XBOX_PROCESS_DEBUG_FLAG_ENABLE_COMMON_STATE_PROMOTION = 0x01000000,  
    D3D12XBOX_PROCESS_DEBUG_FLAG_ENHANCED_VALIDATION = 0x02000000,  
} D3D12XBOX_PROCESS_DEBUG_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_PROCESS_DEBUG_FLAG_NONE | No flags are set. |  
| D3D12XBOX_PROCESS_DEBUG_FLAG_DEBUG | Enables debugging of Direct3D. This includes full validation of parameters and full PIX instrumentation. |  
| D3D12_PROCESS_DEBUG_FLAG_DEBUG_LAYER_ENABLED | Enables the debug layer. This enumeration constant will be removed in a future release. |  
| D3D12XBOX_PROCESS_DEBUG_FLAG_INSTRUMENTED | Enables instrumented Direct3D. This includes PIX instrumentation but not validation of parameters. |  
| D3D12XBOX_PROCESS_DEBUG_FLAG_VALIDATED | Enables debugging of Direct3D. This includes full validation of parameters and full PIX instrumentation. |  
| D3D12XBOX_PROCESS_DEBUG_FLAG_NULL_GPU | Enables NULL GPU, which disables all rendering and eliminates all GPU overhead. |  
| D3D12XBOX_PROCESS_DEBUG_FLAG_ENABLE_COMMON_STATE_PROMOTION | Enables common state promotion semantics. Common state promotion is the default behavior for Direct3D 12 under Windows; however, it's an opt-in feature for Direct3D 12 on Xbox, because it changes the GPU synchronization behavior that Direct3D 12.x has used since its inception. When you enable common state promotion semantics, certain resource transition barriers on uncompressed resources become unnecessary and the transition state validation engine in the validated D3D12 driver adapts accordingly. The location of GPU pipeline flushes inserted by the driver also changes. By default, the D3D12.X driver inserts a full GPU pipeline and cache flush in each [ISignalX](../../d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_signalx.md) call, preceding the fence write; with common state promotion enabled, the pipeline and cache flush are moved out of Signal and into [ExecuteCommandLists](../../d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_executecommandlists.md) after the execution of the last list submitted to each **ExecuteCommandLists** call. |  
| D3D12XBOX_PROCESS_DEBUG_FLAG_ENHANCED_VALIDATION | Enables enhanced command list validation. Enhanced command list validation serializes and validates command lists across all command queues, which improves validation in cases where resources are accessed from different engines simultaneously. |  
  
## Remarks  
  
`D3D12XBOX_PROCESS_DEBUG_FLAGS` defines the flags used to debug a process. 
  
By default, the D3D12.X driver inserts a full GPU pipeline and cache flush in each [ISignalX](../../d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_signalx.md) call, preceding the fence write; with common state promotion enabled, the pipeline and cache flush are moved out of Signal and into [ExecuteCommandLists](../../d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_executecommandlists.md) after the execution of the last list submitted to each **ExecuteCommandLists** call.

For more information about state promotion, see *Using the ResourceBarrier API to manage per-resource state* in [Using Resource Barriers to Synchronize Resource States in Direct3D 12](https://learn.microsoft.com/windows/desktop/direct3d12/using-resource-barriers-to-synchronize-resource-states-in-direct3d-12#using-the-resourcebarrier-api-to-manage-per-resource-state). 
  
The following structure and functions use this enumeration: 

* [D3D12XBOX_CREATE_DEVICE_PARAMETERS](../../d3d12_x/structs/d3d12xbox_create_device_parameters.md) 
* [SetProcessDebugFlags](../../d3d12_x/interfaces/id3d12debug/methods/id3d12debug_setprocessdebugflags.md) 
* [D3D12XboxSetProcessDebugFlags](../../d3d12_x/interfaces/id3d12debug/methods/id3d12debug_setprocessdebugflags.md) 

## Requirements  
  
**Header:** d3d12_xs.h    
**Supported Platforms**: Xbox Series X&#124;S  
  
## See also  
  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)
  

