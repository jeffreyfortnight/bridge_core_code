---
author: sdgmiller
title: "Sampler Feedback Direct3D 12 API preview"
description: "Provides an overview of the Direct3D 12 API preview for Sampler Feedback."
kindex:
- SFS, API Design
- Sampler Feedback, API Design
ms.author: mattlee
ms.topic: article
edited: 02/25/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Sampler Feedback Direct3D 12 API overview

The API set to support Sampler Feedback has the same APIs on Xbox and PC Direct3D 12, with Xbox extensions for any Xbox Series X&#124;S hardware features that are beyond standard capabilities or not adopted on PC. In particular, the custom MinMip map filter won't be implemented in PC Direct3D 12.

The Sampler Feedback API set provides the following functionality.

1. Create a feedback map resource, either MinMip feedback or MipRegionUsed feedback layout.
1. Create an unordered access view (UAV) descriptor for a feedback map resource.
1. Copy data from a feedback map resource to a standard UAV (or vice versa), for CPU/GPU readback of sampler feedback data. 

Xbox extension APIs provide the following functionality.

1. Create a shader resource view (SRV) descriptor for a MinMip map.
1. Create a sampler descriptor for MinMip map filtering.
1. Create a UAV descriptor for a feedback map resource, using additional view parameters.
1. Allow the creation of feedback map resources, and direct CPU/GPU access to feedback map resources, without using the feedback resource format and layout abstractions in the standard API set.

### New ID3D12Device8 methods for feedback map resources and views

Using the standard Direct3D 12 API, feedback maps are created by using an abstraction. The resources have logical dimensions and feedback map type known to the title but the physical dimensions and hardware format is only known to the driver. This abstraction allows for a variety of hardware-specific encodings of feedback maps to be supported.  However, on the Xbox Series X&#124;S GPU, feedback maps will always use the R8_UINT format internally, and the feedback map physical dimensions are trivially computed from the tiled texture dimensions divided by the sampler feedback mip region dimensions.

```cpp
typedef struct D3D12_MIP_REGION
{
    UINT Width;
    UINT Height;
    UINT Depth;
} D3D12_MIP_REGION;

typedef struct D3D12_RESOURCE_DESC1
{
    D3D12_RESOURCE_DIMENSION Dimension;
    UINT64 Alignment;
    UINT64 Width;
    UINT Height;
    UINT16 DepthOrArraySize;
    UINT16 MipLevels;
    DXGI_FORMAT Format;
    DXGI_SAMPLE_DESC SampleDesc;
    D3D12_TEXTURE_LAYOUT Layout;
    D3D12_RESOURCE_FLAGS Flags;
    D3D12_MIP_REGION SamplerFeedbackMipRegion;
} D3D12_RESOURCE_DESC1;

D3D12_RESOURCE_ALLOCATION_INFO ID3D12Device8::GetResourceAllocationInfo2(
    UINT visibleMask,
    UINT numResourceDescs,
    _In_reads_(numResourceDescs) const D3D12_RESOURCE_DESC1* pResourceDescs,
    _Out_writes_opt_(numResourceDescs) D3D12_RESOURCE_ALLOCATION_INFO1* pResourceAllocationInfo1);

HRESULT ID3D12Device8::CreateCommittedResource2(
    _In_ const D3D12_HEAP_PROPERTIES* pHeapProperties,
    D3D12_HEAP_FLAGS HeapFlags,
    _In_ const D3D12_RESOURCE_DESC1* pDesc,
    D3D12_RESOURCE_STATES InitialResourceState,
    _In_opt_ const D3D12_CLEAR_VALUE* pOptimizedClearValue,
    _In_opt_ ID3D12ProtectedResourceSession* pProtectedSession,
    _In_ REFIID riidResource, // Expected: ID3D12Resource1*
    _COM_Outptr_ void** ppvResource);

HRESULT ID3D12Device8::CreatePlacedResource1(
    _In_ ID3D12Heap* pHeap,
    UINT64 HeapOffset,
    _In_ const D3D12_RESOURCE_DESC1* pDesc,
    D3D12_RESOURCE_STATES InitialState,
    _In_opt_ const D3D12_CLEAR_VALUE* pOptimizedClearValue,
    _In_ REFIID riid, // Expected: ID3D12Resource*
    _COM_Outptr_ void** ppvResource);

typedef enum DXGI_FORMAT
{
    ...
    DXGI_FORMAT_SAMPLER_FEEDBACK_MIN_MIP_OPAQUE = 187,
    DXGI_FORMAT_SAMPLER_FEEDBACK_MIP_REGION_USED_OPAQUE  = 188,
    ...
} DXGI_FORMAT;
```

