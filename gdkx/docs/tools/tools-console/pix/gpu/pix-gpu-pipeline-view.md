---
author: aablackm
title: "Overview - Pipeline view"
description: "An in-depth look at the Pipeline view."
kindex:
- PIX Pipeline View
- PIX, Pipeline View
- Pipeline View (PIX)
ms.topic: article
edited: 01/09/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Pipeline view

The Pipeline view is a great place to see the [graphics pipeline](/windows/desktop/direct3d12/pipelines-and-shaders-with-directx-12#direct3d-12-graphics-pipeline) in action. The Pipeline view for the Simple Triangle example is shown in the following figure.


![PIX GPU Pipeline view for the Simple Triangle example](pix_gpu_pipeline_view.png)

PIX shows all the stages of the pipeline that were used and their resources. For the purpose of this topic, let's look at the stages from the previous capture and the information PIX gives us for debugging.

1. [Input Assembly](../tools\tools-console\pix/pix.md): IA <br/>
This shows you the vertex buffers and index buffers. PIX displays the mesh output from the input-assembly stage so you visualize the mesh that was used during your draw.

2. Vertex Shader: VS <br/>

3. Pixel Shader: PS <br/>

4. Output Merger: OM <br/>

Pipeline bindings for ExecuteIndirect child draws/dispatches may have non-deterministic behavior which may affect the results shown in PIX, for more information see [PIX ExecuteIndirect Analysis Support](../tools\tools-console\pix/pix.md).

## What's next

Next, let's look at [Using PIX to examine GPU resources](./pix-gpu-resources.md).

## See also

[Analyzing GPU performance](../features\graphics\overviews\presentations\xdd2024/gpu-performance-tips-and-tricks.md)

[Analyzing title performance](../tools\tools-console\pix/analyzing-system-performance.md)

[PIX ExecuteIndirect Analysis Support](../tools\tools-console\pix/pix.md)

[PIX](./pix-gpu-resources.md)



