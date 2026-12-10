---
author: sdgmiller
title: "D3D12_FEATURE"
description: "Defines constants that specify a Direct3D 12 feature or feature set to query about."
kindex: D3D12_FEATURE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_feature.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_FEATURE


Defines constants that specify a Direct3D 12 feature or feature set to query about. When you want to query for the level to which an adapter supports a feature, pass one of these values to [ID3D12Device::CheckFeatureSupport](../interfaces/id3d12device/methods/id3d12device_checkfeaturesupport_public.md).



## Syntax

```cpp
typedef enum D3D12_FEATURE
{
    D3D12_FEATURE_D3D12_OPTIONS = 0,
    D3D12_FEATURE_ARCHITECTURE = 1,
    D3D12_FEATURE_FEATURE_LEVELS = 2,
    D3D12_FEATURE_FORMAT_SUPPORT = 3,
    D3D12_FEATURE_MULTISAMPLE_QUALITY_LEVELS = 4,
    D3D12_FEATURE_FORMAT_INFO = 5,
    D3D12_FEATURE_GPU_VIRTUAL_ADDRESS_SUPPORT = 6,
    D3D12_FEATURE_SHADER_MODEL = 7,
    D3D12_FEATURE_D3D12_OPTIONS1 = 8,
    D3D12_FEATURE_PROTECTED_RESOURCE_SESSION_SUPPORT = 10,
    D3D12_FEATURE_ROOT_SIGNATURE = 12,
    D3D12_FEATURE_ARCHITECTURE1 = 16,
    D3D12_FEATURE_D3D12_OPTIONS2 = 18,
    D3D12_FEATURE_SHADER_CACHE = 19,
    D3D12_FEATURE_COMMAND_QUEUE_PRIORITY = 20,
    D3D12_FEATURE_D3D12_OPTIONS3 = 21,
    D3D12_FEATURE_EXISTING_HEAPS = 22,
    D3D12_FEATURE_D3D12_OPTIONS4 = 23,
    D3D12_FEATURE_SERIALIZATION = 24,
    D3D12_FEATURE_CROSS_NODE = 25,
    D3D12_FEATURE_D3D12_OPTIONS5 = 27,
    D3D12_FEATURE_DISPLAYABLE = 0,
    D3D12_FEATURE_D3D12_OPTIONS6 = 30,
    D3D12_FEATURE_QUERY_META_COMMAND = 31,
    D3D12_FEATURE_D3D12_OPTIONS7 = 32,
    D3D12_FEATURE_PROTECTED_RESOURCE_SESSION_TYPE_COUNT = 33,
    D3D12_FEATURE_PROTECTED_RESOURCE_SESSION_TYPES = 34,
    D3D12_FEATURE_D3D12_OPTIONS8 = 36,
    D3D12_FEATURE_D3D12_OPTIONS9 = 37,
    D3D12_FEATURE_D3D12_OPTIONS10 = 0,
    D3D12_FEATURE_D3D12_OPTIONS11 = 0
} D3D12_FEATURE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_FEATURE_D3D12_OPTIONS | Indicates a query for the level of support for basic Direct3D 12 feature options. The corresponding data structure for this value is [D3D12_FEATURE_DATA_D3D12_OPTIONS](../structs/d3d12_feature_data_d3d12_options_public.md).  |
| D3D12_FEATURE_ARCHITECTURE | Indicates a query for the adapter's architectural details, so that your application can better optimize for certain adapter properties. The corresponding data structure for this value is [D3D12_FEATURE_DATA_ARCHITECTURE](../structs/d3d12_feature_data_architecture_public.md).  <div class="alert"><b>Note</b>  This value has been superseded by the <b>D3D_FEATURE_DATA_ARCHITECTURE1</b> value. If your application targets Windows 10, version 1703 (Creators' Update) or higher, then use the <b>D3D_FEATURE_DATA_ARCHITECTURE1</b> value instead.</div> <div> </div>  |
| D3D12_FEATURE_FEATURE_LEVELS | Indicates a query for info about the [feature levels](https://learn.microsoft.com/windows/win32/direct3d11/overviews-direct3d-11-devices-downlevel-intro) supported. The corresponding data structure for this value is [D3D12_FEATURE_DATA_FEATURE_LEVELS](../structs/d3d12_feature_data_feature_levels_public.md).  |
| D3D12_FEATURE_FORMAT_SUPPORT | Indicates a query for the resources supported by the current graphics driver for a given format. The corresponding data structure for this value is [D3D12_FEATURE_DATA_FORMAT_SUPPORT](../structs/d3d12_feature_data_format_support_public.md).  |
| D3D12_FEATURE_MULTISAMPLE_QUALITY_LEVELS | Indicates a query for the image quality levels for a given format and sample count. The corresponding data structure for this value is [D3D12_FEATURE_DATA_MULTISAMPLE_QUALITY_LEVELS](../structs/d3d12_feature_data_multisample_quality_levels_public.md).  |
| D3D12_FEATURE_FORMAT_INFO | Indicates a query for the DXGI data format. The corresponding data structure for this value is [D3D12_FEATURE_DATA_FORMAT_INFO](../structs/d3d12_feature_data_format_info_public.md).  |
| D3D12_FEATURE_GPU_VIRTUAL_ADDRESS_SUPPORT | Indicates a query for the GPU's virtual address space limitations. The corresponding data structure for this value is [D3D12_FEATURE_DATA_GPU_VIRTUAL_ADDRESS_SUPPORT](../structs/d3d12_feature_data_gpu_virtual_address_support_public.md).  |
| D3D12_FEATURE_SHADER_MODEL | Indicates a query for the supported shader model. The corresponding data structure for this value is [D3D12_FEATURE_DATA_SHADER_MODEL](../structs/d3d12_feature_data_shader_model_public.md).  |
| D3D12_FEATURE_D3D12_OPTIONS1 | Indicates a query for the level of support for HLSL 6.0 wave operations. The corresponding data structure for this value is [D3D12_FEATURE_DATA_D3D12_OPTIONS1](../structs/d3d12_feature_data_d3d12_options1_public.md).  |
| D3D12_FEATURE_PROTECTED_RESOURCE_SESSION_SUPPORT | Indicates a query for the level of support for protected resource sessions. The corresponding data structure for this value is [D3D12_FEATURE_DATA_PROTECTED_RESOURCE_SESSION_SUPPORT](../../d3d12_x/structs/d3d12_feature_data_protected_resource_session_support.md).  |
| D3D12_FEATURE_ROOT_SIGNATURE | Indicates a query for root signature version support. The corresponding data structure for this value is [D3D12_FEATURE_DATA_ROOT_SIGNATURE](../structs/d3d12_feature_data_root_signature_public.md).  |
| D3D12_FEATURE_ARCHITECTURE1 | Indicates a query for each adapter's architectural details, so that your application can better optimize for certain adapter properties. The corresponding data structure for this value is [D3D12_FEATURE_DATA_ARCHITECTURE1](../structs/d3d12_feature_data_architecture1_public.md).  <div class="alert"><b>Note</b>  This value supersedes the <b>D3D_FEATURE_DATA_ARCHITECTURE</b> value. If your application targets Windows 10, version 1703 (Creators' Update) or higher, then use <b>D3D_FEATURE_DATA_ARCHITECTURE1</b>.</div> <div> </div>  |
| D3D12_FEATURE_D3D12_OPTIONS2 | Indicates a query for the level of support for depth-bounds tests and programmable sample positions. The corresponding data structure for this value is [D3D12_FEATURE_DATA_D3D12_OPTIONS2](../structs/d3d12_feature_data_d3d12_options2_public.md).  |
| D3D12_FEATURE_SHADER_CACHE | Indicates a query for the level of support for shader caching. The corresponding data structure for this value is [D3D12_FEATURE_DATA_SHADER_CACHE](../structs/d3d12_feature_data_shader_cache_public.md).  |
| D3D12_FEATURE_COMMAND_QUEUE_PRIORITY | Indicates a query for the adapter's support for prioritization of different command queue types. The corresponding data structure for this value is [D3D12_FEATURE_DATA_COMMAND_QUEUE_PRIORITY](../structs/d3d12_feature_data_command_queue_priority_public.md).  |
| D3D12_FEATURE_D3D12_OPTIONS3 | Indicates a query for the level of support for timestamp queries, format-casting, immediate write, view instancing, and barycentrics. The corresponding data structure for this value is [D3D12_FEATURE_DATA_D3D12_OPTIONS3](../structs/d3d12_feature_data_d3d12_options3_public.md).  |
| D3D12_FEATURE_EXISTING_HEAPS | Indicates a query for whether or not the adapter supports creating heaps from existing system memory. The corresponding data structure for this value is [D3D12_FEATURE_DATA_EXISTING_HEAPS](../structs/d3d12_feature_data_existing_heaps_public.md).  |
| D3D12_FEATURE_D3D12_OPTIONS4 | Indicates a query for the level of support for 64KB-aligned MSAA textures, cross-API sharing, and native 16-bit shader operations. The corresponding data structure for this value is [D3D12_FEATURE_DATA_D3D12_OPTIONS4](../structs/d3d12_feature_data_d3d12_options4_public.md).  |
| D3D12_FEATURE_SERIALIZATION | Indicates a query for the level of support for heap serialization. The corresponding data structure for this value is [D3D12_FEATURE_DATA_SERIALIZATION](../structs/d3d12_feature_data_serialization_public.md).  |
| D3D12_FEATURE_CROSS_NODE | Indicates a query for the level of support for the sharing of resources between different adapters&mdash;for example, multiple GPUs. The corresponding data structure for this value is [D3D12_FEATURE_DATA_CROSS_NODE](../structs/d3d12_feature_data_cross_node_public.md).  |
| D3D12_FEATURE_D3D12_OPTIONS5 | Starting with Windows 10, version 1809 (10.0; Build 17763), indicates a query for the level of support for render passes, ray tracing, and shader-resource view tier 3 tiled resources. The corresponding data structure for this value is [D3D12_FEATURE_DATA_D3D12_OPTIONS5](../structs/d3d12_feature_data_d3d12_options5_public.md).  |
| D3D12_FEATURE_DISPLAYABLE | Starting with Windows 11 (Build 10.0.22000.194). The corresponding data structure for this value is [D3D12_FEATURE_DATA_DISPLAYABLE](../../d3d12_xs/structs/d3d12_feature_data_displayable_xs.md).  |
| D3D12_FEATURE_D3D12_OPTIONS6 | Starting with Windows 10, version 1903 (10.0; Build 18362), indicates a query for the level of support for variable-rate shading (VRS), and indicates whether or not background processing is supported. The corresponding data structure for this value is [D3D12_FEATURE_DATA_D3D12_OPTIONS6](../structs/d3d12_feature_data_d3d12_options6_public.md).  For more info, see [Variable-rate shading (VRS)](https://learn.microsoft.com/windows/win32/direct3d12/vrs), and the [Direct3D 12 background processing spec](https://microsoft.github.io/DirectX-Specs/d3d/BackgroundProcessing.html).  |
| D3D12_FEATURE_QUERY_META_COMMAND | Indicates a query for the level of support for metacommands. The corresponding data structure for this value is [D3D12_FEATURE_DATA_QUERY_META_COMMAND](../structs/d3d12_feature_data_query_meta_command_public.md).  |
| D3D12_FEATURE_D3D12_OPTIONS7 | Starting with Windows 10, version 2004 (10.0; Build 19041), indicates a query for the level of support for mesh and amplification shaders, and for sampler feedback. The corresponding data structure for this value is [D3D12_FEATURE_DATA_D3D12_OPTIONS7](../../d3d12_xs/structs/d3d12_feature_data_d3d12_options7_xs.md).  For more info, see the [Mesh shader](https://microsoft.github.io/DirectX-Specs/d3d/MeshShader.html) and [Sampler feedback](https://microsoft.github.io/DirectX-Specs/d3d/SamplerFeedback.html) specs.  |
| D3D12_FEATURE_PROTECTED_RESOURCE_SESSION_TYPE_COUNT | Starting with Windows 10, version 2004 (10.0; Build 19041), indicates a query to retrieve the count of protected resource session types. The corresponding data structure for this value is [D3D12_FEATURE_DATA_PROTECTED_RESOURCE_SESSION_TYPE_COUNT](../../d3d12_xs/structs/d3d12_feature_data_protected_resource_session_type_count_xs.md).  |
| D3D12_FEATURE_PROTECTED_RESOURCE_SESSION_TYPES | Starting with Windows 10, version 2004 (10.0; Build 19041), indicates a query to retrieve the list of protected resource session types. The corresponding data structure for this value is [D3D12_FEATURE_DATA_PROTECTED_RESOURCE_SESSION_TYPES](../../d3d12_xs/structs/d3d12_feature_data_protected_resource_session_types_xs.md).  |
| D3D12_FEATURE_D3D12_OPTIONS8 | Starting with Windows 11 (Build 10.0.22000.194), indicates whether or not unaligned block-compressed textures are supported. The corresponding data structure for this value is [D3D12_FEATURE_DATA_D3D12_OPTIONS8](../../d3d12_xs/structs/d3d12_feature_data_d3d12_options8_xs.md).  |
| D3D12_FEATURE_D3D12_OPTIONS9 | Starting with Windows 11 (Build 10.0.22000.194), indicates whether or not support exists for mesh shaders, values of *SV_RenderTargetArrayIndex* that are 8 or greater, typed resource 64-bit integer atomics, derivative and derivative-dependent texture sample operations, and the level of support for WaveMMA (wave_matrix) operations. The corresponding data structure for this value is [D3D12_FEATURE_DATA_D3D12_OPTIONS9](../../d3d12_xs/structs/d3d12_feature_data_d3d12_options9_xs.md).  |
| D3D12_FEATURE_D3D12_OPTIONS10 | Starting with Windows 11 (Build 10.0.22000.194), indicates whether or not the SUM combiner can be used, and whether or not *SV_ShadingRate* can be set from a mesh shader. The corresponding data structure for this value is [D3D12_FEATURE_DATA_D3D12_OPTIONS10](../../d3d12_xs/structs/d3d12_feature_data_d3d12_options10_xs.md).  |
| D3D12_FEATURE_D3D12_OPTIONS11 | Starting with Windows 11 (Build 10.0.22000.194), indicates whether or not 64-bit integer atomics on resources in descriptor heaps are supported. The corresponding data structure for this value is [D3D12_FEATURE_DATA_D3D12_OPTIONS11](../../d3d12_xs/structs/d3d12_feature_data_d3d12_options11_xs.md).  |

## Remarks

Use a constant from  this enumeration in a call to [ID3D12Device::CheckFeatureSupport](../interfaces/id3d12device/methods/id3d12device_checkfeaturesupport_public.md) to query a driver about support for various Direct3D 12 features. Each value in this enumeration has a corresponding data structure that you must pass (by pointer reference) in the *pFeatureSupportData* parameter of **ID3D12Device::CheckFeatureSupport**.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

* [Core enumerations](https://learn.microsoft.com/windows/win32/direct3d12/direct3d-12-enumerations)
* [ID3D12Device::CheckFeatureSupport](../interfaces/id3d12device/methods/id3d12device_checkfeaturesupport_public.md)
