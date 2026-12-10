---
author: sdgmiller
title: "d3d12_x (API contents) (Xbox One family)"
description: "Reference topics for d3d12_x.h."
kindex: d3d12_x
ms.author: scotmi
ms.topic: conceptual
edited: 07/15/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# d3d12_x (Xbox One family)  


  
## Interfaces  
  
| Interface | Description |  
| --- | --- |  
| [CD3DX12_PIPELINE_STATE_STREAM_SUBOBJECT](./interfaces/cd3dx12_pipeline_state_stream_subobject/cd3dx12_pipeline_state_stream_subobject.md) | A templated helper structure used to encapsulate a pair of subobject type and subobject data as a single object suitable for a stream description. |  
| [CD3DX12XBOX_PIPELINE_STATE_STREAM_PARSE_HELPER](./interfaces/cd3dx12xbox_pipeline_state_stream_parse_helper/cd3dx12xbox_pipeline_state_stream_parse_helper.md) | Builds an internal CD3DX12_PIPELINE_STATE_STREAM object from subobject details passed into the corresponding member functions. This struct implements the ID3DX12PipelineParserCallbacks interface. |  
| [ID3D12CommandAllocator](./interfaces/ID3D12CommandAllocator/id3d12commandallocator.md) | Represents the allocations of storage for GPU commands. |  
| [ID3D12CommandQueue](./interfaces/id3d12commandqueue/id3d12commandqueue.md) | Submits command lists and synchronizes their execution. |  
| [ID3D12Debug](./interfaces/id3d12debug/id3d12debug.md) | A debug interface controls the debug settings and validates pipeline state. It can only be used if the debug layer is turned on. |  
| [ID3D12Device](./interfaces/id3d12device/id3d12device.md) | The device interface represents a virtual adapter used to create resources. |  
| [ID3D12Device3](./interfaces/id3d12device3/id3d12device3.md) | Represents a virtual adapter. This interface extends ID3D12Device2 to create pipeline state objects from pipeline state stream descriptions. |  
| [ID3D12GraphicsCommandList](./interfaces/id3d12graphicscommandlist/id3d12graphicscommandlist.md) | Encapsulates a list of graphics commands for rendering. |  
| [ID3D12GraphicsCommandList2](./interfaces/ID3D12GraphicsCommandList2/id3d12graphicscommandlist2.md) | Encapsulates a list of graphics commands for rendering, extending the interface to support writing immediate values directly to a buffer. |  
| [ID3D12PipelineState](./interfaces/id3d12pipelinestate/id3d12pipelinestate.md) | Represents the state of all currently set shaders as well as certain fixed function state objects. |  
| [ID3D12Resource](./interfaces/id3d12resource/id3d12resource.md) | Encapsulates a generalized ability of the CPU and GPU to read and write to physical memory or to heaps. Contains abstractions for organizing and manipulating simple arrays of data as well as multidimensional data optimized for shader sampling. |  
| [ID3D12XboxCounterSet](./interfaces/id3d12xboxcounterset/id3d12xboxcounterset.md) | Interface for sampling GPU hardware counters. |  
| [ID3D12XboxDmaCommandList](./interfaces/id3d12xboxdmacommandlist/id3d12xboxdmacommandlist.md) | A dedicated interface for D3D12_COMMAND_LIST_TYPE_COPY. |  
| [ID3DX12PipelineParserCallbacks](./interfaces/id3dx12pipelineparsercallbacks/id3dx12pipelineparsercallbacks.md) | An interface that represents a collection of parser and error callbacks used by the D3DX12parsePipelineStream helper function. |  
  
## Functions  
  
| Function | Description |  
| --- | --- |  
| [D3D12CreateDevice](./functions/d3d12createdevice.md) | Creates a device that represents the display adapter. |  
| [D3D12GetFlushFromResourceBarrierActionsX](./functions/d3d12getflushfromresourcebarrieractionsx.md) | Masks off compression-related activity from the specified resource barrier actions, and converts it to a set of flushes that can be passed to the ID3D12GraphicsCommandList::FlushPipelineX method. |  
| [D3D12XboxCreateDevice](./functions/d3d12xboxcreatedevice.md) | Creates a device that represents the display adapter. |  
| [D3D12XboxEnableMemoryProfiling](./functions/d3d12xboxenablememoryprofiling.md) | Enables memory profiling. |  
| [D3D12XboxGetCachedReadPointer](./functions/d3d12xboxgetcachedreadpointer.md) | Gets a cached read pointer for the specified CPU descriptor handle. |  
| [D3D12XboxGetProcessDebugFlags](./functions/d3d12xboxgetprocessdebugflags.md) | Gets the current process debug flags. |  
| [D3D12XboxGetWritePointer](./functions/d3d12xboxgetwritepointer.md) | Gets a write pointer for the specified CPU descriptor handle. |  
| [D3D12XboxInitializeDefaultComputeShaderLimits](./functions/d3d12xboxinitializedefaultcomputeshaderlimits.md) | Initializes a D3D12XBOX_COMPUTE_SHADER_LIMITS_DESC structure with default limits. |  
| [D3D12XboxInitializeDefaultGraphicsShaderLimits](./functions/d3d12xboxinitializedefaultgraphicsshaderlimits.md) | Initializes a D3D12XBOX_GRAPHICS_SHADER_LIMITS_DESC structure with default limits. |  
| [D3D12XboxInitializeDefaultTessellationParameters](./functions/d3d12xboxinitializedefaulttessellationparameters.md) | Initializes a D3D12XBOX_TESSELLATION_PARAMETERS_DESC structure with default limits. |  
| [D3D12XboxSetProcessDebugFlags](./functions/d3d12xboxsetprocessdebugflags.md) | Sets the options that will be used to debug a process. |  
| [D3D12XboxUnloadDriverModule](./functions/d3d12xboxunloaddrivermodule.md) | Unloads the currently loaded user-mode graphics driver from the process. |  
| [D3DConfigureVirtualMemory](./functions/d3dconfigurevirtualmemory.md) | Initializes Graphics memory tracking |  
  
