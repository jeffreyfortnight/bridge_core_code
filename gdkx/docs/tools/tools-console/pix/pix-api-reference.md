---
author: aablackm
title: "PIX API reference"
description: "Describes the PIX API reference."
kindex:
- PIX, pixapi
- PIX API
ms.author: stevenpr
ms.topic: reference
edited: 10/24/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# PIX API Reference

PIX includes set of APIs that can be used for a number of tasks, including the recording of timing data, providing software counters, configuring the hardware counters, and reporting on the current capture state.

For descriptions of the PIX APIs, see [PIX3](../../../reference/tools/pix3/pix3_members.md).

APIs for [PIX GPU Captures](./gpu/pix-gpu-capture.md) are part of the [ID3D12CommandQueue](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12commandqueue/id3d12commandqueue) interface. The following table shows the API reference topics and their descriptions.


| Function | Description |  
| --- | --- |  
| [ID3D12CommandQueue::PIXGpuBeginCapture](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_pixgpubegincapture) | Begin capturing GPU data |
| [ID3D12CommandQueue::PIXGpuCaptureNextFrame](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_pixgpucapturenextframe) | Capture GPU data for the next frame |
| [ID3D12CommandQueue::PIXGpuEndCapture](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_pixgpuendcapture) | End capturing GPU data |

## Reference API documentation

- [Pix3 (API contents)](../../../reference/tools/pix3/pix3_members.md)
## See also
[PIX](../tools\tools-console\pix\gpu/pix-gpu-resources.md)

[Tools API reference](../reference\tools/gc-reference-tools-toc.md)