`CreateCommittedResource2` and `CreatePlacedResource1` create Direct3D 12 resources similar to the existing `CreateCommittedResource` and `CreatePlacedResource` APIs, with the addition of being able to also create feedback map resources. A D3D12_RESOURCE_DESC1 struct used to create feedback map resources must specify DXGI_FORMAT_SAMPLER_FEEDBACK_MIN_MIP_OPAQUE or DXGI_FORMAT_SAMPLER_FEEDBACK_MIP_REGION_USED_OPAQUE for the format as well as D3D12_TEXTURE_LAYOUT_UNKNOWN for the layout. The Width, Height, DepthOrArraySize, and MipLevel fields must match the values of the targeted tiled texture. The SamplerFeedbackMipRegion dimensions must each be a power-of-two value.

For example, to create a MinMip feedback map for a 4096 &#215; 4096 BC1_UNORM texture with mipmaps, using a 512 &#215; 256 mip region (for one feedback texel to cover one 64 KB tile in mip 0), the resource desc would be configured.

```cpp
D3D12_RESOURCE_DESC1 MinMipFeedbackDesc = 
{
    D3D12_RESOURCE_DIMENSION_TEXTURE2D,          // Dimension.
    0,                                           // Alignment.
    4096,                                        // Width (of paired tiled texture).
    4096,                                        // Height (of paired tiled texture).
    1,                                           // DepthOrArraySize (of the MinMip feedback map).
    12,                                          // MipLevels (of paired tiled texture).
    DXGI_FORMAT_SAMPLER_FEEDBACK_MIN_MIP_OPAQUE, // Format (of MinMip feedback map).
    { 1, 0 },                                    // SampleDesc.
    D3D12_TEXTURE_LAYOUT_UNKNOWN,                // Layout.
    D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS,  // Flags.
    { 512, 256, 1 }                              // SamplerFeedbackMipRegion (to define the size of the feedback map).
};
```

The resulting MinMip feedback map would have physical dimensions of 8 &#215; 16, with one mip level, have the R8_UINT format, and have a texture layout of D3D12XBOX_TEXTURE_LAYOUT_SWIZZLE_MODE_256B_S.

`GetResourceAllocationInfo2` returns the size and alignment of resources given the input D3D12_RESOURCE_DESC1 resource descs. This information is required to create feedback maps placed on ID3D12Heap.

```cpp
void ID3D12Device8::CreateSamplerFeedbackUnorderedAccessView(
    _In_opt_ ID3D12Resource* pTargetedResource,
    _In_opt_ ID3D12Resource* pFeedbackResource,
    _In_ D3D12_CPU_DESCRIPTOR_HANDLE DestDescriptor);

void ID3D12Device8::CreateSamplerFeedbackUnorderedAccessViewX(
    _In_opt_ ID3D12Resource* pTargetedResource,
    _In_opt_ ID3D12Resource* pFeedbackResource,
    _In_opt_ const D3D12_UNORDERED_ACCESS_VIEW_DESC* pDesc,
    _In_ D3D12_CPU_DESCRIPTOR_HANDLE DestDescriptor);
```

`CreateSamplerFeedbackUnorderedAccessView` and `CreateSamplerFeedbackUnorderedAccessViewX` create a UAV descriptor for sampler feedback, given a targeted resource and feedback resource. The extension API also takes an optional UAV desc to support subresource views of feedback array texture resource. This API ensures that the dimensions of the feedback map meet the power-of-two fraction hardware requirements for collecting sampler feedback against the targeted resource.

### New ID3D12Device8 extension methods for MinMip map views and samplers

```cpp
void ID3D12Device8::CreateMinMipShaderResourceViewX(
    _In_opt_ ID3D12Resource* pTargetedResource,
    _In_opt_ const D3D12_RESOURCE_DESC* pTargetedResourceDesc,
    _In_opt_ ID3D12Resource* pMinMipResource,
    _In_opt_ const D3D12_SHADER_RESOURCE_VIEW_DESC* pDesc,
    _In_ D3D12_CPU_DESCRIPTOR_HANDLE DestDescriptor);
```

`CreateMinMipShaderResourceViewX` is an Xbox extension API that creates a MinMip map shader resource view given a targeted resource (or desc) combined with a MinMip resource. Similar to the creation of a feedback map UAV, this API combines together attributes from the targeted resource (width, height, mip levels) with attributes from the MinMip map resource (width, height, format) to produce a linked resource descriptor. 

The MinMip map resource must have the following:

1. Dimensions that are a power-of-two fraction of the dimensions of the targeted resource
2. A format of R8_UINT
3. A MipLevels count of 1

MinMip map resources are recommended to have a swizzle mode of D3D12XBOX_TEXTURE_LAYOUT_SWIZZLE_MODE_256B_S, because these resources are expected to be small.

