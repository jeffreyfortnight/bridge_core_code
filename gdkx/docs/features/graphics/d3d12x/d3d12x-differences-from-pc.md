---
author: sdgmiller
title: "Differences between Direct3D 12 on a Windows PC and the Microsoft GDK Game OS"
description: "Direct3D 12 on the Microsoft GDK Game OS (D3D12.x) has some notable differences from Direct3D 12 on Windows PC (D3D12/PC)."
ms.assetid: df43bcea-f591-9619-dad9-bb53e2292cee
kindex:
- Differences between Direct3D 12 on a Windows PC and Microsoft GDK Game OS
- Serialized Pipeline State Object
- Serialized PSO
- Offline PSO
- D3D12.x, differences with D3D12
ms.topic: article
edited: 05/13/2024
ms.date: '08/01/2022'
permissioned-type: private
---


# Differences between Direct3D 12 on a Windows PC and the Microsoft GDK Game OS


Direct3D 12 on the Microsoft GDK Game OS (Direct3D 12.x) has some notable differences from Direct3D 12 on Windows PC (Direct3D 12/PC).

<a id="ID4E1"></a>

## General differences  

   *  The Microsoft GDK Game OS supports pipeline state object (PSO) serialization/deserialization to avoid runtime PSO construction costs in the driver. This functionality is the same as it was in ERA. The Microsoft GDK Game OS will accept precompiled shaders, non-precompiled shaders, derived shaders and serialized PSOs as valid inputs. We recommend that serialized PSOs are used for speed, space savings, and better user control.
   *  Xbox provides ESRAM, enabling buffers and texture resources to be used in the fastest possible memory. Maximizing use of ESRAM is critical to high performance. In [Native resource management for Xbox One](../directx/native-resource-management.md), see the subsection "Specifying Fast ESRAM Memory for a Buffer or Texture", and see [Overview of XG Memory](xg-memory-overview.md).
   *  Command queues on the Microsoft GDK Game OS are not thread-safe. It's the responsibility of the title to explicitly synchronize threaded access to graphics, compute, and copy/DMA command queues. Failure to do so may lead to corruption of the commands that are issued on the queue and subsequent GPU hangs or crashes.   
   *  Only one command queue of each type may be created on Xbox unless the CreateCommandQueueX extension is used to explicitly select a pipe/engine and (for compute) queue index for the command queue. Only a single graphics command queue may be created, regardless of which API is used. One compute or copy/DMA queue may be created per available GPU pipe/engine and queue index.   
   *  Microsoft GDK Game OS resource barriers encourage widespread use of D3D12_RESOURCE_BARRIER_FLAG_BEGIN_ONLY and D3D12_RESOURCE_BARRIER_FLAG_END_ONLY transitions, and specification of additional D3D12XBOX_RESOURCE_FLAG_PREFER* flags on creation of certain resource types (see [D3D12_RESOURCE_FLAGS](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/enums/d3d12_resource_flags)) is recommended. See the "Resource Barriers" section below, and [D3D12_RESOURCE_BARRIER_FLAGS](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/enums/d3d12_resource_barrier_flags).   
   *  The Microsoft GDK Game OS supports a different presentation model than the Direct3D 12-on-PC system of swap chain **Present**s. To learn more about the new presentation model, see [Frame scheduling and presentation on Xbox One](../directx/frame-scheduling-and-presentation.md).
   *  The Microsoft GDK Game OS encourages access of multisampled render targets in a compressed state for performance, and also encourages compressed depth/stencil resources. In the following Resource Barriers section, see Working directly with compressed resources.   
   *  The Microsoft GDK Game OS supports a number of GPU-specific hardware extensions.   
   *  The Microsoft GDK Game OS Direct3D 12.x extensions provide the following:  
      *  Additional descriptor heap types  
      *  Direct manipulation of descriptors  
      *  Root signature composition and broadcast variants  
      *  Asynchronous execution of command lists (execute before close)  


   *  It's the responsibility of the title to ensure the GPU has finished all access to a resource before destroying it. A title must insert fences after conclusions of resource access and wait for those fences to be crossed before releasing resource object reference counts to 0.
   *  The Microsoft GDK Game OS doesn't support usage of the COPY command list type ([D3D12_COMMAND_LIST_TYPE_COPY](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/enums/d3d12_command_list_type)) with the standard [ID3D12GraphicsCommandList](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12graphicscommandlist/id3d12graphicscommandlist) interface. Instead, the Microsoft GDK Game OS provides a dedicated interface for copy ([ID3D12XboxDmaCommandList](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12xboxdmacommandlist/id3d12xboxdmacommandlist)). This interface includes the standard copy functionality from **ID3D12GraphicsCommandList** as well as extensions for Xbox DMA engine hardware, such as LZ compress/decompress and JPEG decode. If you plan to write cross-platform code for Direct3D 12 copy command lists, we recommend using a `typedef` for the copy command list interface, which would be defined as **ID3D12XboxDmaCommandList** on Microsoft GDK Game OS and defined as **ID3D12GraphicsCommandList** on PC.   


