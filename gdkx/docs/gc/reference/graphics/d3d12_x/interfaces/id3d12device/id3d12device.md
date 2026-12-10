---
author: sdgmiller
title: "ID3D12Device (Interface contents) (Xbox One family)"
description: "The device interface represents a virtual adapter used to create resources."
kindex: ID3D12Device
ms.author: mattbron
ms.topic: conceptual
edited: 07/13/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device (Xbox One family)  

The device interface represents a virtual adapter used to create resources.  

## Syntax  
  
```cpp  
class ID3D12Device : public ID3D12Object  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [CreateCommandListX](./methods/id3d12device_createcommandlistx.md) | Creates a command list. |  
| [CreateCommandQueueX](./methods/id3d12device_createcommandqueuex.md) | Creates a command queue on Xbox One. |  
| [CreateCommittedResourceX](./methods/id3d12device_createcommittedresourcex.md) | Creates both a resource and an implicit heap large enough to contain the entire resource. The resource is mapped to the heap. |  
| [CreateComponentPlacedResourceX](./methods/id3d12device_createcomponentplacedresourcex.md) | Places a component of a resource (subresource). |  
| [CreateComponentPlacedResourceX1](./methods/id3d12device_createcomponentplacedresourcex1.md) | Places a component of a resource (subresource) described by D3D12XBOX_RESOURCE_DESC. |  
| [CreateComputePipelineStateX](./methods/id3d12device_createcomputepipelinestatex.md) | Creates a compute-pipeline state object with additional details, such as shader limits. |  
| [CreateCounterSetX](./methods/id3d12device_createcountersetx.md) | Creates a set of GPU hardware counters which can be sampled. |  
| [CreateDerivedComputePipelineStateX](./methods/id3d12device_createderivedcomputepipelinestatex.md) | Efficiently creates a compute-pipeline state object derived from another pipeline state object. |  
| [CreateDerivedGraphicsPipelineStateX](./methods/id3d12device_createderivedgraphicspipelinestatex.md) | Efficiently creates a graphics-pipeline state object derived from another pipeline state object. |  
| [CreateGraphicsPipelineStateX](./methods/id3d12device_creategraphicspipelinestatex.md) | Creates a graphics-pipeline state object with additional details, such as shader limits and depth, stencil, and pixel shader options. |  
| [CreatePlacedRawShaderResourceViewX](./methods/id3d12device_createplacedrawshaderresourceviewx.md) | Creates a shader resource view descriptor directly from a resource and a resource view description, without creating an intermediate ID3D12Resource API object. |  
| [CreatePlacedRawUnorderedAccessViewX](./methods/id3d12device_createplacedrawunorderedaccessviewx.md) | Creates an unordered access view descriptor directly from a resource and a resource view description, without creating an intermediate ID3D12Resource API object. |  
| [CreatePlacedResourceX](./methods/id3d12device_createplacedresourcex.md) | Places an entire resource. |  
| [CreatePlacedShaderResourceViewX](./methods/id3d12device_createplacedshaderresourceviewx.md) | Places a shader resource view (SRV). |  
| [CreatePlacedUnorderedAccessViewX](./methods/id3d12device_createplacedunorderedaccessviewx.md) | Places an unordered access view (UAV). |  
| [CreateSamplerX](./methods/id3d12device_createsamplerx.md) | Creates a sampler object that encapsulates the sampling information for a texture on Xbox. |  
| [DeserializeComputePipelineStateX](./methods/id3d12device_deserializecomputepipelinestatex.md) | Deserializes a previously serialized compute-pipeline state object to allow efficient loading of compute state objects at runtime. |  
| [DeserializeGraphicsPipelineStateX](./methods/id3d12device_deserializegraphicspipelinestatex.md) | Deserializes a previously serialized graphics-pipeline state object to allow efficient loading of pipeline state objects at runtime. |  
| [EnableManualGraphicsTLBInvalidationX](./methods/id3d12device_enablemanualgraphicstlbinvalidationx.md) | Enables manual invalidation of the graphics translation lookaside buffer. This is a D3D12.x extension method. |  
| [GetDebugFlagsX](./methods/id3d12device_getdebugflagsx.md) | Gets the debugging options that are currently active. |  
| [GetDefaultMSAAParametersX](./methods/id3d12device_getdefaultmsaaparametersx.md) | Gets the default multisampling antialiasing (MSAA) parameters. |  
| [GetFrameStatisticsX](./methods/id3d12device_getframestatisticsx.md) | Retrieves a set of statistics for a frame. |  
| [GetGpuHardwareConfigurationX](./methods/id3d12device_getgpuhardwareconfigurationx.md) | Gets the hardware configuration information: currently, just the GPU's clock frequency. |  
| [RegisterCustomFenceLocationX](./methods/id3d12device_registercustomfencelocationx.md) | Registers a memory location used for custom fence synchronization with the GPU hang reporting infrastructure. |  
| [RegisterPagePoolX](./methods/id3d12device_registerpagepoolx.md) | Registers a page pool so it can be used as a source for CopyPageMappingsX and similar functions. |  
| [ReportGpuHangX](./methods/id3d12device_reportgpuhangx.md) | Reports a hang in the GPU. |  
| [ScheduleFrameEventX](./methods/id3d12device_scheduleframeeventx.md) | Schedules an event to be signaled one or more times within a frame. |  
| [SerializeComputePipelineStateX](./methods/id3d12device_serializecomputepipelinestatex.md) | Serializes a compute-pipeline state object to allow efficient loading at runtime. This method is called during offline creation of content, not at game runtime. |  
| [SerializeGraphicsPipelineStateX](./methods/id3d12device_serializegraphicspipelinestatex.md) | Serializes a pipeline state object to allow efficient loading at runtime. This method is called during the offline content-creation process, not at game runtime. |  
| [SetDebugCallbackX](./methods/id3d12device_setdebugcallbackx.md) | Sets the callback function to be invoked during debugging. |  
| [SetDebugErrorFilterX](./methods/id3d12device_setdebugerrorfilterx.md) | Applies validation error filtering targeted at the granularity of a DEBUG output message. |  
| [SetDebugFlagsX](./methods/id3d12device_setdebugflagsx.md) | Sets the debugging options. |  
| [SetDriverHintX](./methods/id3d12device_setdriverhintx.md) | Sets a driver hint for Xbox One. |  
| [SetFrameIntervalX](./methods/id3d12device_setframeintervalx.md) | Establishes the interval duration and period for a frame. |  
| [SetGpuMemoryPriorityX](./methods/id3d12device_setgpumemorypriorityx.md) | Sets the priority of non-coherent GPU memory traffic against other traffic, such as CPU, audio, and IO device traffic. |  
| [SetHangCallbacksX](./methods/id3d12device_sethangcallbacksx.md) | Sets the callback functions to be invoked when the GPU hangs. |  
| [UnregisterCustomFenceLocationX](./methods/id3d12device_unregistercustomfencelocationx.md) | Unregisters a memory location previously registered with RegisterCustomFenceLocationX. |  
| [UnregisterPagePoolX](./methods/id3d12device_unregisterpagepoolx.md) | Unregisters a previously registered page pool. |  
| [WaitFrameEventX](./methods/id3d12device_waitframeeventx.md) | Waits on a scheduled frame event to be signalled. |  
    

## Remarks  
  
On Xbox One, this interface contains (1) the [ID3D12Device](https://learn.microsoft.com/windows/desktop/api/d3d12/nn-d3d12-id3d12device) methods in the Direct3D 12 Reference and (2) the Xbox One extension methods documented here.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  
  
  


