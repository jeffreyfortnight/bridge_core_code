---
author: sdgmiller
title: "d3d12_xs (API contents) (Xbox Series consoles)"
description: "Reference topics for d3d12_xs.h."
kindex: d3d12_xs
ms.author: xgdev
ms.topic: conceptual
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# d3d12_xs (Xbox Series consoles)  



  
## Interfaces  
  
| Interface | Description |  
| --- | --- |  
| [ID3D10Blob](./interfaces/ID3D10Blob/id3d10blob.md) | This interface is used to return arbitrary-length data. |  
| [ID3D12CommandQueue](./interfaces/ID3D12CommandQueue/id3d12commandqueue_xs.md) | Submits command lists and synchronizes their execution. |  
| [ID3D12Device11](./interfaces/ID3D12Device11/id3d12device11.md) | Represents a virtual adapter. This interface extends `ID3D12Device10`. |  
| [ID3D12Device6](./interfaces/ID3D12Device6/id3d12device6.md) | Represents a virtual adapter. This interface extends `ID3D12Device5`. |  
| [ID3D12Device7](./interfaces/ID3D12Device7/id3d12device7.md) | Represents a virtual adapter. This interface extends `ID3D12Device6`. |  
| [ID3D12Device8](./interfaces/ID3D12Device8/id3d12device8.md) | Represents a virtual adapter. This interface extends `ID3D12Device7`. |  
| [ID3D12GraphicsCommandList](./interfaces/ID3D12GraphicsCommandList/id3d12graphicscommandlist_xs.md) | Encapsulates a list of graphics commands for rendering. |  
| [ID3D12GraphicsCommandList4](./interfaces/ID3D12GraphicsCommandList4/id3d12graphicscommandlist4.md) | Encapsulates a list of graphics commands for rendering. This interface extends ID3D12GraphicsCommandList3. |  
| [ID3D12GraphicsCommandList5](./interfaces/ID3D12GraphicsCommandList5/id3d12graphicscommandlist5.md) | Encapsulates a list of graphics commands for rendering. This interface extends ID3D12GraphicsCommandList4. |  
| [ID3D12GraphicsCommandList6](./interfaces/ID3D12GraphicsCommandList6/id3d12graphicscommandlist6.md) | Encapsulates a list of graphics commands for rendering. This interface extends ID3D12GraphicsCommandList5. |  
| [ID3D12GraphicsCommandList8](./interfaces/ID3D12GraphicsCommandList8/id3d12graphicscommandlist8.md) | TBD |  
| [ID3D12Heap1](./interfaces/ID3D12Heap1/id3d12heap1.md) | A heap is an abstraction of contiguous memory allocation, used to manage physical memory. This interface extends ID3D12Heap. |  
| [ID3D12Object](./interfaces/ID3D12Object/id3d12object.md) | An interface from which ID3D12Device and ID3D12DeviceChild inherit from. It provides methods to associate private data and annotate object names. |  
| [ID3D12PipelineState](./interfaces/ID3D12PipelineState/id3d12pipelinestate_xs.md) | Represents the state of all currently set shaders as well as certain fixed function state objects. |  
| [ID3D12Resource](./interfaces/ID3D12Resource/id3d12resource_xs.md) | Encapsulates a generalized ability of the CPU and GPU to read and write to physical memory, or heaps. |  
| [ID3D12StateObject](./interfaces/ID3D12StateObject/id3d12stateobject.md) | Represents a variable amount of configuration state, including shaders, that an application manages as a single unit and which is given to a driver atomically to process, such as compile or optimize. |  
| [ID3D12StateObjectProperties](./interfaces/ID3D12StateObjectProperties/id3d12stateobjectproperties.md) | Provides methods for getting and setting the properties of an ID3D12StateObject. |  
| [ID3DInclude](./interfaces/ID3DInclude/id3dinclude.md) | ID3DInclude is an include interface that the user implements to allow an application to call user-overridable methods for opening and closing shader #include files. |  
| [IDXGIAdapter](./interfaces/IDXGIAdapter/idxgiadapter.md) | The IDXGIAdapter interface represents a display subsystem (including one or more GPUs, DACs and video memory). |  
| [IDXGIAdapter1](./interfaces/IDXGIAdapter1/idxgiadapter1.md) | The IDXGIAdapter interface represents a display subsystem (including one or more GPUs, DACs and video memory). |  
| [IDXGIAdapter2](./interfaces/IDXGIAdapter2/idxgiadapter2.md) | The IDXGIAdapter interface represents a display subsystem (including one or more GPUs, DACs and video memory). |  
| [IDXGIDevice](./interfaces/IDXGIDevice/idxgidevice.md) | An IDXGIDevice interface implements a derived class for DXGI objects that produce image data. |  
| [IDXGIDevice1](./interfaces/IDXGIDevice1/idxgidevice1.md) | An IDXGIDevice interface implements a derived class for DXGI objects that produce image data. |  
| [IDXGIDevice2](./interfaces/IDXGIDevice2/idxgidevice2.md) | An IDXGIDevice interface implements a derived class for DXGI objects that produce image data. |  
| [IDXGIDeviceSubObject](./interfaces/IDXGIDeviceSubObject/idxgidevicesubobject.md) | Inherited from objects that are tied to the device so that they can retrieve a pointer to it. |  
| [IDXGIFactory](./interfaces/IDXGIFactory/idxgifactory.md) | An IDXGIFactory interface implements methods for generating DXGI objects (which handle full screen transitions). |  
| [IDXGIFactory1](./interfaces/IDXGIFactory1/idxgifactory1.md) | An IDXGIFactory interface implements methods for generating DXGI objects (which handle full screen transitions). |  
| [IDXGIFactory2](./interfaces/IDXGIFactory2/idxgifactory2.md) | An IDXGIFactory interface implements methods for generating DXGI objects (which handle full screen transitions). |  
| [IDXGIInfoQueue](./interfaces/IDXGIInfoQueue/idxgiinfoqueue.md) | This interface controls the debug information queue, and can only be used if the debug layer is turned on. |  
| [IDXGIObject](./interfaces/IDXGIObject/idxgiobject.md) | A base interface for all DXGI objects; `IDXGIObject` supports associating caller-defined (private data) with an object and retrieval of an interface to the parent object. |  
| [IDXGIOutput](./interfaces/IDXGIOutput/idxgioutput.md) | An `IDXGIOutput` interface represents an adapter output (such as a monitor). |  
| [IDXGISwapChain](./interfaces/IDXGISwapChain/idxgiswapchain.md) | Swap chains have been deprecated and replaced by swap resources ([D3D12_HEAP_FLAG_ALLOW_DISPLAY](../d3d12_x/enums/d3d12_heap_flags.md)) and presentation through [ID3D12CommandQueue::PresentX](../d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx.md). |  
| [IDXGISwapChain1](./interfaces/IDXGISwapChain1/idxgiswapchain1.md) | Swap chains have been deprecated and replaced by swap resources ([D3D12_HEAP_FLAG_ALLOW_DISPLAY](../d3d12_x/enums/d3d12_heap_flags.md)) and presentation through [ID3D12CommandQueue::PresentX](../d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx.md). |  
| [ID3D12DescriptorHeap](./interfaces/ID3D12DescriptorHeap/id3d12descriptorheap.md) | TBD |  
| [ID3D12RootSignature](./interfaces/ID3D12RootSignature/id3d12rootsignature.md) | TBD |  
  
