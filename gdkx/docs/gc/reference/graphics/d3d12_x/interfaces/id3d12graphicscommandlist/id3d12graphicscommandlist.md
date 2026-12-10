---
author: sdgmiller
title: "ID3D12GraphicsCommandList (Interface contents) (Xbox One family)"
description: "Encapsulates a list of graphics commands for rendering."
kindex: ID3D12GraphicsCommandList
ms.author: mattbron
ms.topic: conceptual
edited: 07/18/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList (Xbox One family)  

Encapsulates a list of graphics commands for rendering.   

## Syntax  
  
```cpp  
class ID3D12GraphicsCommandList : public ID3D12CommandList  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [AdvancePredicationX](./methods/id3d12graphicscommandlist_advancepredicationx.md) | Advances the predication process. |  
| [ID3D12GraphicsCommandList::ClearRenderTargetView](./methods/id3d12graphicscommandlist_clearrendertargetview.md) | Sets all the elements in a render target to one value. |  
| [CloseBundleX](./methods/id3d12graphicscommandlist_closebundlex.md) | Closes a bundle command list while writing the recorded commands to the specified allocation. |  
| [ID3D12GraphicsCommandList::CopyMemoryToMemoryX](./methods/id3d12graphicscommandlist_copymemorytomemoryx.md) | Copies data from one GPU virtual address to another. |  
| [CopyResourceX](./methods/id3d12graphicscommandlist_copyresourcex.md) | Copies the entire contents of the source resource to the destination resource. |  
| [CopyTextureRegionX](./methods/id3d12graphicscommandlist_copytextureregionx.md) | Uses the GPU to copy texture data between two locations. Both the source and destination may reference the texture data located within a buffer resource or texture resource. |  
| [DispatchX](./methods/id3d12graphicscommandlist_dispatchx.md) | Executes a command list from a thread group. |  
| [DrawIndexedX](./methods/id3d12graphicscommandlist_drawindexedx.md) | Draws indexed primitives as a more efficient alternative to DrawIndexedInstanced. |  
| [ExecuteCommandListsX](./methods/id3d12graphicscommandlist_executecommandlistsx.md) | Not implemented at this time. |  
| [ExecuteIndirectBundleX](./methods/id3d12graphicscommandlist_executeindirectbundlex.md) | Indirectly executes a bundle from a buffer, where a bundle is a GPU command buffer representation of GPU draws and state setting. This API allows for more efficient creation and management of bundles than can be achieved with the standard ExecuteBundle API. |  
| [FillMemoryWith128BitValueX](./methods/id3d12graphicscommandlist_fillmemorywith128bitvaluex.md) | Fills the specified range of GPU memory with the specified 128-bit value. |  
| [ID3D12GraphicsCommandList::FillMemoryWith32BitValueX](./methods/id3d12graphicscommandlist_fillmemorywith32bitvaluex.md) | Fills the specified range of GPU memory with the specified 32-bit value. |  
| [FillMemoryWith64BitValueX](./methods/id3d12graphicscommandlist_fillmemorywith64bitvaluex.md) | Fills the specified range of GPU memory with the specified 64-bit value. |  
| [FlushPipelineX](./methods/id3d12graphicscommandlist_flushpipelinex.md) | Flushes the specified segment of the pipeline. |  
| [GetExecutionCommandSizeX](./methods/id3d12graphicscommandlist_getexecutioncommandsizex.md) | Queries a bundle command list for its required allocation size. |  
| [ID3D12GraphicsCommandList::KickoffX](./methods/id3d12graphicscommandlist_kickoffx.md) | Submits queued graphics or compute command list segments to the GPU, for processing. |  
| [NopX](./methods/id3d12graphicscommandlist_nopx.md) | Adds a specified number of bytes of no-operation padding to the current Command List. |  
| [OMSetDepthBoundsX](./methods/id3d12graphicscommandlist_omsetdepthboundsx.md) | Sets the depth bounds. |  
| [PrefetchMemoryX](./methods/id3d12graphicscommandlist_prefetchmemoryx.md) | Prefetches memory at the specified address. |  
| [PrefetchPipelineStateX](./methods/id3d12graphicscommandlist_prefetchpipelinestatex.md) | Prefetches the specified pipeline state. |  
| [ReadGDSX](./methods/id3d12graphicscommandlist_readgdsx.md) | Reads data from GDS. |  
| [RSSetDepthBiasX](./methods/id3d12graphicscommandlist_rssetdepthbiasx.md) | Overrides the current PSO depth bias options, and sets new values. |  
| [RSSetMSAAParametersX](./methods/id3d12graphicscommandlist_rssetmsaaparametersx.md) | Sets the Render Stage multisampling antialiasing (MSAA) parameters. |  
| [SampleCountersX](./methods/id3d12graphicscommandlist_samplecountersx.md) | Writes the values of GPU hardware counters to a user-supplied buffer at a user-supplied offset. |  
| [SetComputeShaderLimitsX](./methods/id3d12graphicscommandlist_setcomputeshaderlimitsx.md) | Sets the compute shader limits, including active shader units, wave and thread group properties, and the SIMD-walking algorithm to be used. |  
| [SetGraphicsShaderLimitsX](./methods/id3d12graphicscommandlist_setgraphicsshaderlimitsx.md) | Sets the graphics shader limits for vertex, domain, geometry, and pixel shaders. Some of the limits are the active shader units, the maximum number of simultaneous waves, and the maximum number of waves that allow CU locking. |  
| [SetHiStencilControlX](./methods/id3d12graphicscommandlist_sethistencilcontrolx.md) | Enables or disables the Hi-Stencil hardware. Provides a direct but temporary override until the next depth/stencil resource is bound to the pipeline. |  
| [SetHiStencilStateX](./methods/id3d12graphicscommandlist_sethistencilstatex.md) | Sets hierarchical stencil-compare states that will persist on a specified resource. |  
| [SetOcclusionQueryControlX](./id3d12graphicscommandlist.md) | Configures the counters used in an occlusion query. |  
| [SetPerfectOcclusionQueriesX](./id3d12graphicscommandlist.md) | Obtains the perfect sample counts, and overrides the HiStencil state. |  
| [SetPixelShaderDepthForceZOrderX](./methods/id3d12graphicscommandlist_setpixelshaderdepthforcezorderx.md) | Forces Z-order to be taken from shader directives. |  
| [SetPredicationBufferX](./methods/id3d12graphicscommandlist_setpredicationbufferx.md) | Sets a predication buffer for a graphics command list. |  
| [SetResourceCompressionStateX](./methods/id3d12graphicscommandlist_setresourcecompressionstatex.md) | Sets the compression state of a resource. |  
| [SetupOrderedAppendCounterX](./methods/id3d12graphicscommandlist_setuporderedappendcounterx.md) | Sets up an Ordered Append counter, enabling shader threads to append data in the order of their launch. |  
| [StartCountersX](./methods/id3d12graphicscommandlist_startcountersx.md) | Selects a GPU counter set to take samples from. |  
| [StopCountersX](./methods/id3d12graphicscommandlist_stopcountersx.md) | Ends a period of sampling GPU counters. |  
| [Wait32BitValueX](./methods/id3d12graphicscommandlist_wait32bitvaluex.md) | Waits on the 32-bit value at a specified source location in memory, to satisfy a comparison condition. |  
| [ID3D12GraphicsCommandList::Wait64BitValueX](./methods/id3d12graphicscommandlist_wait64bitvaluex.md) | Waits on the 64-bit value at a specified source location in memory, to satisfy a comparison condition. |  
| [Write32BitValueBottomOfPipeX](./methods/id3d12graphicscommandlist_write32bitvaluebottomofpipex.md) | Writes a 32-bit value at the bottom of the pipeline to a specified destination in memory. |  
| [Write32BitValueBottomOfShaderX](./methods/id3d12graphicscommandlist_write32bitvaluebottomofshaderx.md) | Writes a 32-bit value at the bottom of the shader, to a specified destination in memory. |  
| [Write32BitValueTopOfPipeX](./methods/id3d12graphicscommandlist_write32bitvaluetopofpipex.md) | Writes a 32-bit value at the top of the pipeline to a specified destination in memory. |  
| [ID3D12GraphicsCommandList::Write64BitValueBottomOfPipeX](./methods/id3d12graphicscommandlist_write64bitvaluebottomofpipex.md) | Writes a 64-bit value at the bottom of the pipeline to a specified destination in memory. |  
| [Write64BitValueTopOfPipeX](./methods/id3d12graphicscommandlist_write64bitvaluetopofpipex.md) | Writes a 64-bit value at the top of the pipeline to a specified destination in memory. |  
| [WriteGDSX](./methods/id3d12graphicscommandlist_writegdsx.md) | Writes data to the Global Data Share (GDS). |  
  
  
## Remarks  
  
On Xbox One, this interface contains (1) the [ID3D12GraphicsCommandList](https://msdn.microsoft.com/library/dn903537(v=vs.85).aspx) methods in the Direct3D 12 Reference and (2) the Xbox One extension methods documented here.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  
  
  


