---
author: sdgmiller
title: "Mesh Shader pipeline usage"
description: "Provides a guide to using Mesh Shaders."
kindex:
- MS
- Mesh Shaders, Using Mesh Shaders
ms.topic: article
edited: 02/18/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Mesh Shader pipeline usage

Using the Mesh Shader pipeline in Direct3D 12 comes down to the following familiar steps.
1. Write and compile a Mesh Shader and (optional) Amplification Shader by using DXC.
2. Create a Mesh Shader pipeline state object by using the compiled shader bytecode.
3. Record the Mesh Shader pipeline state object dispatch by using a command list.
4. Execute the command list on a command queue.

## Mesh Shader pipeline state objects

Direct3D 12 exposes the Mesh Shader pipeline through familiar graphics pipeline state object APIs. Creation of the Mesh Shader pipeline state object uses the pipeline state stream APIs as illustrated in the next two code examples.

The ID3D12Device and ID3D12GraphicsCommandList APIs allow for checking hardware support and dispatching Mesh Shader pipeline workloads (the second code example). Note that it's unnecessary to check for hardware support on Xbox Series X&#124;S.

The following code example shows a Mesh Shader pipeline stream desc to supply to the pipeline stream creation APIs.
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
};
```

The following code example shows Mesh Shader pipeline state creation and usage.
```
{
    // Check the hardware for Mesh Shader pipeline feature support, which is unnecessary on Xbox Series X&#124;S.
    D3D12_FEATURE_DATA_D3D12_OPTIONS7 options;
    device->CheckFeatureSupport(D3D12_FEATURE_D3D12_OPTIONS7, &options, sizeof(options));
    
    if (options.MeshShaderTier == D3D12_MESH_SHADER_TIER_NOT_SUPPORTED)
        throw std::exception("Mesh Shaders not supported!"); 

    // Create the Mesh Shader pipeline by using the pipeline state stream APIs.
    MyPsoStreamDesc psoDesc;
    psoDesc.AS = {...};
    psoDesc.MS = {...};
    ...

    D3D12_PIPELINE_STATE_STREAM_DESC desc = { sizeof(psoDesc), &psoDesc };
    device->CreatePipelineState(&desc, IID_PPV_ARGS(&msPso));

    ...

    // Set the graphics root signature, Mesh Shader pipeline state object, and root parameters.
    cmdList->SetGraphicsRootSignature(&msRootSig);
    cmdList->SetPipelineState(&msPso); 
    ...

    // Dispatch the bound Mesh Shader pipeline directly ...
    cmdList->DispatchMesh(groupCount, 1, 1);
    
    // ... or indirectly.
    cmdList->ExecuteIndirect(&msCommandSig, ...);
}
```

## Mesh Shaders
Mesh Shaders are compiled with either the DXC command-line tool or compiler library by using the new Mesh Shader "*ms*" shader profile, for example, *ms_6_5*. The third code example provides an example implementation of a screen-space triangle Mesh Shader&mdash;follow along by using that code example as a reference.

The following is an example of compiling a Mesh Shader on the command line.
```
dxc.exe -T ms_6_5 -E main -Fo ExampleMS.cso ExampleMS.hlsl
```

The shader **main** function is decorated with metadata attributes. 
* **NumThreads** declares threadgroup dimensionality
* **OutputTopology** declares primitive type

The only inputs are the familiar thread IDs of compute shaders. All other data must be read manually via constant buffer views (CBVs), shader resource views (SRVs), or unordered access views (UAVs).

Geometric outputs are declared via the *out* parameters as *shared output arrays*. These are write-only array parameters whose types declare the user-defined vertex and primitive types to export from the shader. The *vertices*, *indices*, and *primitives* modifiers specify each parameter as one of the three distinct geometric outputs. The length of these arrays must be a compile-time constant and defines the maximum number of vertices and primitives that can be exported.

The [SetMeshOutputCounts](https://microsoft.github.io/DirectX-Specs/d3d/MeshShader.html#setmeshoutputcounts) intrinsics function declares the actual vertex and primitive export counts for the threadgroup. This call is optional&mdash;the default is zero for both numVerts and numPrims. These values must be less than or equal to the lengths of the output arrays. This call can occur anytime *before* the writes to the shared output arrays. It's expected that the supplied values will be threadgroup-constant, and will be read from the first lane.

The vertices and primitives are then transformed by the threadgroup and written to the shared output arrays. The call to **SetMeshOutputCounts()** must be performed before any writes occur and must be within the bounds declared by that call.

The following code example shows a Mesh Shader that renders a single, screen-space triangle.
```
static const float4 Vertices[3] = 
{
    float4(-0.5f, -0.5f, 0.0f, 1.0f),
    float4( 0.0f,  0.5f, 0.0f, 1.0f),
    float4( 0.5f, -0.5f, 0.0f, 1.0f)
};
static const uint3 Primitives[1] = { uint3(0, 1, 2) };

[NumThreads(32, 1, 1)]
[OutputTopology("triangle")]
void main(
    uint groupThreadId : SV_GroupIndex,
    out vertices VertexOut verts[3],
    out indices uint3 tris[1],
    out primitives PrimitiveOut prims[1])
{
    SetMeshOutputCounts(3, 1);

    if (groupThreadId < 3)
    {
        VertexOut vout;
        vout.Position = Vertices[groupThreadId];
        vout.Color = float3(1.0, 1.0, 1.0);
        
        verts[groupThreadId] = vout;
    }

    if (groupThreadId < 1)
    {
        tris[groupThreadId] = Primitives[groupThreadId];

        prims[groupThreadId].PrimitiveId = groupThreadId;
    }
}
```

## Amplification Shaders
Amplification Shaders are compiled with either the DXC command-line tool or library by using the new Amplification Shader "*as*" shader profile, for example, *as_6_5*. 

The following is an example of compiling an Amplification Shader on the command line.
```
dxc.exe -T as_6_5 -E main -Fo ExampleAS.cso ExampleAS.hlsl
```
Their structure is identical to compute shaders except for the optional [DispatchMesh](https://microsoft.github.io/DirectX-Specs/d3d/MeshShader.html#dispatchmesh-intrinsic) intrinsic function call that dispatches a cluster of Mesh Shader children. The following code example outlines a very generic Amplification Shader simply to show the overall structure. 

For a comprehensive application of Amplification Shaders, see [Meshlet culling example](./ms-meshlet-culling.md).

The following code example shows a generic outline of an Amplification Shader.
```
struct MyPayload 
{ 
    uint   SomeData;
    float4 MoreData;
    float3 DataData[32];
};

groupshared MyPayload payload;

[NumThreads(32, 1, 1)] 
void main(
    uint3 dispatchThreadId : SV_DispatchThreadID,
    uint3 groupThreadId : SV_GroupThreadID,
    uint groupId : SV_GroupID
)
{
    ReadMyResourceData(dispatchThreadId);

    uint count = GetMyThreadgroupCount(groupId, groupThreadId);
    BuildMyPayload(groupId, groupThreadId, payload);

    DispatchMesh(count, 1, 1, payload);
}
```

## See also

[Mesh Shader pipeline overview](ms-overview.md)

[Why Mesh Shaders](./ms-why.md)

[Mesh Shader API overview](ms-api-design.md)

[Meshlets](./ms-meshlet-render.md) 

[Meshlet culling example](./ms-meshlet-culling.md) 