## Functions  
  
| Function | Description |  
| --- | --- |  
| [D3D10CreateBlob](./functions/d3d10createblob.md) | Creates a buffer. |  
| [D3D12ConfigureVirtualMemoryX](./functions/d3d12configurevirtualmemoryx.md) | Reserves memory for and initializes the page tables for tracking graphics memory. |  
| [D3D12XboxInitializeDefaultDpbbState](./functions/d3d12xboxinitializedefaultdpbbstate.md) | Initializes the default Deferred Primitive Batch Binning (DPBB) state. |  
| [D3D12XboxMakeDefault_D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS1](./functions/d3d12xboxmakedefault_d3d12xbox_build_raytracing_acceleration_structure_params1.md) | Initializes a `D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS1` structure with default values. |  
| [D3D12XboxMakeDefault_D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS2](./functions/d3d12xboxmakedefault_d3d12xbox_build_raytracing_acceleration_structure_params2.md) | Initializes a `D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS2` structure with default values. |  
| [D3D12XboxMakeDefault_D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS3](./functions/d3d12xboxmakedefault_d3d12xbox_build_raytracing_acceleration_structure_params3.md) | Initializes a `D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS3` structure with default values. |  
| [D3D12ZeroMemoryX](./functions/d3d12zeromemoryx.md) | Zeroes the specified memory ranges. |  
  
## Structures  
  