## Structures  
  
| Structure | Description |  
| --- | --- |  
| [CD3DX12XBOX_PIPELINE_STATE_STREAM](./structs/cd3dx12xbox_pipeline_state_stream.md) | A helper structure for creating and working with graphics and compute pipeline states through a combined interface. |  
| [D3D12_FEATURE_DATA_D3D12_OPTIONS10](./structs/d3d12_feature_data_d3d12_options10.md) | Indicates the level of support that the adapter provides for variable rate shading sum combiner, and mesh shader per primitive shading rate. |  
| [D3D12_FEATURE_DATA_D3D12_OPTIONS11](./structs/d3d12_feature_data_d3d12_options11.md) | Indicates the level of support that the adapter provides for atomic Int64 on descriptor resource. |  
| [D3D12_FEATURE_DATA_D3D12_OPTIONS7](./structs/d3d12_feature_data_d3d12_options7.md) | Indicates the level of support that the adapter provides for mesh shader and sampler feedback. |  
| [D3D12_FEATURE_DATA_D3D12_OPTIONS8](./structs/d3d12_feature_data_d3d12_options8.md) | Indicates the level of support that the adapter provides for unaligned block textures. |  
| [D3D12_FEATURE_DATA_D3D12_OPTIONS9](./structs/d3d12_feature_data_d3d12_options9.md) | Indicates the level of support that the adapter provides for mesh shader pipeline stats, mesh shader full range render target array index, atomic Int64 on typed resources, atomic Int64 on group shared, derivative in mesh and amplification shaders, and WaveMMA. |  
| [D3D12_FEATURE_DATA_DISPLAYABLE](./structs/d3d12_feature_data_displayable.md) | This feature is currently in preview. |  
| [D3D12_FEATURE_DATA_PROTECTED_RESOURCE_SESSION_SUPPORT](./structs/d3d12_feature_data_protected_resource_session_support.md) | Indicates the level of support for protected resource sessions. |  
| [D3D12_FEATURE_DATA_PROTECTED_RESOURCE_SESSION_TYPE_COUNT](./structs/d3d12_feature_data_protected_resource_session_type_count.md) | Indicates a count of protected resource session types. |  
| [D3D12_FEATURE_DATA_PROTECTED_RESOURCE_SESSION_TYPES](./structs/d3d12_feature_data_protected_resource_session_types.md) | Indicates a list of protected resource session types. |  
| [D3D12_GRAPHICS_PIPELINE_STATE_DESC](./structs/d3d12_graphics_pipeline_state_desc.md) | Describes a graphics-pipeline state object. |  
| [D3D12_INDIRECT_ARGUMENT_DESC](./structs/d3d12_indirect_argument_desc.md) | Describes an indirect argument (an indirect parameter) for use with a command signature. |  
| [D3D12XBOX_COMMAND_LIST_DESC](./structs/d3d12xbox_command_list_desc.md) | Description of the command list, including Xbox-specific extensions. |  
| [D3D12XBOX_COMMAND_QUEUE_DESC](./structs/d3d12xbox_command_queue_desc.md) | Xbox-specific description of the command queue. |  
| [D3D12XBOX_COMPONENT_PLACED_ADDRESSES](./structs/d3d12xbox_component_placed_addresses.md) | A union used by ID3D12Device::CreateComponentPlacedResourceX. |  
| [D3D12XBOX_COMPUTE_SHADER_LIMITS_DESC](./structs/d3d12xbox_compute_shader_limits_desc.md) | Describes limits for a compute shader. |  
| [D3D12XBOX_COUNTER_DATA](./structs/d3d12xbox_counter_data.md) | Data returned by sampling a set of simultaneously active GPU hardware counters. |  
| [D3D12XBOX_COUNTER_SET_DESC](./structs/d3d12xbox_counter_set_desc.md) | Describes a collection of GPU hardware counters which can be sampled at one time. |  
| [D3D12XBOX_CREATE_DEVICE_PARAMETERS](./structs/d3d12xbox_create_device_parameters.md) | Specifies the parameters used during the creation of a device on Xbox hardware. |  
| [D3D12XBOX_DCC_OPTIONS](./structs/d3d12xbox_dcc_options.md) | Establishes the DCC configuration options for a resource description. |  
| [D3D12XBOX_DEPTH_STENCIL_OPTIONS_DESC](./structs/d3d12xbox_depth_stencil_options_desc.md) | Describes depth stencil settings in graphics pipeline state. |  
| [D3D12XBOX_DERIVED_COMPUTE_STATE_DESC](./structs/d3d12xbox_derived_compute_state_desc.md) | Describes a derived compute-pipeline state object. The new pipeline state object is derived from an existing pipeline state object. |  
| [D3D12XBOX_DERIVED_GRAPHICS_STATE_DESC](./structs/d3d12xbox_derived_graphics_state_desc.md) | Describes a derived graphics-pipeline state object, which can be a D3D12_DEPTH_STENCIL_DESC, D3D12_RASTERIZER_DESC, D3D12_BLEND_DESC, or SampleMask. |  
| [D3D12XBOX_DESCRIPTOR_BUFFER_VIEW](./structs/d3d12xbox_descriptor_buffer_view.md) | Don't use; internal use only. An opaque structure for the Xbox One&ndash;native GPU buffer descriptor. |  
| [D3D12XBOX_DESCRIPTOR_PIPELINE_STATE](./structs/d3d12xbox_descriptor_pipeline_state.md) | The command processor packet descriptor for setting a pipeline state object. |  
| [D3D12XBOX_DESCRIPTOR_SAMPLER_STATE](./structs/d3d12xbox_descriptor_sampler_state.md) | Don't use; internal use only. An opaque structure for the Xbox One&ndash;native binding descriptor for sampler state. |  
| [D3D12XBOX_DESCRIPTOR_TEXTURE_VIEW](./structs/d3d12xbox_descriptor_texture_view.md) | Don't use; internal use only. An opaque structure for the Xbox One&ndash;native texture view descriptor. |  
| [D3D12XBOX_DESCRIPTOR_UNORDERED_ACCESS_VIEW](./structs/d3d12xbox_descriptor_unordered_access_view.md) | Don't use; internal use only. An opaque structure for the Xbox One&ndash;native UAV (unordered access view) descriptor. |  
| [D3D12XBOX_DESERIALIZE_COMPUTE_PIPELINE_STATE](./structs/d3d12xbox_deserialize_compute_pipeline_state.md) | Defines how to deserialize compute-pipeline state objects. |  
| [D3D12XBOX_DESERIALIZE_GRAPHICS_PIPELINE_STATE](./structs/d3d12xbox_deserialize_graphics_pipeline_state.md) | Contains information for deserializing a previously serialized graphics-pipeline state object. |  
| [D3D12XBOX_DESERIALIZE_SHADER](./structs/d3d12xbox_deserialize_shader.md) | Contains information about deserializing a previously serialized shader, including GPU instructions and metadata. |  
| [D3D12XBOX_DISPATCH_ARGUMENTS](./structs/d3d12xbox_dispatch_arguments.md) | Arguments to a call to the compute pipeline. |  
| [D3D12XBOX_DISPLAY_STATISTICS](./structs/d3d12xbox_display_statistics.md) | Defines the statistics related to frame display. |  
| [D3D12XBOX_EXTENDED_COMPUTE_PIPELINE_STATE_DESC](./structs/d3d12xbox_extended_compute_pipeline_state_desc.md) | Specifies the type of a structure stored in an extended compute-pipeline state object. |  
| [D3D12XBOX_EXTENDED_GRAPHICS_PIPELINE_STATE_DESC](./structs/d3d12xbox_extended_graphics_pipeline_state_desc.md) | Extended graphics pipeline state description. |  
| [D3D12XBOX_FRAME_EVENT_STATISTICS](./structs/d3d12xbox_frame_event_statistics.md) | Defines statistics related to a scheduled frame event. |  
| [D3D12XBOX_FRAME_INTERVAL_STATISTICS](./structs/d3d12xbox_frame_interval_statistics.md) | Defines the statistics related to the interval established for the frame. |  
| [D3D12XBOX_FRAME_STATISTICS](./structs/d3d12xbox_frame_statistics.md) | Defines a group of frame statistics. |  
| [D3D12XBOX_GPU_HARDWARE_CONFIGURATION](./structs/d3d12xbox_gpu_hardware_configuration.md) | Contains the GPU clock frequency. |  
| [D3D12XBOX_GRAPHICS_SHADER_LIMITS_DESC](./structs/d3d12xbox_graphics_shader_limits_desc.md) | Defines a graphics shader's limits. |  
| [D3D12XBOX_HISTENCIL_COMPARE_STATE](./structs/d3d12xbox_histencil_compare_state.md) | Stores the state of a comparison, to control how the comparison is done. |  
| [D3D12XBOX_HISTENCIL_CONTROL](./structs/d3d12xbox_histencil_control.md) | Specifies the first and second comparisons to perform. |  
| [D3D12XBOX_INPUT_STATISTICS](./structs/d3d12xbox_input_statistics.md) | Defines the statistics related to the input queries for a frame. |  
| [D3D12XBOX_MSAA_CENTROID_PRIORITIES](./structs/d3d12xbox_msaa_centroid_priorities.md) | Describes multisampling antialiasing centroid priorities. |  
| [D3D12XBOX_MSAA_PARAMETERS](./structs/d3d12xbox_msaa_parameters.md) | Controls the settings in the depth block for multisampling antialiasing (MSAA). |  
| [D3D12XBOX_MSAA_SAMPLE_LOCATIONS](./structs/d3d12xbox_msaa_sample_locations.md) | Describes multisample antialias sample locations. |  
| [D3D12XBOX_OCCLUSION_QUERY_CONTROL](./structs/d3d12xbox_occlusion_query_control.md) | Settings for ID3D12GraphicsCommandList::SetOcclusionQueryControlX. |  
| [D3D12XBOX_PAGE_MAPPING_BATCH](./structs/d3d12xbox_page_mapping_batch.md) | Describes one or more memory page ranges to be mapped into the GPU virtual address space. |  
| [D3D12XBOX_PAGE_MAPPING_RANGE](./structs/d3d12xbox_page_mapping_range.md) | Describes a page-mapping range. |  
| [D3D12XBOX_PIXEL_SHADER_OPTIONS_DESC](./structs/d3d12xbox_pixel_shader_options_desc.md) | Describes pixel shader options. |  
| [D3D12XBOX_PREDICATION_BUFFER_VIEW](./structs/d3d12xbox_predication_buffer_view.md) | Describes a predication-buffer view. |  
| [D3D12XBOX_PRESENT_DESC_TITLE_PERFORMANCE_OVERLAY](./structs/d3d12xbox_present_desc_title_performance_overlay.md) | Defines the extended present desc for title performance overlay. |  
| [D3D12XBOX_PRESENT_DESC](./structs/d3d12xbox_present_desc.md) | Defines an extended configuration of the presentation to be performed by ID3D12CommandQueue::PresentX. |  
| [D3D12XBOX_PRESENT_PARAMETERS](./structs/d3d12xbox_present_parameters.md) | Configures the presentation to be performed by ID3D12CommandQueue::PresentX. |  
| [D3D12XBOX_PRESENT_PLANE_DESC](./structs/d3d12xbox_present_plane_desc.md) | Defines an extended plane configuration for the presentation to be performed by ID3D12CommandQueue::PresentX. |  
| [D3D12XBOX_PRESENT_PLANE_PARAMETERS](./structs/d3d12xbox_present_plane_parameters.md) | Configures a presentation plane for composition with ID3D12CommandQueue::PresentX. |  
| [D3D12XBOX_PRESENT_STATISTICS](./structs/d3d12xbox_present_statistics.md) | Defines the statistics related to frame presentation. |  
| [D3D12XBOX_QUERY_PREDICATION_STATUS](./structs/d3d12xbox_query_predication_status.md) | Do not use. Predication status queries are not supported. |  
| [D3D12XBOX_RENDER_STATISTICS](./structs/d3d12xbox_render_statistics.md) | Defines the statistics related to frame rendering. |  
| [D3D12XBOX_RESOURCE_DESC](./structs/d3d12xbox_resource_desc.md) | Describes a resource such as a texture. |  
| [D3D12XBOX_SAMPLER_DESC](./structs/d3d12xbox_sampler_desc.md) | Describes a sampler state. |  
| [D3D12XBOX_SCHEDULE_FRAME_OBJECT_LIST](./structs/d3d12xbox_schedule_frame_object_list.md) | Defines an ancillary set of kernel synchronization events to be signalled with an event scheduled through ID3D12Device::ScheduleFrameEventX. |  
| [D3D12XBOX_SERIALIZE_COMPUTE_PIPELINE_STATE](./structs/d3d12xbox_serialize_compute_pipeline_state.md) | Contains information for deserializing a previously serialized compute-pipeline state object. |  
| [D3D12XBOX_SERIALIZE_GRAPHICS_PIPELINE_STATE](./structs/d3d12xbox_serialize_graphics_pipeline_state.md) | Information for serializing a graphics Pipeline State Object. |  
| [D3D12XBOX_SERIALIZE_SHADER](./structs/d3d12xbox_serialize_shader.md) | Information for serializing a shader. This includes GPU instructions and metadata. |  
| [D3D12XBOX_SHADER_RESOURCE_VIEW_DESC](./structs/d3d12xbox_shader_resource_view_desc.md) | Describes a shader resource view (SRV). |  
| [D3D12XBOX_TESSELLATION_PARAMETERS_DESC](./structs/d3d12xbox_tessellation_parameters_desc.md) | Describes tessellation parameters. |  
| [D3D12XBOX_UNORDERED_ACCESS_VIEW_DESC](./structs/d3d12xbox_unordered_access_view_desc.md) | Descriptor for an unordered access view (UAV). |  
| [D3D12XBOX_VIEW_RECT](./structs/d3d12xbox_view_rect.md) | Defines a view rectangle in normalized floating-point coordinates. |  
| [D3D12XBOX_WAIT_FRAME_OBJECT_LIST](./structs/d3d12xbox_wait_frame_object_list.md) | Defines an ancillary set of kernel synchronization objects to be included in a wait executed by ID3D12Device::WaitFrameEventX. |  
| [D3D12XboxPutBuffer](./structs/d3d12xboxputbuffer.md) | Structure for managing the writing of GPU commands to the current command buffer segment. |  
  
