---
author: kevinasgari
title: "PIX3 GPU captures (API contents)"
description: "PIX3 GPU captures API reference material for the Microsoft Game Development Kit (GDK)."
kindex:
- Pix3
- PIX, Pix3
ms.author: mattployhar
ms.topic: article
edited: 06/13/2019
ms.date: 07/21/2023
permissioned-type: private
---

# PIX GPU capture APIs

APIs for [PIX GPU captures](../../../tools/tools-console/pix/gpu/pix-gpu-capture.md) are part of the [ID3D12CommandQueue](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12commandqueue/id3d12commandqueue) interface. Please refer to the following API reference topics for using PIX GPU capture APIs.

| Function | Description |  
| --- | --- |  
| [ID3D12CommandQueue::PIXGpuBeginCapture](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_pixgpubegincapture) | Begin capturing GPU data |
| [ID3D12CommandQueue::PIXGpuCaptureNextFrame](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_pixgpucapturenextframe) | Capture GPU data for the next frame |
| [ID3D12CommandQueue::PIXGpuEndCapture](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_pixgpuendcapture) | End capturing GPU data |

## See also

[PIX overview](../tools\tools-console\pix\gpu/pix-gpu-resources.md)  
[Tools API reference](../reference\tools/gc-reference-tools-toc.md)


