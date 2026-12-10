---
author: sdgmiller
title: "Mesh Shader API overview"
description: "Presents only the new Direct3D 12 APIs that are pertinent to the Mesh Shader pipeline."
kindex:
- MS
- Mesh Shaders, API Overview
ms.topic: article
edited: 02/08/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Mesh Shader pipeline API overview

## Pipeline state creation

For example usage of these APIs, see [Mesh Shader pipeline usage](./ms-usage.md).

The following code example shows the Mesh Shader feature support APIs.

```c
typedef  enum D3D12_FEATURE {
    ...
    D3D12_FEATURE_D3D12_OPTIONS7,
} D3D12_FEATURE;

typedef enum D3D12_MESH_SHADER_TIER
{
    D3D12_MESH_SHADER_TIER_NOT_SUPPORTED,
    D3D12_MESH_SHADER_TIER_1
} D3D12_MESH_SHADER_TIER;

typedef struct D3D12_FEATURE_DATA_D3D12_OPTIONS7 
{
    _Out_  D3D12_MESH_SHADER_TIER       MeshShaderTier;
    _Out_  D3D12_SAMPLER_FEEDBACK_TIER  SamplerFeedbackTier;
} D3D12_FEATURE_DATA_D3D12_OPTIONS7;

HRESULT ID3D12Device::CheckFeatureSupport(
  D3D12_FEATURE Feature,
  void*         pFeatureSupportData,
  UINT          FeatureSupportDataSize
);
```

The following code example shows the Mesh Shader pipeline state specifications, which use the Pipeline Stream creation APIs.
```
typedef struct D3D12_PIPELINE_STATE_STREAM_DESC {
    _In_  SIZE_T SizeInBytes;
    _In_  void*  pPipelineStateSubobjectStream;
} D3D12_PIPELINE_STATE_STREAM_DESC;

HRESULT ID3D12Device2::CreatePipelineState(
    const D3D12_PIPELINE_STATE_STREAM_DESC* pDesc,
    REFIID                                  riid,
    void**                                  ppPipelineState
);
```

The following code example shows the Direct3D 12 APIs for dispatching Mesh Shader pipeline threadgroups to the GPU.

```c
void ID3D12GraphicsCommandList::DispatchMesh(uint groupCountX, uint groupCountY, uint groupCountZ);

typedef enum D3D12_INDIRECT_ARGUMENT_TYPE {
    ...
    D3D12_INDIRECT_ARGUMENT_TYPE_DISPATCH_MESH
} D3D12_INDIRECT_ARGUMENT_TYPE;

typedef struct D3D12_INDIRECT_ARGUMENT_DESC
{
    D3D12_INDIRECT_ARGUMENT_TYPE Type; // = D3D12_INDIRECT_ARGUMENT_TYPE_DISPATCH_MESH
    union 
    {
        ...
        struct 
        {
            UINT ThreadGroupCountX;
            UINT ThreadGroupCountY;
            UINT ThreadGroupCountZ;
        } D3D12_DISPATCH_MESH_ARGUMENTS;
    }
} D3D12_INDIRECT_ARGUMENT_DESC;

void ID3D12GraphicsCommandList::ExecuteIndirect(
    ID3D12CommandSignature* pCommandSignature,
    UINT                    MaxCommandCount,
    ID3D12Resource*         pArgumentBuffer,
    UINT64                  ArgumentBufferOffset,
    ID3D12Resource*         pCountBuffer,
    UINT64                  CountBufferOffset
);
```