## Enumerations  
  
| Enumeration | Description |  
| --- | --- |  
| [D3D12_BUFFER_SRV_FLAGS](./enums/d3d12_buffer_srv_flags.md) | Identifies how to view a buffer resource. |  
| [D3D12_BUFFER_UAV_FLAGS](./enums/d3d12_buffer_uav_flags.md) | Identifies unordered-access view options for a buffer resource. |  
| [D3D12_COMMAND_LIST_TYPE](./enums/d3d12_command_list_type.md) | Specifies the type of a command list. |  
| [D3D12_COMMAND_QUEUE_FLAGS](./enums/d3d12_command_queue_flags.md) | Specifies the flags used to create a command queue. |  
| [D3D12_DESCRIPTOR_HEAP_FLAGS](./enums/d3d12_descriptor_heap_flags.md) | Specifies the options for a descriptor heap. |  
| [D3D12_HEAP_FLAGS](./enums/d3d12_heap_flags.md) | Specifies heap options, such as whether the heap can contain textures, and whether resources are shared across adapters. |  
| [D3D12_INDEX_BUFFER_STRIP_CUT_VALUE](./enums/d3d12_index_buffer_strip_cut_value.md) | When the triangle strip primitive topology is used, vertex positions are interpreted as vertices of a continuous triangle strip. The special index value, called the cut index value, represents the desire to have a discontinuity in the strip. |  
| [D3D12_INDIRECT_ARGUMENT_TYPE](./enums/d3d12_indirect_argument_type.md) | Argument types for indirect parameters, used for the D3D12_INDIRECT_ARGUMENT_DESC structure. |  
| [D3D12_MESH_SHADER_TIER](./enums/d3d12_mesh_shader_tier.md) | Defines constants that specify mesh and amplification shader support. |  
| [D3D12_PIPELINE_STATE_FLAGS](./enums/d3d12_pipeline_state_flags.md) | Specifies flags that control the placement of data produced by the geometry shader and tessellation, including whether geometry shader data is stored offchip or onchip, and whether tessellation data is stored offchip or onchip. |  
| [D3D12_PIPELINE_STATE_SUBOBJECT_TYPE](./enums/d3d12_pipeline_state_subobject_type.md) | Specifies the type of a sub-object in a pipeline state stream description. |  
| [D3D12_PRIMITIVE_TOPOLOGY_TYPE](./enums/d3d12_primitive_topology_type.md) | Specifies how the pipeline interprets geometry or hull shader input primitives. |  
| [D3D12_QUERY_HEAP_TYPE](./enums/d3d12_query_heap_type.md) | Specifies the type of query heap to create. |  
| [D3D12_QUERY_TYPE](./enums/d3d12_query_type.md) | Specifies the type of a query. |  
| [D3D12_RESOURCE_BARRIER_FLAGS](./enums/d3d12_resource_barrier_flags.md) | Flags for setting a resource barrier. |  
| [D3D12_RESOURCE_DIMENSION](./enums/d3d12_resource_dimension.md) | Identifies the type of the resource being used. |  
| [D3D12_RESOURCE_FLAGS](./enums/d3d12_resource_flags.md) | Identifies options for resources. |  
| [D3D12_RESOURCE_STATES](./enums/d3d12_resource_states.md) | Specifies the state of a resource in relation to how the resource is being used. |  
| [D3D12_ROOT_SIGNATURE_FLAGS](./enums/d3d12_root_signature_flags.md) | Specifies options for root signature layout. |  
| [D3D12_SAMPLER_FEEDBACK_TIER](./enums/d3d12_sampler_feedback_tier.md) | Defines constants that specify sampler feedback support. |  
| [D3D12_SHARED_RESOURCE_COMPATIBILITY_TIER](./enums/d3d12_shared_resource_compatibility_tier.md) | Defines constants that specify a cross-API sharing support tier. |  
| [D3D12_SRV_DIMENSION](./enums/d3d12_srv_dimension.md) | Identifies the type of the resource that will be viewed as a shader resource. |  
| [D3D12_STENCIL_OP](./enums/d3d12_stencil_op.md) | Identifies the stencil operations that can be performed during depth-stencil testing. |  
| [D3D12_TEXTURE_ADDRESS_MODE](./enums/d3d12_texture_address_mode.md) | Specifies the technique for resolving texture coordinates that are outside the boundaries of a texture. |  
| [D3D12_TEXTURE_LAYOUT](./enums/d3d12_texture_layout.md) | Specifies the options for texture layouts. On Xbox, this enumeration includes the D3D12XBOX_ extension members. |  
| [D3D12_WAVE_MMA_TIER](./enums/d3d12_wave_mma_tier.md) | Defines constants that specify a level of support for WaveMMA (wave_matrix) operations. |  
| [D3D12XBOX_COMMAND_ALLOCATOR_CALLBACK_FLAGS](./enums/d3d12xbox_command_allocator_callback_flags.md) | Flags used in conjunction with the Xbox extension to override default Command Allocator functionality. |  
| [D3D12XBOX_COMMAND_LIST_FLAGS](./enums/d3d12xbox_command_list_flags.md) | Flags for specifying the options for creating command lists. |  
| [D3D12XBOX_COMMAND_LIST_RESET_FLAGS](./enums/d3d12xbox_command_list_reset_flags_x.md) | Flags for use with the [ID3D12GraphicsCommandList2::ResetX](./interfaces/ID3D12GraphicsCommandList2/id3d12graphicscommandlist2.md) API. |  
| [D3D12XBOX_COMMAND_QUEUE_PRIORITY](./enums/d3d12xbox_command_queue_priority.md) | Specifies the values of the command queue priority. |  
| [D3D12XBOX_COMPRESSION_STATE_FLAGS](./enums/d3d12xbox_compression_state_flags.md) | Enable or disable color compression on render target resources, and depth and/or stencil on depth target resources. |  
| [D3D12XBOX_COPY_FLAGS](./enums/d3d12xbox_copy_flags.md) | Flags for controlling the copying into or filling of memory. |  
| [D3D12XBOX_CREATE_DEVICE_FLAGS](./enums/d3d12xbox_create_device_flags.md) | Defines flags that are used to create a device. |  
| [D3D12XBOX_DATA_FORMAT](./enums/d3d12xbox_data_format.md) | Defines the names of various data formats. |  
| [D3D12XBOX_DCC_COLOR_TRANSFORM](./enums/d3d12xbox_dcc_color_transform.md) | The color transformation to be performed before Delta Color Compression is applied. |  
| [D3D12XBOX_DCC_COMPRESSION_LEVEL](./enums/d3d12xbox_dcc_compression_level.md) | Establishes the maximum unit size for Delta Color Compression (DCC). |  
| [D3D12XBOX_DEBUG_FILTER_FLAGS](./enums/d3d12xbox_debug_filter_flags.md) | A set of flags that specify the actions to be taken in response to a specified validation error. |  
| [D3D12XBOX_DEBUG_FLAGS](./enums/d3d12xbox_debug_flags.md) | Specifies the flags used to perform debugging on Xbox One. |  
| [D3D12XBOX_DERIVED_COMPUTE_STATE_TYPE](./enums/d3d12xbox_derived_compute_state_type.md) | Specifies the type of a structure stored in a derived compute state object. |  
| [D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE](./enums/d3d12xbox_derived_graphics_state_type.md) | The type of a derived graphics-pipeline state object. |  
| [D3D12XBOX_DISPATCH_FLAGS](./enums/d3d12xbox_dispatch_flags.md) | Flags for controlling ID3D12GraphicsCommandList.DispatchX. |  
| [D3D12XBOX_EXECUTE_COMMAND_LIST_FLAGS](./enums/d3d12xbox_execute_command_list_flags_x.md) | Flags to be used with the ExecuteCommandLists2X API. |  
| [D3D12XBOX_EXTENDED_COMPUTE_PIPELINE_STATE_TYPE](./enums/d3d12xbox_extended_compute_pipeline_state_type.md) | Specifies the type of a structure stored in an extended compute state object. |  
| [D3D12XBOX_EXTENDED_GRAPHICS_PIPELINE_STATE_TYPE](./enums/d3d12xbox_extended_graphics_pipeline_state_type.md) | Specifies the type of a structure stored in an extended graphics-pipeline state object. |  
| [D3D12XBOX_FLUSH](./enums/d3d12xbox_flush.md) | Specifies flags that control ID3D12GraphicsCommandList::FlushPipelineX and ID3D12CommandQueue::SignalX. |  
| [D3D12XBOX_FRAME_EVENT_STATISTICS_FLAGS](./enums/d3d12xbox_frame_event_statistics_flags.md) | Specifies the status of a frame event statistics report. |  
| [D3D12XBOX_FRAME_EVENT_TYPE](./enums/d3d12xbox_frame_event_type.md) | Specifies the type of an event, for the purposes of frame scheduling. |  
| [D3D12XBOX_FRAME_INTERVAL_FLAGS](./enums/d3d12xbox_frame_interval_flags.md) | Specifies the options for providing additional control over the established frame interval. |  
| [D3D12XBOX_FRAME_PIPELINE_TOKEN](./enums/d3d12xbox_frame_pipeline_token.md) | Defines an identifier for a frame as it passes through the graphics pipeline: from origin and input sampling, to presentation. |  
| [D3D12XBOX_FRAME_STATISTICS_TYPE](./enums/d3d12xbox_frame_statistics_type.md) | Specifies the types of frame statistics to be returned when GetFrameStatisticsX is called. |  
| [D3D12XBOX_GDS_OPERATION](./enums/d3d12xbox_gds_operation.md) | Specifies the read and write operations for Global Data Share (GDS). |  
| [D3D12XBOX_HARDWARE_VERSION](./enums/d3d12xbox_hardware_version.md) | Represents the hardware versions in the Xbox One family of devices. |  
| [D3D12XBOX_HISTENCIL_COMPARE_FUNCTION](./enums/d3d12xbox_histencil_compare_function.md) | Specifies how to interpret the result of the COMPARE function. |  
| [D3D12XBOX_NUMBER_FORMAT](./enums/d3d12xbox_number_format.md) | Defines the names of various number formats. Used by the `D3D12XBOX_SHADER_RESOURCE_VIEW_DESC` structure. |  
| [D3D12XBOX_OCCLUSION_QUERY_CONTROL_COUNT_FLAG](./enums/d3d12xbox_occlusion_query_control_count_flag.md) | Flags for controlling which samples to count, such as whether to count the samples that passed or failed the depth or stencil test. |  
| [D3D12XBOX_ORDERED_APPEND_SHADER_STAGE](./enums/d3d12xbox_ordered_append_shader_stage.md) | Associates an Ordered Append counter with a shader stage. Only Compute Shader is currently supported. |  
| [D3D12XBOX_PAGE_MAPPING_FLAGS](./enums/d3d12xbox_page_mapping_flags.md) | Flags that specify additional details about how pages are to be mapped by methods such as ID3D12CommandQueue::CopyPageMappingsX. |  
| [D3D12XBOX_PAGE_MAPPING_RANGE_TYPE](./enums/d3d12xbox_page_mapping_range_type.md) | Specifies the purpose of a page mapping range. |  
| [D3D12XBOX_PIX_CAPTURE_FLAGS](./enums/d3d12xbox_pix_capture_flags.md) | Flags for controlling the kind of information captured for analysis, such as whether information is captured from all engines. |  
| [D3D12XBOX_PIXEL_SHADER_OPTION_CONSERVATIVE_Z_EXPORT](./enums/d3d12xbox_pixel_shader_option_conservative_z_export.md) | Forces Z exports to be less than or greater than the source Z value, DB_SHADER_CONTROL.CONSERVATIVE_Z_EXPORT. |  
| [D3D12XBOX_PIXEL_SHADER_OPTION_DEPTH_BEFORE_SHADER](./enums/d3d12xbox_pixel_shader_option_depth_before_shader.md) | Provides settings for the DB_SHADER_CONTROL.DEPTH_BEFORE_SHADER register, for controlling the timing of pixel shader depth testing. |  
| [D3D12XBOX_PIXEL_SHADER_OPTION_EXEC_ON_HIER_FAIL](./enums/d3d12xbox_pixel_shader_option_exec_on_hier_fail.md) | Provides settings for the DB_SHADER_CONTROL.EXEC_ON_HIER_FAIL register, for controlling pixel shader depth testing. |  
| [D3D12XBOX_PIXEL_SHADER_OPTION_EXEC_ON_NOOP](./enums/d3d12xbox_pixel_shader_option_exec_on_noop.md) | Setting that controls pixel shader depth testing (DB_SHADER_CONTROL. EXEC_ON_NOOP). |  
| [D3D12XBOX_PIXEL_SHADER_OPTION_OUT_OF_ORDER_RASTERIZATION](./enums/d3d12xbox_pixel_shader_option_out_of_order_rasterization.md) | Establishes the level of Out-of-Order (OoO) rasterization. |  
| [D3D12XBOX_PIXEL_SHADER_OPTION_PER_SAMPLE_ITERATION](./enums/d3d12xbox_pixel_shader_option_per_sample_iteration.md) | Provides settings for the PA_SC_MODE_CNTL_1.PS_ITER_SAMPLE register, for controlling per-sample execution of the pixel shader. |  
| [D3D12XBOX_PIXEL_SHADER_OPTION_TEXKILL](./enums/d3d12xbox_pixel_shader_option_texkill.md) | Provides settings for DB_SHADER_CONTROL.KILL_ENABLE, which controls a pixel shader's ability to kill pixels. |  
| [D3D12XBOX_PIXEL_SHADER_OPTION_ZORDER](./enums/d3d12xbox_pixel_shader_option_zorder.md) | Provides settings for the DB_SHADER_CONTROL.Z_ORDER register  that controls pixel shader depth testing. |  
| [D3D12XBOX_PREFETCH_MEMORY_FLAGS](./enums/d3d12xbox_prefetch_memory_flags.md) | Provides flags for controlling prefetch memory operations. |  
| [D3D12XBOX_PREFETCH_PIPELINE_STATE_FLAGS](./enums/d3d12xbox_prefetch_pipeline_state_flags.md) | Provides flags that specify which shaders from the pipeline state object are to be retrieved for pipeline prefetch operations. |  
| [D3D12XBOX_PRESENT_DESC_TYPE](./enums/d3d12xbox_present_desc_type.md) | Provides identifiers for the type of an extended presentation description. |  
| [D3D12XBOX_PRESENT_FLAGS](./enums/d3d12xbox_present_flags.md) | Specifies the presentation options that [PresentX](./interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx.md) uses to display resources.. |  
| [D3D12XBOX_PRESENT_PLANE_DESC_TYPE](./enums/d3d12xbox_present_plane_desc_type.md) | Identifier of the type of an extended plane presentation description. |  
| [D3D12XBOX_PRESENT_PLANE_FLAGS](./enums/d3d12xbox_present_plane_flags.md) | Provides composition options for the presentation plane. |  
| [D3D12XBOX_PRESENT_PLANE_SCALE_FILTER](./enums/d3d12xbox_present_plane_scale_filter.md) | Scale filter selection for upsampling from a source plane resource to a destination display. |  
| [D3D12XBOX_PROCESS_DEBUG_FLAGS](./enums/d3d12xbox_process_debug_flags.md) | Defines the flags used to debug a process. |  
| [D3D12XBOX_REGISTER_PAGE_POOL_FLAGS](./enums/d3d12xbox_register_page_pool_flags.md) | Flags to be used with the RegisterPagePool2X API |  
| [D3D12XBOX_REPORT_GPU_HANG_FLAGS](./enums/d3d12xbox_report_gpu_hang_flags.md) | Defines options to use when reporting a GPU hang. |  
| [D3D12XBOX_RESOURCE_BARRIER_ACTIONS](./enums/d3d12xbox_resource_barrier_actions.md) | Defines resource barrier actions. Each member is an action that will or might result from calling ID3D12XboxDmaCommandList::ResourceBarrier. |  
| [D3D12XBOX_SAMPLER_FLAGS](./enums/d3d12xbox_sampler_flags.md) | Sampler flags for creating a sampler description. |  
| [D3D12XBOX_SCHEDULE_FRAME_EVENT_FLAGS](./enums/d3d12xbox_schedule_frame_event_flags.md) | Specifies the scheduling options for ID3D12Device::ScheduleFrameEventX. |  
| [D3D12XBOX_SERIALIZE_FLAGS](./enums/d3d12xbox_serialize_flags.md) | Flags to control serializing Pipeline State objects. |  
| [D3D12XBOX_SHADER_CS_SIMD_WALK_ALGORITHM](./enums/d3d12xbox_shader_cs_simd_walk_algorithm.md) | Specifies the algorithm the SIMD (Single Instruction Multiple Data) processes are to use for each Compute Unit (CU). |  
| [D3D12XBOX_SHADER_STAGE](./enums/d3d12xbox_shader_stage.md) | Specifies a shader stage. |  
| [D3D12XBOX_SHADER_UNIT_DISABLE_FLAGS](./enums/d3d12xbox_shader_unit_disable_flags.md) | Disables compute units (CUs) from specific shaders. |  
| [D3D12XBOX_TEXTURE_FILTER_MODE](./enums/d3d12xbox_texture_filter_mode.md) | Specifies the texture filter mode to use in a sampler description. |  
| [D3D12XBOX_TEXTURE_MIP_FILTER](./enums/d3d12xbox_texture_mip_filter.md) | Specifies the texture MIP filtering that will be used in a sampler description. |  
| [D3D12XBOX_TEXTURE_XY_FILTER](./enums/d3d12xbox_texture_xy_filter.md) | Specifies the XY texture filtering to use in a sampler description. |  
| [D3D12XBOX_TEXTURE_Z_FILTER](./enums/d3d12xbox_texture_z_filter.md) | Specifies the texture Z filter to be used in a sampler description. |  
| [D3D12XBOX_WAIT_FLAGS](./enums/d3d12xbox_wait_flags.md) | Flags for selecting the engine used to perform a wait. |  
| [D3D12XBOX_WAIT_FRAME_EVENT_FLAGS](./enums/d3d12xbox_wait_frame_event_flags.md) | Specifies event-wait options. |  
| [D3D12XBOX_WRITE_VALUE_BOP_FLAGS](./enums/d3d12xbox_write_value_bop_flags.md) | Flags for controlling methods such as ID3D12GraphicsCommandList::Write64BitValueBottomOfPipeX. |  
| [D3D12XBOX_WRITE_VALUE_TOP_FLAGS](./enums/d3d12xbox_write_value_top_flags.md) | Flags that control GPU timestamp writebacks to Top Of Pipe. |  