```cpp
typedef enum D3D12XBOX_SAMPLER_FLAGS : UINT
{
    ...
    D3D12XBOX_SAMPLER_FLAG_ENABLE_MINMIP_FILTER = 0x0100
} D3D12XBOX_SAMPLER_FLAGS;

typedef enum D3D12XBOX_MINMIP_FILTER_SLOPE : UINT
{
    D3D12XBOX_MINMIP_FILTER_SLOPE_2_5 = 0,
    D3D12XBOX_MINMIP_FILTER_SLOPE_3   = 1,
    D3D12XBOX_MINMIP_FILTER_SLOPE_4   = 2,
    D3D12XBOX_MINMIP_FILTER_SLOPE_5   = 3,
    D3D12XBOX_MINMIP_FILTER_SLOPE_8   = 4,
    D3D12XBOX_MINMIP_FILTER_SLOPE_16  = 5,
    D3D12XBOX_MINMIP_FILTER_SLOPE_32  = 6,
    D3D12XBOX_MINMIP_FILTER_SLOPE_64  = 7
} D3D12XBOX_MINMIP_FILTER_SLOPE;

typedef enum D3D12XBOX_MINMIP_FILTER_OFFSET : UINT
{
    D3D12XBOX_MINMIP_FILTER_OFFSET_1_4    = 0,
    D3D12XBOX_MINMIP_FILTER_OFFSET_1_8    = 1,
    D3D12XBOX_MINMIP_FILTER_OFFSET_1_16   = 2,
    D3D12XBOX_MINMIP_FILTER_OFFSET_1_32   = 3,
    D3D12XBOX_MINMIP_FILTER_OFFSET_1_64   = 4,
    D3D12XBOX_MINMIP_FILTER_OFFSET_1_128  = 5
} D3D12XBOX_MINMIP_FILTER_OFFSET;

typedef struct D3D12XBOX_SAMPLER_DESC
{
    D3D12XBOX_SAMPLER_FLAGS Flags;

    ...

    D3D12XBOX_MINMIP_FILTER_SLOPE MinMipSlopeU;
    D3D12XBOX_MINMIP_FILTER_OFFSET MinMipOffsetU;
    D3D12XBOX_MINMIP_FILTER_SLOPE MinMipSlopeVOrW;
    D3D12XBOX_MINMIP_FILTER_OFFSET MinMipOffsetVOrW;
} D3D12XBOX_SAMPLER_DESC;
```

To create a sampler descriptor for sampling from a MinMip map, use the existing `ID3D12Device::CreateSamplerX` Xbox extension API with new fields and flags in the D3D12XBOX_SAMPLER_DESC struct populated. The filter slopes and offsets can be specified by using the values in the D3D12XBOX_MINMIP_FILTER_SLOPE and D3D12XBOX_MINMIP_FILTER_OFFSET enumerations.

### New ID3D12GraphicsCommandList1::ResolveSubresourceRegion method behavior

```cpp
typedef enum D3D12_RESOLVE_MODE
{
    ...
    D3D12_RESOLVE_MODE_ENCODE_SAMPLER_FEEDBACK = 4,
    D3D12_RESOLVE_MODE_DECODE_SAMPLER_FEEDBACK = 5
} D3D12_RESOLVE_MODE;

void ID3D12GraphicsCommandList1::ResolveSubresourceRegion( 
    _In_ ID3D12Resource* pDstResource,
    _In_ UINT DstSubresource,
    _In_ UINT DstX,
    _In_ UINT DstY,
    _In_ ID3D12Resource* pSrcResource,
    _In_ UINT SrcSubresource,
    _In_opt_ D3D12_RECT* pSrcRect,
    _In_ DXGI_FORMAT Format,
    _In_ D3D12_RESOLVE_MODE ResolveMode);
```

The `ResolveSubresourceRegion` method has been enhanced to copy data to or from a feedback resource, with a standard R8_UINT texture resource as the source or destination, respectively.

### New high-level shader language (HLSL) objects and methods

HLSL shader model 6.5 has introduced new API objects for feedback maps: FeedbackTexture2D and FeedbackTexture2DArray.

These are write-only resources that bind to UAV (u#) registers in HLSL. These new objects are usable in all shader stages, but certain methods would be restricted to pixel shaders only, similar to existing restrictions with some Texture2D and Texture2DArray methods.

Methods on these new objects include `WriteSamplerFeedback*`, `WriteSamplerFeedbackBias*`, `WriteSamplerFeedbackLevelZero`, `WriteSamplerFeedbackGrad*`, and `WriteSamplerFeedbackLevel`.

A function prototype for one variant of `FeedbackTexture2D::WriteSamplerFeedback` resembles the following code example.

```cpp
void FeedbackTexture2D::WriteSamplerFeedback(
    in Texture2D SampledTexture,
    in SamplerState S,
    in float2 Location);
```

The *SampledTexture* parameter indicates which texture to generate feedback for. If the *SampledTexture* parameter doesn't match the resource used when creating the feedback UAV, the behavior is undefined on some platforms. On the Xbox Series X&#124;S GPU, the *SampledTexture* parameter must be present, but is ignored. The linked resource UAV descriptor for the feedback map contains all the information that's needed to perform sampler feedback.

## See also

[Sampler Feedback GPU hardware design](./sf-gpu-design.md)

[Sampler Feedback overview (preview)](sf-overview.md)