| Structure | Description |  
| --- | --- |  
| [D3D12_DISPATCH_MESH_ARGUMENTS](./structs/d3d12_dispatch_mesh_arguments.md) | Unsupported on Xbox. |  
| [D3D12_FEATURE_DATA_D3D12_OPTIONS10](./structs/d3d12_feature_data_d3d12_options10_xs.md) | Indicates the level of support that the adapter provides for variable rate shading sum combiner, and mesh shader per primitive shading rate. |  
| [D3D12_FEATURE_DATA_D3D12_OPTIONS11](./structs/d3d12_feature_data_d3d12_options11_xs.md) | Indicates the level of support that the adapter provides for atomic Int64 on descriptor resource. |  
| [D3D12_FEATURE_DATA_D3D12_OPTIONS7](./structs/d3d12_feature_data_d3d12_options7_xs.md) | Indicates the level of support that the adapter provides for mesh shader and sampler feedback. |  
| [D3D12_FEATURE_DATA_D3D12_OPTIONS8](./structs/d3d12_feature_data_d3d12_options8_xs.md) | Indicates the level of support that the adapter provides for unaligned block textures. |  
| [D3D12_FEATURE_DATA_D3D12_OPTIONS9](./structs/d3d12_feature_data_d3d12_options9_xs.md) | Indicates whether various options are supported. |  
| [D3D12_FEATURE_DATA_DISPLAYABLE](./structs/d3d12_feature_data_displayable_xs.md) | This feature is currently in preview. |  
| [D3D12_FEATURE_DATA_PROTECTED_RESOURCE_SESSION_TYPE_COUNT](./structs/d3d12_feature_data_protected_resource_session_type_count_xs.md) | Indicates a count of protected resource session types. |  
| [D3D12_FEATURE_DATA_PROTECTED_RESOURCE_SESSION_TYPES](./structs/d3d12_feature_data_protected_resource_session_types_xs.md) | Indicates a list of protected resource session types. |  
| [D3D12_MIP_REGION](./structs/d3d12_mip_region.md) | A structure that defines the dimensions represented by one feedback texel in a feedback resource. |  
| [D3D12_PROTECTED_RESOURCE_SESSION_DESC1](./structs/d3d12_protected_resource_session_desc1.md) | Describes flags for a protected resource session, per adapter. |  
| [D3D12_RESOURCE_DESC1](./structs/d3d12_resource_desc1.md) | Describes a resource, such as a texture. |  
| [D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_BATCHED_DESC](./structs/d3d12xbox_build_raytracing_acceleration_structure_batched_desc.md) | A descriptor for batched BVH builds. Wraps a single set of parameters to the regular build call.   |  
| [D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_BATCHED_DESC2](./structs/d3d12xbox_build_raytracing_acceleration_structure_batched_desc2.md) | Extended batch build descriptor. |  
| [D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS1](./structs/d3d12xbox_build_raytracing_acceleration_structure_params1.md) | The extended set of parameters for batched builds. |  
| [D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS2](./structs/d3d12xbox_build_raytracing_acceleration_structure_params2.md) | The extended set of parameters for batched builds. |  
| [D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS3](./structs/d3d12xbox_build_raytracing_acceleration_structure_params3.md) | The extended set of parameters for batched builds. |  
| [D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETERS](./structs/d3d12xbox_compute_shader_launch_params.md) | Override parameters for compute pipeline state object launch settings. |  
| [D3D12XBOX_COMPUTE_SHADER_LIMITS_DESC](./structs/d3d12xbox_compute_shader_limits_desc_xs.md) | Set registers in the compute pipeline state to program various compute shader runtime parameters.   |  
| [D3D12XBOX_CREATE_DEVICE_PARAMETERS](./structs/d3d12xbox_create_device_parameters_xs.md) | Specifies the parameters used during the creation of a device on Xbox hardware. |  
| [D3D12XBOX_DESCRIPTOR_PIPELINE_STATE](./structs/d3d12xbox_descriptor_pipeline_state_xs.md) | The command processor packet descriptor for setting a pipeline state object. |  
| [D3D12XBOX_DESERIALIZE_GRAPHICS_PIPELINE_STATE](./structs/d3d12xbox_deserialize_graphics_pipeline_state_xs.md) | Contains information for deserializing a previously serialized graphics-pipeline state object. |  
| [D3D12XBOX_DISPATCH_MESH_X_ARGUMENTS](./structs/d3d12xbox_dispatch_mesh_x_arguments.md) | A command signature type used in Mesh Shader execute indirect calls on Xbox.   |  
| [D3D12XBOX_DISPATCH_RAYS_DESC](./structs/d3d12xbox_dispatch_rays_desc.md) | Xbox extension for D3D12_DISPATCH_RAYS_DESC |  
| [D3D12XBOX_DPBB_BREAK_BATCH_ARGUMENTS](./structs/d3d12xbox_dpbb_break_batch_arguments.md) | Xbox extension for Execute Indirect.  |  
| [D3D12XBOX_DPBB_STATE](./structs/d3d12xbox_dpbb_state.md) | Settings for Deferred Primitive Batch Binning (DPBB).   |  
| [D3D12XBOX_FLUSHPIPELINEX_ARGUMENTS](./structs/d3d12xbox_flushpipelinex_arguments.md) | Xbox extension for Execute Indirect. |  
| [D3D12XBOX_GPU_HARDWARE_CONFIGURATION](./structs/d3d12xbox_gpu_hardware_configuration_xs.md) | Contains the GPU clock frequency and hardware configuration. |  
| [D3D12XBOX_GRAPHICS_SHADER_LIMITS_DESC](./structs/d3d12xbox_graphics_shader_limits_desc_xs.md) | Defines a graphics shader's limits. |  
| [D3D12XBOX_LIVE_DEBUGGING_AMPLIFICATION_SHADER_PARAMETERS](./structs/d3d12xbox_live_debugging_amplification_shader_parameters.md) | Parameters used to specify which amplification shader to debug live |  
| [D3D12XBOX_LIVE_DEBUGGING_ANY_SHADER_PARAMETERS](./structs/d3d12xbox_live_debugging_any_shader_parameters.md) | Parameters used to specify any shader to debug live |  
| [D3D12XBOX_LIVE_DEBUGGING_COMPUTE_SHADER_PARAMETERS](./structs/d3d12xbox_live_debugging_compute_shader_parameters.md) | Parameters used to specify which compute shader to debug live |  
| [D3D12XBOX_LIVE_DEBUGGING_DOMAIN_SHADER_PARAMETERS](./structs/d3d12xbox_live_debugging_domain_shader_parameters.md) | Parameters used to specify which domain shader to debug live |  
| [D3D12XBOX_LIVE_DEBUGGING_GEOMETRY_SHADER_PARAMETERS](./structs/d3d12xbox_live_debugging_geometry_shader_parameters.md) | Parameters used to specify which geometry shader to debug live |  
| [D3D12XBOX_LIVE_DEBUGGING_GLOBAL_PARAMETERS](./structs/d3d12xbox_live_debugging_global_parameters.md) | Allows setting the type of live debugging and parameters specific to that debug type. |  
| [D3D12XBOX_LIVE_DEBUGGING_HULL_SHADER_PARAMETERS](./structs/d3d12xbox_live_debugging_hull_shader_parameters.md) | Parameters used to specify which hull shader to debug live |  
| [D3D12XBOX_LIVE_DEBUGGING_MESH_SHADER_PARAMETERS](./structs/d3d12xbox_live_debugging_mesh_shader_parameters.md) | Parameters used to specify which mesh shader to debug live |  
| [D3D12XBOX_LIVE_DEBUGGING_PARAMETERS](./structs/d3d12xbox_live_debugging_parameters.md) | Allows setting the type of live debugging and parameters specific to that debug type. |  
| [D3D12XBOX_LIVE_DEBUGGING_PIXEL_SHADER_PARAMETERS](./structs/d3d12xbox_live_debugging_pixel_shader_parameters.md) | Parameters used to specify which pixel shader to debug live |  
| [D3D12XBOX_LIVE_DEBUGGING_VERTEX_SHADER_PARAMETERS](./structs/d3d12xbox_live_debugging_vertex_shader_parameters.md) | Parameters used to specify which vertex shader to debug live |  
| [D3D12XBOX_MSAA_PARAMETERS](./structs/d3d12xbox_msaa_parameters_xs.md) | Controls the settings in the depth block for multisampling antialiasing (MSAA).  |  
| [D3D12XBOX_PRT_LOD_REPORT_DESC](./structs/d3d12xbox_prt_lod_report_desc.md) | Specifies the destination memory location and size for a PRT LOD report written by the GPU, as well as parameters controlling how the sample counters are reset as part of report generation. |  
| [D3D12XBOX_PRT_LOD_REPORT_GPU_HEADER](./structs/d3d12xbox_prt_lod_report_gpu_header.md) | Defines the hardware layout of the 8-byte header written by the GPU as part of a PRT LOD report. |  
| [D3D12XBOX_PRT_LOD_REPORT_GPU_SAMPLE](./structs/d3d12xbox_prt_lod_report_gpu_sample.md) | Specifies the destination memory location and size for a PRT LOD report written by the GPU, as well as parameters controlling how the sample counters are reset as part of report generation. |  
| [D3D12XBOX_RAYTRACING_CANONICAL_ACCELERATION_STRUCTURE_NODE](./structs/d3d12xbox_raytracing_canonical_acceleration_structure_node.md) | A union containing canonical node data.   |  
| [D3D12XBOX_RAYTRACING_CANONICAL_FP16_AABB_DATA](./structs/d3d12xbox_raytracing_canonical_fp16_aabb_data.md) | Contains a canonical FP16 box's data.   |  
| [D3D12XBOX_RAYTRACING_CANONICAL_FP32_AABB_DATA](./structs/d3d12xbox_raytracing_canonical_fp32_aabb_data.md) | Contains a canonical FP32 box's data.   |  
| [D3D12XBOX_RAYTRACING_CANONICAL_TRIANGLE_NODE_DATA](./structs/d3d12xbox_raytracing_canonical_triangle_node_data.md) | Canonical triangle node.   |  
| [D3D12XBOX_RAYTRACING_FP16_AABB](./structs/d3d12xbox_raytracing_fp16_aabb.md) | A helper structure to describe an FP16 box.   |  
| [D3D12XBOX_RAYTRACING_INFORMATION_EXPORT_TABLE](./structs/d3d12xbox_raytracing_information_export_table.md) | Used to enumerate the exports of an RTPSO. |  
| [D3D12XBOX_RAYTRACING_INFORMATION_EXPORT](./structs/d3d12xbox_raytracing_information_export.md) | Reserved for internal use. |  
| [D3D12XBOX_RAYTRACING_INFORMATION](./structs/d3d12xbox_raytracing_information.md) | Extra information that can be obtained from a finished RTPSO.   |  
| [D3D12XBOX_RAYTRACING_OPTIONS](./structs/d3d12xbox_raytracing_options.md) | Decsribes extended options that can be set on an RTPSO.   |  
| [D3D12XBOX_RESOURCE_BARRIER_SUMMARY_ACTIONS](./structs/d3d12xbox_resource_barrier_summary_actions.md) | Provides a summary of actions performed on behalf of resource barriers. |  
| [D3D12XBOX_SAMPLER_DESC](./structs/d3d12xbox_sampler_desc_xs.md) | Describes a sampler state. |  
| [D3D12XBOX_SERIALIZE_GRAPHICS_PIPELINE_STATE](./structs/d3d12xbox_serialize_graphics_pipeline_state_xs.md) | Information for serializing a graphics Pipeline State Object. |  
| [D3D12XBOX_SHADER_RESOURCE_VIEW_DESC](./structs/d3d12xbox_shader_resource_view_desc_xs.md) | Describes a shader resource view (SRV).  |  
| [D3D12XBOX_SHADER_SYMBOL_LIST](./structs/d3d12xbox_shader_symbol_list.md) | Contains function symbols for compute pipeline state with function calls (such as for DXR).   |  
| [D3D12XBOX_SHADER_SYMBOL](./structs/d3d12xbox_shader_symbol.md) | A single function in a compute shader.   |  
| [D3D12XBOX_SHADING_RATE_SETTINGS_CMASK_VRS_HINT_MODE](./structs/d3d12xbox_shading_rate_settings_cmask_vrs_hint_mode.md) | Contains per-RTV enable bit for VRS-Hint.   |  
| [D3D12XBOX_SHADING_RATE_SETTINGS_COMBINERS](./structs/d3d12xbox_shading_rate_settings_combiners.md) | Allows taking over the VRS combiner settings.   |  
| [D3D12XBOX_SHADING_RATE_SETTINGS_HTILE_MODE](./structs/d3d12xbox_shading_rate_settings_htile_mode.md) | Contains the HTile settings to program.   |  
| [D3D12XBOX_SHADING_RATE_SETTINGS_PIXEL_CENTER_OFFSETS](./structs/d3d12xbox_shading_rate_settings_pixel_center_offsets.md) | Programs coarse pixel center offsets in 1/16 steps using a signed 4 bit value. All coarse pixel shape's centres can be set independently. |  
| [D3D12XBOX_SHADING_RATE_SETTINGS](./structs/d3d12xbox_shading_rate_settings.md) | A union of extended VRS settings.   |  
| [D3D12XBOX_SYNC_PARAMS](./structs/d3d12xbox_sync_params.md) | GPU Synchronization paramaters used in various APIs |  
| [D3D12XBOX_VIRTUAL_MEMORY_CONFIGURATION](./structs/d3d12xbox_virtual_memory_configuration.md) | Parameters used to initialize the Direct3D graphics virtual memory system.   |  
| [D3D12XBOX_XDXR_STREAM_DESC](./structs/d3d12xbox_xdxr_stream_desc.md) | A stream of tokenized options for adding and removing extensions without changing the API. |  
| [D3D12XBOX_ZERO_MEMORY_BUFFERS](./structs/d3d12xbox_zero_memory_buffers.md) | Control stucture provided by the title to the D3D12ZeroMemoryX API. |  
| [D3D12XBOX_ZERO_MEMORY_RANGE](./structs/d3d12xbox_zero_memory_range.md) | Represents a region of GPU virtual memory to be cleared with the D3D12ZeroMemoryX API |  
| [D3D12XboxPutBuffer](./structs/d3d12xboxputbuffer_xs.md) | Structure for managing the writing of GPU commands to the current command buffer segment. |  
| [DXGI_ADAPTER_DESC2](./structs/dxgi_adapter_desc2.md) | Describes an adapter (or video card) using DXGI 1.2. |  
| [DXGI_MODE_DESC](./structs/dxgi_mode_desc.md) | Describes a display mode.   |  
| [DXGIX_FRAME_STATISTICS](./structs/dxgix_frame_statistics.md) | Contains DXGI frame statistics. |  
| [DXGIX_PRESENTARRAY_PARAMETERS](./structs/dxgix_presentarray_parameters.md) | DXGI Present Array parameters.   |  
| [DXGIXBOX_MODE_DESC](./structs/dxgixbox_mode_desc.md) | Describes a display mode. |  
  
