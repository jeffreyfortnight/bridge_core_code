---
author: jbourdon
title: "Mesh Viewer"
description: "Describes how to use extensibility in the mesh viewer."
kindex:
- extensibility
- extension
- mesh viewer
- PIX
ms.author: jbourdon
ms.topic: article
edited: '09/22/2023'
ms.date: '09/22/2023'
permissioned-type: private
---

# Mesh Viewer Extensibility

Assuming you have setup paths to your extension shaders in the [settings](../tools\tools-console\pix/pix.md), you can now see your extensions
to the [mesh viewer](../gpu/pix-mesh-viewer.md) listed in the `Custom Visualization` panel. That panel can be opened using the 
![Toolbar Icon](custom-visualizaton-icon.png) toolbar icon.

## Custom Visualization Panel

In the custom visualization panel for the mesh viewer, you can select the visualizer to use. By default, when you select a buffer in the
pipeline view, the buffer viewer is diplayed to show the buffer data in a table, like in the following screen capture.

![Buffer Viewer](mesh-viewer-00.png)

When you select a mesh viewer extension from the list of the `Custom Visualization Panel`, the mesh viewer shows up to display the result
of your extension shader invocation.

![Mesh Viewer](mesh-viewer-01.png)

## Creating a viewer extension

An extension is a compute shader running on the xbox dev kit and which output will be displayed in the mesh viewer in place 
of the buffer viewer showing the currently selected buffer data. Your entry point has to be named `main` to be successfully recognized by PIX.
You can select the thread group size of your compute shader as you do for any compute shader by specifying it as an attribute 
(e.g. `[numthreads(32, 1, 1)]`). PIX will invoke your compute shader so one thread can execute per buffer element.

For instance, if you have a buffer of 100 elements and your compute shader uses a threadgroup size of (32, 1, 1), the resulting 
invocation done internally by the PIX engine would be `Dispatch(4, 1, 1)`. If the buffer size is not a multiple of the threadgroup size, 
more threads then buffer elements are invoked to cover all of them.

The output index and vertex buffers allocated to your compute shader are dynamically growing to fit all the data you output. You can output as much
data as you need. Indices are 32-bit and vertices are only allowed to be `float4` positions.

When your shader code is compiled in the PIX engine, the root signature used is a modified version of the one bound at the selected 
event (draw, dispatch). That means you get access to all resources as they are available to the selected event plus all resources bound to the 
IA and OM stages as well as the indirect argument buffer if the selected event is an execute indirect call. In addition, that modified root
signature always has the `D3D12_ROOT_SIGNATURE_FLAG_CBV_SRV_UAV_HEAP_DIRECTLY_INDEXED` flag enabled, allowing you to use dynamic heap indexing in
your shader using the standard `ResourceDescriptorHeap` keyword.

## Example

Let's see a basic example of viewer extension shader.

```
struct MatricesCB
{
    float4x4    g_matWorldViewProj;
    float4x4    g_matWorldView;
    float4x4    g_matView;
    float4x4    g_matProjection;
};

cbuffer b0 : register(b0)
{
    MatricesCB  mats;
};

struct Vertex
{
    float3 position;
    float3 normal;
    float2 uv;
};

StructuredBuffer<uint> Indices : PixExt_IndexBufferRegister;
StructuredBuffer<Vertex> Vertices : PixExt_SelectedResourceRegister;

[numthreads(32, 1, 1)]
void main(PixExt_ComputeInput input)
{
    uint index = Indices[input.dispatchThreadId.x];

    Vertex vertexIn = Vertices[index];
    float4 posIn = float4(vertexIn.position, 1.f);
    float4 posOut = mul(mats.g_matWorldViewProj, posIn);

    PixExt_StoreIndex(input.dispatchThreadId.x, input.dispatchThreadId.x);
    PixExt_StoreVertex(input.dispatchThreadId.x, posOut);
}
```

In this example, we acces indices declaring `Indices` to point to the pipeline view currently bound index buffer using the PIX HLSL API special 
register `PixExt_IndexBufferRegister`. We access vertices declaring `Vertices` to point at the currently selected buffer using 
`PixExt_SelectedResourceRegister`. We also declare a constant buffer at `b0` knowing it will be present in the root signature of 
the GPU capture we're working against. You can always make your extension as generic or specific as your use case dictates. Finally, we output 
to the mesh viewer using the `PixExt_StoreIndex` and `PixExt_StoreVertex` functions, which take buffer offsets and respectively
index and vertex values as arguments.

To get more information on the API, refer to the [HLSL API section](../tools\tools-console\pix/pix.md)

## See also

[PIX](../gpu/pix-gpu-resources.md)

[Extensibility](../tools\tools-console\pix/pix.md)

[settings](../tools\tools-console\pix/pix.md)

[Texture Viewer Extensibility](../tools\tools-console\pix/pix.md)

[HLSL API](../tools\tools-console\pix/pix.md)