The following code example shows creating and dispatching a Mesh Shader pipeline.
```
struct MyPsoStreamDesc
{
    CD3DX12_PIPELINE_STATE_STREAM_ROOT_SIGNATURE        pRootSignature;
    CD3DX12_PIPELINE_STATE_STREAM_AS                    AS;
    CD3DX12_PIPELINE_STATE_STREAM_MS                    MS;
    CD3DX12_PIPELINE_STATE_STREAM_PS                    PS;
    CD3DX12_PIPELINE_STATE_STREAM_BLEND_DESC            BlendState;
    CD3DX12_PIPELINE_STATE_STREAM_DEPTH_STENCIL1        DepthStencilState;
    CD3DX12_PIPELINE_STATE_STREAM_RASTERIZER            RasterizerState;
    CD3DX12_PIPELINE_STATE_STREAM_RENDER_TARGET_FORMATS RTFormats;
    CD3DX12_PIPELINE_STATE_STREAM_DEPTH_STENCIL_FORMAT  DepthFormat;
    CD3DX12_PIPELINE_STATE_STREAM_SAMPLE_DESC           SampleDesc;
    CD3DX12_PIPELINE_STATE_STREAM_SAMPLE_MASK           SampleMask;
}

void CreatePipelineState(ID3D12Device* d3dDevice)
{
    // Check Mesh Shader pipeline feature support.
    D3D12_FEATURE_DATA_D3D12_OPTIONS7 options;
    device->CheckFeatureSupport(D3D12_FEATURE_D3D12_OPTIONS7, &options, sizeof(options));

    if (options.MeshShaderTier == D3D12_MESH_SHADER_TIER_NOT_SUPPORTED)
        throw std::exception("Mesh Shaders not supported!"); 

    // Set up PSO Stream Desc.
    MyPsoStreamDesc psoDesc;
    psoDesc.AS = D3D12_SHADER_BYTECODE{ ... };
    psoDesc.MS = D3D12_SHADER_BYTECODE{ ... };
    ...

    // Create Pipeline State Object with stream desc.
    D3D12_PIPELINE_STATE_STREAM_DESC desc = { sizeof(psoDesc), &psoDesc };
    device->CreatePipelineState(&desc, IID_PPV_ARGS(&msPso));
}

void Draw(ID3D12GraphicsCommandList* commandList)
{
    // Set up pipeline and root signature parameters.
    commandList->SetPipelineState(&msPso);
    commandList->SetGraphicsRootSignature(&msRootSig);
    ...

    // Dispatch threadgroups.
    commandList->DispatchMesh(someGroupCount, 1, 1);
}
```

## Mesh Shader intrinsics
### Attributes
<table>
<tr><th>Name</th><th>Description</th></tr>
<tr><td><b>OutputTopology</b></td><td>Specifies the primitive type exported by the shader&mdash;either "line" or "triangle." Must match the <i>indices</i> shared output array type (<i>uint2</i> for lines or <i>uint3</i> for triangles). </td></tr>
</table>

### Functions
<table>
<tr><th></th><th></th></tr>
<tr><td>Name</td><td><b>SetMeshOutputCounts</b></td></tr>
<tr><td>Parameters</td><td><i>uint numVerts</i><br/> <i>uint numPrims</i></td></tr>
<tr><td>Description</td><td>Declares the threadgroup's number of vertices and primitives to export&mdash;counts default to zero if not called. Must be less than or equal to the shared output array lengths and called from non-divergent execution context and assumes threadgroup-constant parameter values. Must precede all writes to output arrays.</td></tr>
</table>

### Parameters
<table>
<tr><th>Name</th><th>Modifier</th><th>Description</th></tr>
<tr><td><i>payload</i></td><td>in</td><td>Custom-typed payload data of up to 16 KB passed from an Amplification Shader to its cluster of Mesh Shader instances. This data is shared among all instances in the cluster. Not applicable if no Amplification Shader stage precedes the Mesh Shader in the pipeline.</td></tr>
<tr><td><i>vertices</i> array</td><td>out</td><td>The shared output array in which to export vertex attributes. Defines the custom vertex attribute type and the maximum vertex export count by array length.</td></tr>
<tr><td><i>indices</i> array</td><td>out</td><td>The shared output array in which to export primitive indices. Defines the primitive type to export and the maximum primitive export count by array length. These primitive indices index directly into the <i>vertices</i> array. The type should be uint2 for lines or uint3 for triangles.</td></tr>
<tr><td><i>primitives</i> array</td><td>out</td><td>The shared output array in which to export primitive attributes. Defines the user-defined primitive attribute type. Its length must be equal to that of the <i>indices</i> array.</td></tr>
</table>

## Amplification Shader intrinsics
### Functions

<table>
<tr><th></th><th></th></tr>
<tr><td>Name</td><td><b>DispatchMesh</b></td></tr>
<tr><td>Parameters</td><td><i>uint groupsX</i><br/> <i>uint groupsY</i><br/> <i>uint groupsZ</i><br/> <i>groupshared payload_t payload</i></td></tr>
<tr><td>Description</td><td>Dispatches a cluster of Mesh Shader threadgroups with optional payload data. Can be called at most one time from a non-divergent code path. Zero threadgroups are dispatched if not called. The subsequent Mesh Shader threadgroups have their GroupIDs and DispatchThreadIDs localized to its own cluster.</td></tr>
</table>

## See also

[Mesh Shader pipeline overview](ms-overview.md)

[Why Mesh Shaders?](./ms-why.md)

[Mesh Shader pipeline usage](./ms-usage.md)


