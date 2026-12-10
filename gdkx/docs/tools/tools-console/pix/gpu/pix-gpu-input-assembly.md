---
author: aablackm
title: "Input assembly"
description: "A closer look at the Input assembly stage and the PIX Mesh viewer."
kindex:
- PIX, Pipeline View
- PIX, Input Assembly
- PIX Input Assembly
- PIX, Mesh Viewer
- Input Assembly (PIX)
ms.topic: article
edited: 01/09/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Input assembly

IA is the input assembly stage in PIX. As you would expect, you can see your vertex and index buffers here and the output mesh that this stage generates. You can expand IA to see Output and VB 0.

Output shows what the IA stage will output (that is, the mesh based on the buffer data). VB 0 will show you the vertex data that's uploaded to the GPU with the [ID3D12CommandList::IASetVertexBuffers](/windows/desktop/api/d3d12/nf-d3d12-id3d12graphicscommandlist-iasetvertexbuffers) call. If you have multiple buffers, they should appear here.

To create a pinned view, double-click Output. This shows the output mesh in the [PIX Mesh viewer](../tools\tools-console\pix/pix.md). Next, select VB 0. The lower half of PIX should look something like the following figure.

![VB 0 selected with the Buffer Formatter in the lower half of PIX](pix_gpu_input_assembly.png)

Let's look at VB 0 more closely. You can see the list of vertices that are uploaded. They're formatted based on a supported format (for more information, see [PIX Mesh viewer](../tools\tools-console\pix/pix.md)). If the data in the table isn't as expected, this might be a good time to check your vertex or index buffers. Try changing the Buffer Format and see the buffer data change. The buffer format is extracted by using the [ID3D12ShaderReflection](/windows/desktop/api/d3d12shader/nn-d3d12shader-id3d12shaderreflection) interfaces from the DXBC blob. If the shaders are compiled with the `/Qstrip_reflect` flag, PIX can't populate the correct buffer format. For more details, see [FXC Syntax](/windows/desktop/direct3dtools/dx-graphics-tools-fxc-syntax).

## PIX Mesh viewer
Vertex values are helpful, but a mesh visualization is awesome. For more information, see [PIX Mesh viewer](../tools\tools-console\pix/pix.md), which can help you visualize this data.

## What's next
Understanding how the shaders modify/use your buffers is a good next step. The [PIX Shader debugging](../tools\tools-console\pix/pix.md) feature helps you debug your high-level shader language (HLSL) shaders.

## See also

[FXC Syntax](/windows/desktop/direct3dtools/dx-graphics-tools-fxc-syntax)

[PIX Shader debugging](../tools\tools-console\pix/pix.md)

[Analyzing title performance](../tools\tools-console\pix/analyzing-system-performance.md)

[PIX](./pix-gpu-resources.md)

[Xbox console game development (environment and tools)](../_content/TOC.md)



