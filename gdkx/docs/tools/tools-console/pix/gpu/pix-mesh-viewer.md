---
author: aablackm
title: "PIX Mesh viewer"
description: "Closer look at the PIX Mesh viewer."
kindex:
- pixgpu
- gpu, GPU
- GPU Performance
- Pipeline
- Input Assembly
- PIX, Mesh Viewer
- PIX, Mesh Viewing
ms.topic: article
edited: 02/13/2023
ms.date: '08/01/2022'
permissioned-type: private
---

# PIX Mesh viewer

Use the Mesh viewer in PIX to compare its rendering to expected output and quickly locate discrepancies as shown in the following figure. For example, you can spot vertices that are dramatically out of bounds. Variances in density or shape of the overall mesh can be clues to content problems or problems with the rendering setup for the associated draw call.

![PIX GPU Mesh viewer](pix_gpu_mesh_viewer.png)


For the Mesh viewer, let's look at the following:

   *  [Features of the PIX Mesh viewer](#ID4EV)
   *  [Controls](#ID4EIC)
   *  [Supported formats](#ID4E3D)



<a id="ID4EV"></a>


## Features of the PIX Mesh viewer

The Mesh viewer in PIX supports meshes with the following features.

  *  Position semantic can come from any vertex buffer bound to the device.
  *  Supported position semantics: POSITION, POSITION0, SV_POSITION, SV_POSITION0.
  *  Supported position formats: FLOAT1, FLOAT2, FLOAT3, FLOAT4, HALF1, HALF2, and HALF4.
  *  Supported primitive types: triangle list/strip, line list/strip, point list, RECT_LIST.
  *  Supported draw calls: **Draw**, **DrawIndexed**, **DrawInstanced**, **DrawIndexedInstanced**.
  *  Hidden-Line rendering is the default rendering mode.

Following are some restrictions for the meshes that can be viewed.

  *  No INT/UINT position
  *  No primitive types with adjacency
  *  No primitive types for tessellation
  *  No **DrawAuto**, **DrawIndirect**

<a id="ID4EIC"></a>


## Controls

The Mesh viewer's UI is consistent with many other 3D viewers.
  * Click the left mouse button and drag to rotate.
  * Click the right mouse button and drag to pan.
  * Use the wheel button to zoom in or out.
  * Select ![PIX GPU Recenter mesh icon](pix_gpu_recenter_mesh.png) to **Recenter mesh**.
  * Select ![PIX GUP Mesh Options icon](pix_gpu_mesh_options.png) for **Mesh Options**.
  * Select ![PIX GPU Reset resource parameters icon](pix_gpu_reset_icon.png) to **Reset resource parameters**.


<a id="ID4E3D"></a>

## Supported formats

The Mesh viewer supports the following [DXGI_FORMAT](/windows/desktop/api/dxgiformat/ne-dxgiformat-dxgi_format)s. You can select the format to visualize your data under Mesh Options.

| Supported Format|
| --- |
|DXGI_FORMAT_UNKNOWN             |
|DXGI_FORMAT_R32G32B32A32_FLOAT  |
|DXGI_FORMAT_R32G32B32A32_UINT   |
|DXGI_FORMAT_R32G32B32A32_SINT   |
|DXGI_FORMAT_R32G32B32_FLOAT     |
|DXGI_FORMAT_R32G32B32_UINT      |
|DXGI_FORMAT_R32G32B32_SINT      |
|DXGI_FORMAT_R16G16B16A16_FLOAT  |
|DXGI_FORMAT_R16G16B16A16_UNORM  |
|DXGI_FORMAT_R16G16B16A16_UINT   |
|DXGI_FORMAT_R16G16B16A16_SNORM  |
|DXGI_FORMAT_R16G16B16A16_SINT   |
|DXGI_FORMAT_R32G32_FLOAT        |
|DXGI_FORMAT_R32G32_UINT         |
|DXGI_FORMAT_R32G32_SINT         |
|DXGI_FORMAT_R10G10B10A2_UNORM   |
|DXGI_FORMAT_R10G10B10A2_UINT    |
|DXGI_FORMAT_R11G11B10_FLOAT     |
|DXGI_FORMAT_R8G8B8A8_UNORM      |
|DXGI_FORMAT_R8G8B8A8_UINT       |
|DXGI_FORMAT_R8G8B8A8_SNORM      |
|DXGI_FORMAT_R8G8B8A8_SINT       |
|DXGI_FORMAT_R16G16_FLOAT        |
|DXGI_FORMAT_R16G16_UNORM        |
|DXGI_FORMAT_R16G16_UINT         |
|DXGI_FORMAT_R16G16_SNORM        |
|DXGI_FORMAT_R16G16_SINT         |
|DXGI_FORMAT_R32_FLOAT           |
|DXGI_FORMAT_R32_UINT            |
|DXGI_FORMAT_R32_SINT            |
|DXGI_FORMAT_R8G8_UNORM          |
|DXGI_FORMAT_R8G8_UINT           |
|DXGI_FORMAT_R8G8_SNORM          |
|DXGI_FORMAT_R8G8_SINT           |
|DXGI_FORMAT_R16_FLOAT           |
|DXGI_FORMAT_R16_UNORM           |
|DXGI_FORMAT_R16_UINT            |
|DXGI_FORMAT_R16_SNORM           |
|DXGI_FORMAT_R16_SINT            |
|DXGI_FORMAT_R8_UNORM            |
|DXGI_FORMAT_R8_UINT             |
|DXGI_FORMAT_R8_SNORM            |
|DXGI_FORMAT_R8_SINT             |
|DXGI_FORMAT_A8_UNORM            |

<a id="ID4EW"></a>

## What's next

The Mesh viewer helps you visualize the data in the [Input Assembly](../tools\tools-console\pix/pix.md) stage and would be a good place to get started with debugging the graphics pipeline.

## See also

[DXGI_FORMAT](/windows/desktop/api/dxgiformat/ne-dxgiformat-dxgi_format)

[Analyzing title performance](../tools\tools-console\pix/analyzing-system-performance.md)

[PIX](./pix-gpu-resources.md)

[PIX BVH Viewer](../tools\tools-console\pix/pix.md)

[Xbox console game development (environment and tools)](../_content/TOC.md)