## Enumerations  
  
| Enumeration | Description |  
| --- | --- |  
| [D3D_FEATURE_LEVEL](./enums/d3d_feature_level.md) | Describes the set of features targeted by a Direct3D device. |  
| [D3D_NAME](./enums/d3d_name.md) | Values that identify shader parameters that use system-value semantics. |  
| [D3D_PRIMITIVE_TOPOLOGY](./enums/d3d_primitive_topology.md) | Values that indicate how the pipeline interprets vertex data that is bound to the input-assembler stage. |  
| [D3D_SHADER_INPUT_TYPE](./enums/d3d_shader_input_type.md) | Values that identify resource types that can be bound to a shader and that are reflected as part of the resource description for the shader. |  
| [D3D11_CREATE_DEFERRED_CONTEXT_FLAG](./enums/d3d11_create_deferred_context_flag.md) | Specifies flags that identify the usage of a deferred context. |  
| [D3D12_BUFFER_SRV_FLAGS](./enums/d3d12_buffer_srv_flags_xs.md) | Values that identify view options for the buffer resource to use in a shader-resource view. |  
| [D3D12_BUFFER_UAV_FLAGS](./enums/d3d12_buffer_uav_flags_xs.md) | Values that identify view options for the buffer resource to use in an unordered-access view. |  
| [D3D12_FENCE_FLAGS](./enums/d3d12_fence_flags_xs.md) | Specifies fence options. |  
| [D3D12_INDIRECT_ARGUMENT_TYPE](./enums/d3d12_indirect_argument_type_xs.md) | Argument types for indirect parameters, used for the D3D12_INDIRECT_ARGUMENT_DESC structure. |  
| [D3D12_MEASUREMENTS_ACTION](./enums/d3d12_measurements_action.md) | Not supported on Xbox. |  
| [D3D12_MESH_SHADER_TIER](./enums/d3d12_mesh_shader_tier_xs.md) | Indicates the level of mesh shader support. |  
| [D3D12_MESSAGE_ID](./enums/d3d12_message_id.md) | Specifies debug message IDs for setting up an info-queue filter. |  
| [D3D12_PIPELINE_STATE_FLAGS](./enums/d3d12_pipeline_state_flags_xs.md) | Specifies flags that control the placement of data produced by the geometry shader and tessellation. |  
| [D3D12_RAY_FLAGS](./enums/d3d12_ray_flags.md) | Flags passed to the TraceRay function to override transparency, culling, and early-out behavior. |  
| [D3D12_ROOT_SIGNATURE_FLAGS](./enums/d3d12_root_signature_flags_xs.md) | Specifies options for root signature layout. |  
| [D3D12_SAMPLER_FEEDBACK_TIER](./enums/d3d12_sampler_feedback_tier_xs.md) | Hardware and driver support level for Sampler Feedback. |  
| [D3D12_STANDARD_MULTISAMPLE_QUALITY_LEVELS](./enums/d3d12_standard_multisample_quality_levels.md) | Specifies a multi-sample pattern type. |  
| [D3D12_STATE_SUBOBJECT_TYPE](./enums/d3d12_state_subobject_type_xs.md) | The type of a state subobject. Use with D3D12_STATE_SUBOBJECT. |  
| [D3D12_WAVE_MMA_TIER](./enums/d3d12_wave_mma_tier_xs.md) | Defines constants that specify a level of support for WaveMMA (wave_matrix) operations. |  
| [D3D12XBOX_BIN_MAPPING_MODE](./enums/d3d12xbox_bin_mapping_mode.md) | Deferred Primitive Batch Binning mapping mode. |  
| [D3D12XBOX_BIN_SIZE](./enums/d3d12xbox_bin_size.md) | Deferred Primitive Batch Binning (DPBB) bin size. |  
| [D3D12XBOX_BINNING_FLAGS](./enums/d3d12xbox_binning_flags.md) | Reserved for future use. |  
| [D3D12XBOX_BINNING_MODE](./enums/d3d12xbox_binning_mode.md) | Defines the Deferred Primitive Batch Binning (DPBB) mode. |  
| [D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_SUBOBJECT_TYPE](./enums/d3d12xbox_build_raytracing_acceleration_structure_subobject_type.md) | A type of extension for a build in the tokenized descriptor stream. |  
| [D3D12XBOX_CMDLIST_DRIVER_HINT](./enums/d3d12xbox_cmdlist_driver_hint.md) | Hints passed to a Command List in order to alter internal driver behaviour |  
| [D3D12XBOX_COMMAND_LIST_FLAGS](./enums/d3d12xbox_command_list_flags_xs.md) | Flags for use with the CreateCommandListX API. |  
| [D3D12XBOX_COMMAND_LIST_RESET_FLAGS](./enums/d3d12xbox_command_list_reset_flags.md) | Flags for use with the [ID3D12GraphicsCommandList6::ResetX](./interfaces/ID3D12GraphicsCommandList6/id3d12graphicscommandlist6.md) API. |  
| [D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETER_FLAGS](./enums/d3d12xbox_compute_shader_launch_param_flags.md) | Control flags for override parameters for compute pipeline state object launch settings. |  
| [D3D12XBOX_COPY_FLAGS](./enums/d3d12xbox_copy_flags_xs.md) | Flags for controlling the copying into or filling of memory. |  
| [D3D12XBOX_CREATE_DEVICE_FLAGS](./enums/d3d12xbox_create_device_flags_xs.md) | Defines flags that are used to create a device. |  
| [D3D12XBOX_DCC_COMPRESSION_LEVEL](./enums/d3d12xbox_dcc_compression_level_xs.md) | Establishes the maximum unit size for Delta Color Compression (DCC). |  
| [D3D12XBOX_DISPATCH_FLAGS](./enums/d3d12xbox_dispatch_flags_xs.md) | Flags for controlling ID3D12GraphicsCommandList.DispatchX. |  
| [D3D12XBOX_DRIVER_HINT](./enums/d3d12xbox_driver_hint.md) | Hints passed to the driver to enable specific functions. |  
| [D3D12XBOX_EXECUTE_COMMAND_LIST_FLAGS](./enums/d3d12xbox_execute_command_list_flags.md) | Flags to be used with the ExecuteCommandLists2X API. |  
| [D3D12XBOX_FRAME_INTERVAL_FLAGS](./enums/d3d12xbox_frame_interval_flags_xs.md) | Specifies the options for providing additional control over the established frame interval. |  
| [D3D12XBOX_HARDWARE_VERSION](./enums/d3d12xbox_hardware_version_xs.md) | Describes the hardware version of the Xbox console.  |  
| [D3D12XBOX_IMAGE_FORMAT](./enums/d3d12xbox_image_format.md) | Defines the names of hardware-defined image formats. |  
| [D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS](./enums/d3d12xbox_live_debugging_shader_flags.md) | Flags used to specify which shader to debug live |  
| [D3D12XBOX_LIVE_DEBUGGING_SHADER_GLOBAL_FLAGS](./enums/d3d12xbox_live_debugging_shader_global_flags.md) | Flags used to specify which shader to debug live |  
| [D3D12XBOX_LIVE_DEBUGGING_TYPE](./enums/d3d12xbox_live_debugging_type.md) | Desired type of live debugging |  
| [D3D12XBOX_MINMIP_FILTER_OFFSET](./enums/d3d12xbox_minmip_filter_offset.md) | TBD |  
| [D3D12XBOX_MINMIP_FILTER_SLOPE](./enums/d3d12xbox_minmip_filter_slope.md) | TBD |  
| [D3D12XBOX_PAGE_MAPPING_FLAGS](./enums/d3d12xbox_page_mapping_flags_xs.md) | Flags that specify additional details about how pages are to be mapped by methods such as ID3D12CommandQueue::CopyPageMappingsX. |  
| [D3D12XBOX_PIPELINE_STATE_INFORMATION_TYPE](./enums/d3d12xbox_pipeline_state_information_type.md) | Specifies which type of data to retrieve for the PSO. |  
| [D3D12XBOX_PIPELINE_STATE_OPTION_TYPE](./enums/d3d12xbox_pipeline_state_option_type.md) | Used to set PSO options. |  
| [D3D12XBOX_PIX_CAPTURE_FLAGS](./enums/d3d12xbox_pix_capture_flags_xs.md) | Flags for controlling the kind of information captured for analysis, such as whether information is captured from all engines. |  
| [D3D12XBOX_PRESENT_DESC_TITLE_PERFORMANCE_OVERLAY_FLAGS](./enums/d3d12xbox_present_desc_title_performance_overlay_flags.md) | Performance overlay flags to be used with PresentX |  
| [D3D12XBOX_PROCESS_DEBUG_FLAGS](./enums/d3d12xbox_process_debug_flags_xs.md) | Defines the flags used to debug a process. |  
| [D3D12XBOX_RAYTRACING_CANONICAL_ACCELERATION_STRUCTURE_NODE_TYPE](./enums/d3d12xbox_raytracing_canonical_acceleration_structure_node_type.md) | Specifies what type of data the canonical node contains. |  
| [D3D12XBOX_RAYTRACING_INFORMATION_FLAGS](./enums/d3d12xbox_raytracing_information_flags.md) | Used to retieve information from a State Object |  
| [D3D12XBOX_RAYTRACING_OPTIONS_TRAVERSE_TYPE](./enums/d3d12xbox_raytracing_options_traverse_type.md) | Debug overrides during RTPSO create. |  
| [D3D12XBOX_REGISTER_PAGE_POOL_FLAGS](./enums/d3d12xbox_register_page_pool_flags_xs.md) | Defines the flags used to register a page pool. |  
| [D3D12XBOX_REPORT_GPU_HALT_FLAGS](./enums/d3d12xbox_report_gpu_halt_flags.md) | Defines options to use when a GPU halt is reported |  
| [D3D12XBOX_RESOURCE_BARRIER_SHARED_FLAGS](./enums/d3d12xbox_resource_barrier_shared_flags.md) | Flags used to control how [ResourceBarrierX](./interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_resourcebarrierx.md) processing is performed. |  
| [D3D12XBOX_RESOURCE_BARRIER_SUPPLEMENTAL_ACTIONS](./enums/d3d12xbox_resource_barrier_supplemental_actions.md) | A summary union of all decompression and wait actions performed on behalf of the list of barriers provided to ResourceBarrierX |  
| [D3D12XBOX_RESOURCE_VALIDATION_FLAGS](./enums/d3d12xbox_resource_validation_flags.md) | Flags that control validation behavior for individual resources. |  
| [D3D12XBOX_SAMPLER_FLAGS](./enums/d3d12xbox_sampler_flags_xs.md) | Sampler flags for creating a sampler description. |  
| [D3D12XBOX_SET_SHADER_SCRATCH_SPACE_FLAGS](./enums/d3d12xbox_set_shader_scratch_space_flags_xs.md) | Defines the flags used to manage scratch space. |  
| [D3D12XBOX_SHADER_STAGE_FLAGS](./enums/d3d12xbox_shader_stage_flags.md) | Enumeration of the different kinds of Shader stages. |  
| [D3D12XBOX_SHADER_UNIT_DISABLE_FLAGS](./enums/d3d12xbox_shader_unit_disable_flags_xs.md) | Defines constants which identify compute units (CUs) to disable from specific shaders. |  
| [D3D12XBOX_SHADING_RATE_SETTINGS_HTILE_MODE_TYPE](./enums/d3d12xbox_shading_rate_settings_htile_mode_type.md) | VRS HTile format programming. |  
| [D3D12XBOX_SHADING_RATE_SETTINGS_TYPE](./enums/d3d12xbox_shading_rate_settings_type.md) | VRS settings to program. |  
| [D3D12XBOX_SYNC_CONTROL_FLAGS](./enums/d3d12xbox_sync_control_flags.md) | Specifies flags that provide additional control of synchronization operations in several synchronization APIs. |  
| [D3D12XBOX_SYNC_FLAGS](./enums/d3d12xbox_sync_flags.md) | Specifies flags that direct synchronization operations in several synchronization APIs. |  
| [D3D12XBOX_VIRTUAL_MEMORY_CONFIGURATION_FLAGS](./enums/d3d12xbox_virtual_memory_configuration_flags.md) | Configuration flags for the D3D12ConfigureVirtualMemoryX API. |  
| [D3D12XBOX_WAIT_FLAGS](./enums/d3d12xbox_wait_flags_xs.md) | Flags for selecting the engine used to perform a wait. |  
| [D3D12XBOX_ZERO_MEMORY_FLAGS](./enums/d3d12xbox_zero_memory_flags.md) | Defines the flags used to zero memory. |  
| [DXGI_COLOR_SPACE_TYPE](./enums/dxgi_color_space_type.md) | Specifies color space types. |  
| [DXGI_FORMAT](./enums/dxgi_format.md) | Resource data formats, including fully-typed and typeless formats. A list of modifiers at the bottom of the page more fully describes each format type. |  
| [DXGI_MODE_ROTATION](./enums/dxgi_mode_rotation.md) | Flags that indicate how the back buffers should be rotated to fit the physical rotation of a monitor. |  
| [DXGI_MODE_SCANLINE_ORDER](./enums/dxgi_mode_scanline_order.md) | Flags indicating the method the raster uses to create an image on a surface. |  
| [DXGI_SCALING](./enums/dxgi_scaling.md) | Identifies resize behavior when the back-buffer size does not match the size of the target output. |  
| [DXGI_SWAP_CHAIN_FLAG](./enums/dxgi_swap_chain_flag.md) | Options for swap-chain behavior. |  
| [DXGI_SWAP_EFFECT](./enums/dxgi_swap_effect.md) | Defines options for handling pixels in a display surface. |  
| [DXGIX_FRAME_NOTIFICATION](./enums/dxgix_frame_notification.md) | DXGI Frame Notification Event. |  
| [DXGIX_VLINECOUNTER](./enums/dxgix_vlinecounter.md) | DXGI VLINE Notification Event. |  
| [DXGIXBOX_MODE_FLAGS](./enums/dxgixbox_mode_flags.md) | Flags indicating xbox specific display information. |  