<a id="drivers"></a>



## Retail, instrumented, and debug drivers  


With the Gaming eXtensions Development Kit (GXDK), three drivers can be used to help test and debug a title.   


**Retail driver:** Optimized for performance, not instrumentation or debugging. Doesn't check the correctness of parameters. Incorrect parameters passed to the retail driver are likely to cause corruption, crashes, or GPU hangs. Titles can only ship on the retail driver. The other drivers (instrumented and debug) are only present on development kits.


**Instrumented driver:** Enables PIX instrumentation. Fairly lightweight. Can be used to help debug sync and other timing issues. Doesn't check the correctness of parameters.


**Debug driver:** Performs validation testing on parameters that are passed to the API calls, which can help debug correctness and performance issues. However, timing bugs might not be reproduced when using the debug driver, because the validation processing affects runtime performance. To adjust the level of validation, call [ID3D12Device::SetDebugFlagsX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_setdebugflagsx).


To select which driver is used, call one of the following methods.   

   *  [D3D12XboxSetProcessDebugFlags](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/functions/d3d12xboxsetprocessdebugflags)  
   *  [ID3D12Debug::SetProcessDebugFlags](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12debug/methods/id3d12debug_setprocessdebugflags)  
   *  [ID3D12Debug::EnableDebugLayer](https://docs.microsoft.com/windows/win32/api/).aspx)  


<a id="offline_psos"></a>



## Offline and derived pipeline state objects (PSOs)  


An offline pipeline state object (PSO) enables considerable performance improvements over runtime creation of pipeline state by encapsulating the pipeline state (including shaders) into a single object that can be loaded and set quickly. An offline PSO stores state for precompiled shaders, render target, and depth stencil.   


Offline PSO objects are stored on disk and are later loaded by the app when needed. On the PC, there's a similar but not identical system called *PSO caching*.   


To create offline PSO objects, either use the PSO tool (provided as a Microsoft Game Development Kit (GDK) sample located in the GXDK `\bin` folder), or write your own tool that uses the pipeline state serialization APIs, which are listed as follows.   

<a id="ID4EWF"></a>



### APIs for offline PSOs  


The following APIs manipulate offline PSOs.   

   *  [ID3D12Device::SerializeGraphicsPipelineStateX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_serializegraphicspipelinestatex): This method serializes a PSO as a means of allowing efficient loading at runtime. It's intended to be called as part of an offline content creation process, running on a PC (supported by the driver `umd12_pc.dll` or `xgs12_pc_xs.dll`) and isn't intended to be called at runtime of a title.   
   *  [ID3D12Device::DeserializeGraphicsPipelineStateX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_deserializegraphicspipelinestatex): This method deserializes (loads) a previously serialized graphics PSO. This method never invokes runtime shader compilation, though in rare cases, this method invokes an error stating that older PSOs need to be recompiled.   
   *  [D3D12XBOX_SERIALIZE_SHADER](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_serialize_shader): This struct contains pointers to the serialized shader GPU instructions and possibly serialized metadata.   
   *  [D3D12XBOX_DESERIALIZE_SHADER](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_deserialize_shader): This struct contains pointers to the raw deserialized shader GPU instructions and deserialized metadata.   
   *  [D3D12XBOX_SERIALIZE_FLAGS](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/enums/d3d12xbox_serialize_flags): This enum defines serialization flags.   
   *  [D3D12XBOX_SERIALIZE_GRAPHICS_PIPELINE_STATE](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_serialize_graphics_pipeline_state): This struct contains the serialized pipeline state.   
   *  [D3D12XBOX_DESERIALIZE_GRAPHICS_PIPELINE_STATE](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_deserialize_graphics_pipeline_state): This struct contains the deserialized pipeline state.   


<a id="ID4EOH"></a>



### Derived PSOs  


Given the larger number of changes of pipeline state than an app probably requires, it doesn't make sense to create offline PSOs for each variation. Instead, create an offline PSO for a commonly used basic state, and then use derived PSOs to make limited modifications to the offline PSO. The modifications made to the offline PSO can't involve changes to the shader or render target.   


For a typical game, the majority of PSO objects should be created offline, with permutations made at runtime using the following APIs.   

   *  [ID3D12Device::CreateDerivedGraphicsPipelineStateX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_createderivedgraphicspipelinestatex): This method provides an efficient means of creating a variation of a graphics PSO that's derived from a source graphics PSO. This method guarantees that no shader recompilation or patching is done as part of the creation process.   
   *  [D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/enums/d3d12xbox_derived_graphics_state_type): This enum identifies the state that can be changed (depth/stencil, rasterization, blend, and sample mask).   
   *  [D3D12XBOX_DERIVED_GRAPHICS_STATE_DESC](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_derived_graphics_state_desc): This struct holds the descriptions of the new required state.   



If the source PSO was created by calling [ID3D12Device::DeserializeGraphicsPipelineStateX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_deserializegraphicspipelinestatex), it's the app's responsibility to ensure that the GPU instructions persist for the lifetime of both the original object and the derived object. If the source PSO was created using the standard Direct3D 12 method [ID3D12Device::CreateGraphicsPipelineState](https://docs.microsoft.com/windows/win32/api/), Direct3D 12.x automatically adds a reference count to the source object to ensure that its GPU instructions persist for the lifetime of the derived object.   

<a id="ID4EZAAC"></a>



### Samples demonstrating offline PSOs and derived PSOs  


The Deferred Context Direct3D 12.x sample uses offline PSOs and derived PSOs.   

      



The following Direct3D 12.x samples use offline PSOs.   

   *  Bokeh Effect  
   *  Compute Particles  
   *  Deferred Particles  
   *  Draw Bundles  
   *  Dynamic Cube Map  
   *  ESRAM  
   *  Mesh Rendering  
   *  Simple Bezier  
   *  Simple Instancing  
   *  Simple Lighting  
   *  Simple Triangle  



For more information, see the [Microsoft Game Development Kit samples list](../../../gdk-dev/development-downloads/gdk-samples-list.md) topic.  

<a id="ID4EGEAC"></a>



## Descriptor heaps  


On the Windows PC, descriptor heaps created with [D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE](https://docs.microsoft.com/windows/win32/api/).aspx) can't be used as the source for descriptor copies.   


On the Microsoft Game Development Kit (GDK), descriptor copies that are created with [ID3D12Device::CopyDescriptors](https://docs.microsoft.com/windows/win32/api/).aspx) and [ID3D12Device::CopyDescriptorsSimple](https://docs.microsoft.com/windows/win32/api/).aspx) support all descriptor heaps for the source heap, and the copy is performed via an efficient cached read-only view for the source heap.   

<a id="ID4E4EAC"></a>



## Resource creation  

Indirect arguments resources must specify D3D12XBOX_RESOURCE_FLAG_ALLOW_INDIRECT_BUFFER at resource-creation time. Resources with this flag must be transitioned into the D3D12_RESOURCE_STATE_INDIRECT_ARGUMENT resource state. D3D12_RESOURCE_STATE_INDIRECT_ARGUMENT isn't included in the D3D12_RESOURCE_STATE_GENERIC_READ combination resource state on the Microsoft GDK Game OS.   


On the Microsoft GDK Game OS, D3D12_RESOURCE_STATE_GENERIC_READ is declared as follows:   

```cpp
D3D12_RESOURCE_STATE_GENERIC_READ =
    D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER |
    D3D12_RESOURCE_STATE_INDEX_BUFFER |
    D3D12_RESOURCE_STATE_COPY_SOURCE |
    D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE |
    D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE  
```


In contrast, on Direct3D 12/PC, D3D12_RESOURCE_STATE_GENERIC_READ is declared to include D3D12_RESOURCE_STATE_INDIRECT_ARGUMENT, in addition to the previously mentioned values.   


For more information, see [D3D12_RESOURCE_FLAGS](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/enums/d3d12_resource_flags) and [D3D12_RESOURCE_STATES](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/enums/d3d12_resource_states).   

<a id="resource_barriers"></a>



## Resource barriers  


A resource barrier notifies the driver that synchronization of multiple accesses to a single resource might be required, such as synchronizing reading and writing to the same texture.   


The Microsoft GDK Game OS GXDK version of [ID3D12GraphicsCommandList::ResourceBarrier](https://docs.microsoft.com/windows/win32/api/).aspx) supports the combination of D3D12_RESOURCE_STATE_COPY_SOURCE and D3D12_RESOURCE_STATE_COPY_DEST flags, so that intra-resource copies are supported. Intra-resource copies are where the source and destination are in the same subresource of the same resource.   

   *  [APIs for resource barriers](#ID4EFGAC)  
   *  [Resource barriers on usage transitions](#ID4EHHAC)  
   *  [Working directly with compressed resources](#ID4EFIAC)  
   *  [Barriers for transitioning between usage states that do and don't include write access](#ID4EQJAC)  


<a id="ID4EFGAC"></a>



### APIs for resource barriers  

  

On the Microsoft GDK Game OS, resource barriers are implemented by calling the following methods.   

   *  **ID3D12GraphicsCommandList::ResourceBarrier**. This method notifies the driver that it needs to synchronize multiple accesses to resources. This method is documented in detail (for usage on the PC) on Microsoft Docs: [ID3D12GraphicsCommandList::ResourceBarrier](https://docs.microsoft.com/windows/win32/api/).aspx). Xbox-only methods of [ID3D12GraphicsCommandList](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12graphicscommandlist/id3d12graphicscommandlist) are documented in the GDK.   
   *  [ID3D12XboxDmaCommandList::ResourceBarrier](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12xboxdmacommandlist/methods/id3d12xboxdmacommandlist_resourcebarrier)  

<a id="ID4EHHAC"></a>



### Resource barriers on usage transitions  


On Windows PC, resource barriers can perform conservative GPU idles and flushing/invalidation of caches. In contrast, on the Microsoft GDK Game OS, resource barriers perform conservative synchronization, invalidation, and decompression on usage transitions.   


As part of this difference, there are recommended, but not essential, Xbox-specific resource creation flags.   

   *  D3D12XBOX_RESOURCE_FLAG_PREFER_INDEX_BUFFER  
   *  D3D12XBOX_RESOURCE_FLAG_PREFER_INDIRECT_BUFFER  
   *  D3D12XBOX_RESOURCE_FLAG_PREFER_PREDICATION_BUFFER  
   *  D3D12XBOX_RESOURCE_FLAG_PREFER_STREAM_OUTPUT  
   *  D3D12XBOX_RESOURCE_FLAG_DENY_COMPRESSION_DATA  



These flags are Microsoft GDK Game OS Direct3D 12.x extensions, as [D3D12_RESOURCE_FLAGS](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/enums/d3d12_resource_flags) enumeration constants.   

<a id="ID4EFIAC"></a>



### Working directly with compressed resources  


The following resource usage types inhibit decompression on resource barrier transitions, and allow resources to be consumed in a compressed state.   

   *  D3D12XBOX_RESOURCE_STATE_PRESERVE_COMPRESSED_COLOR  
   *  D3D12XBOX_RESOURCE_STATE_PRESERVE_COMPRESSED_DEPTH  
   *  D3D12XBOX_RESOURCE_STATE_PRESERVE_COMPRESSED_STENCIL  
   *  D3D12XBOX_RESOURCE_STATE_PRESERVE_COMPRESSED_DEPTH_STENCIL  
   *  D3D12XBOX_RESOURCE_STATE_PRESERVE_INDIRECT_COLOR_CLEAR  
   *  D3D12XBOX_RESOURCE_STATE_PRESERVE_SCATTERED_COLOR_FMASK  



There's a corresponding set of PRESERVE_EXPANDED flags that, as counterparts to the PRESERVE_COMPRESSED flags, serve to keep resources in a decompressed state after a transition that would ordinarily re-enable compression on them.   

   *  D3D12XBOX_RESOURCE_STATE_PRESERVE_EXPANDED_COLOR  
   *  D3D12XBOX_RESOURCE_STATE_PRESERVE_EXPANDED_DEPTH  
   *  D3D12XBOX_RESOURCE_STATE_PRESERVE_EXPANDED_STENCIL  
   *  D3D12XBOX_RESOURCE_STATE_PRESERVE_EXPANDED_DEPTH_STENCIL  



As an example, D3D12XBOX_RESOURCE_STATE_PRESERVE_EXPANDED_COLOR could be used when switching from a read state on a multisampled resource to a D3D12_RESOURCE_STATE_RENDER_TARGET state as a means of preventing new writes to the target being stored compressed.   


Both of these sets of flags are the Microsoft GDK Game OS Direct3D 12.x extensions, as the Microsoft GDK Game OS specific [D3D12_RESOURCE_STATES](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/enums/d3d12_resource_states) enumeration constants.   

<a id="ID4EQJAC"></a>



### Barriers for transitioning between usage states that do and don't include write access  

On the Microsoft GDK Game OS, the recommended approach to performing barrier transitions, beyond the Direct3D 12/PC approach, is to identify barriers which involve transition from usage states that include write access, to usage states that don't include write access. These barriers, when performed on D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES, should be divided into a split barrier, with a BEGIN_ONLY and END_ONLY call, when independent GPU work is available for execution, as follows.   

   1. D3D12_RESOURCE_BARRIER_FLAG_BEGIN_ONLY is used to start a barrier transition in a new state (but not complete it), placing it in a temporary no-access condition.   
   1. Add the independent work to the command list.   
   1. D3D12_RESOURCE_BARRIER_FLAG_END_ONLY is used in a subsequent **ResourceBarrier** call to complete the transition and switch from the temporary no-access condition and the old state to active access in the new state.   



BEGIN/END flags can be used with the [D3D12_RESOURCE_BARRIER_TYPE_UAV](https://docs.microsoft.com/windows/win32/api/).aspx) type.   


D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES, previously mentioned, is a `#define` value for Direct3D 12.x and Direct3D 12/PC.   


See [D3D12_RESOURCE_BARRIER_FLAGS](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/enums/d3d12_resource_barrier_flags).   

<a id="ID4EWKAC"></a>



## Differences in alignment  


The row pitch alignment on the Microsoft GDK Game OS is 1024 bytes, not 512 bytes as on the PC (this is defined by setting D3D12XBOX_TEXTURE_DATA_PITCH_ALIGNMENT to 1024). Also, the requirement of the PC for buffers to be 64 KB/4 MB aligned doesn't apply to Xbox, even though validation code might still show an error if these alignments are not adhered to.  

The default alignment for constant buffers is 16 bytes, instead of the 256 bytes on PC.
This alignment is specified by the D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT constant.

<a id="ID4E4KAC"></a>



## See also  
 [d3d12x](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/d3d12_x_members)


