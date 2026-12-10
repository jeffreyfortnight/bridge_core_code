---
author: sdgmiller
title: "ID3D12GraphicsCommandList6 (Xbox Series consoles)"
description: "Encapsulates a list of graphics commands for rendering. This interface extends ID3D12GraphicsCommandList5."
kindex: ID3D12GraphicsCommandList6
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList6 (Xbox Series consoles)  

  

## Syntax  
  
```cpp  
class ID3D12GraphicsCommandList6 : public ID3D12GraphicsCommandList5  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [BuildRaytracingAccelerationStructureBatched2X](./methods/id3d12graphicscommandlist6_buildraytracingaccelerationstructurebatched2x.md) | Specifies extra options individually per build on a batched build. |  
| [DispatchMesh](./methods/id3d12graphicscommandlist6_dispatchmesh.md) | Launches either the Mesh Shader or the Amplification Shader if it is present. |  
| [DispatchRaysX](./methods/id3d12graphicscommandlist6_dispatchraysx.md) | Extensible version of DispatchRays. The working memory set can be supplied by the user. |  
| [ID3D12GraphicsCommandlist6::EnableLiveDebuggingX](./methods/id3d12graphicscommandlist6_enablelivedebuggingx.md) | Programmatically enables live GPU debugging on Xbox Series consoles. |  
| [OMSetSampleMaskX](./methods/id3d12graphicscommandlist6_omsetsamplemaskx.md) | Sets the sample enable mask for each sample in a 2 x 2 pixel quad |  
| [PrefetchMemoryX](./methods/id3d12graphicscommandlist6_prefetchmemoryx.md) | Prefetches memory at the specified address. |  
| [PrefetchPipelineStateX](./methods/id3d12graphicscommandlist6_prefetchpipelinestatex.md) | Prefetches the specified pipeline state. |  
| [ResetX](./methods/id3d12graphicscommandlist6_resetx.md) | Resets a command list back to its initial state as if a new command list was just created. |  
| [ResourceBarrierX](./methods/id3d12graphicscommandlist6_resourcebarrierx.md) | Notifies the driver to synchronize multiple accesses to resources. |  
| [SetComputeShaderLaunchParametersX](./methods/id3d12graphicscommandlist6_setcomputeshaderlaunchparametersx.md) | Selective override of compute pipeline state object launch parameters. |  
| [SetShaderScratchSpaceX](./methods/id3d12graphicscommandlist6_setshaderscratchspacex.md) | Allows direct control of the SPI_TMPRING_SIZE and COMPUTE_TMPRING_SIZE registers and the graphics and compute rings, correspondingly. |  
| [SyncBottomOfPipeX](./methods/id3d12graphicscommandlist6_syncbottomofpipex.md) | Execute a set of synchronization operations at the bottom of the graphics pipeline. |  
| [SyncTopOfPipeX](./methods/id3d12graphicscommandlist6_synctopofpipex.md) | Execute a set of synchronization operations at the top of the graphics pipeline. |  
| [Write32BitValueBottomOfPipe2X](./methods/id3d12graphicscommandlist6_write32bitvaluebottomofpipe2x.md) | Writes a 32-bit value from the bottom of the pipeline to a specified destination in memory. |  
| [Write64BitValueBottomOfPipe2X](./methods/id3d12graphicscommandlist6_write64bitvaluebottomofpipe2x.md) | Writes a 64-bit value from the bottom of the pipeline to a specified destination in memory. |  
| [WritePRTLODStatisticsX](./methods/id3d12graphicscommandlist6_writeprtlodstatisticsx.md) | Writes a PRT LOD statistics report to a memory buffer. |  
  
  
## Remarks  
  
Provides extension APIs to the ID3D12GraphicsCommandList5 interface.  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  
  


