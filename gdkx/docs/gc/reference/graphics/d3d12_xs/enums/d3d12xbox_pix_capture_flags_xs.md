---
author: sdgmiller
title: "D3D12XBOX_PIX_CAPTURE_FLAGS (Xbox Series consoles)"
description: "Flags for controlling the kind of information captured for analysis, such as whether information is captured from all engines."
kindex: D3D12XBOX_PIX_CAPTURE_FLAGS
ms.author: mattbron
ms.topic: reference
edited: '08/08/2019'
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PIX_CAPTURE_FLAGS (Xbox Series consoles)  

Flags for controlling the kind of information captured for analysis, such as whether information is captured from all engines.

## Syntax
  
```cpp
typedef enum D3D12XBOX_PIX_CAPTURE_FLAGS
{  
    D3D12XBOX_PIX_CAPTURE_ALL_ENGINES = 0x2,  
    D3D12XBOX_PIX_CAPTURE_ASYNC_COMPUTE_AS_CPU = 0x4,  
    D3D12XBOX_PIX_CAPTURE_DMA_AS_CPU = 0x8,  
    D3D12XBOX_PIX_CAPTURE_ALL_MEMORY = 0x10,  
    D3D12XBOX_PIX_CAPTURE_ENTIRE_ACCESSED_TEXTURES  = 0x20,  
    D3D12XBOX_PIX_CAPTURE_ENTIRE_ACCESSED_BUFFERS   = 0x40,     
    D3D12XBOX_PIX_CAPTURE_API = 0x10000,  
    D3D12XBOX_PIX_CAPTURE_GOLD_IMAGE = 0x200000,  
} D3D12XBOX_PIX_CAPTURE_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_PIX_CAPTURE_ALL_ENGINES | Capture data from all engines. |  
| D3D12XBOX_PIX_CAPTURE_ASYNC_COMPUTE_AS_CPU | Instead of capturing the async compute commands themselves, capture the effects of async compute work as memory modifications made by the CPU. This can be useful if you want to capture only graphics commands and avoid capturing async compute commands. However, because the CPU replicates the effects of the async compute commands as memory updates, performance analysis in PIX might not accurately reflect the title's performance. |  
| D3D12XBOX_PIX_CAPTURE_DMA_AS_CPU | Instead of capturing the DMA commands themselves, capture the effects of DMA work as memory modifications made by the CPU. This can be useful if you want to capture only graphics commands and avoid capturing DMA commands. However, because the CPU replicates the effects of the Direct Memory Access (DMA) commands as memory updates, performance analysis in PIX might not accurately reflect the title's performance. |  
| D3D12XBOX_PIX_CAPTURE_ALL_MEMORY | Instead of capturing the memory used by the captured frame, capture all graphics memory allocated by the title. This produces a large capture file. Specifying this flag might slow down the PIX analysis of the capture file. |  
| D3D12XBOX_PIX_CAPTURE_ENTIRE_ACCESSED_TEXTURES | Only valid when D3D12XBOX_PIX_CAPTURE_ALL_MEMORY is not specified. |  
| D3D12XBOX_PIX_CAPTURE_ENTIRE_ACCESSED_BUFFERS | Only valid when D3D12XBOX_PIX_CAPTURE_ALL_MEMORY is not specified. |  
| D3D12XBOX_PIX_CAPTURE_API | Capture all API arguments and GPU command buffers. This includes the resource names from [SetName](https://learn.microsoft.com/windows/desktop/api/d3d12/nf-d3d12-id3d12object-setname) and shader symbols. |  
| D3D12XBOX_PIX_CAPTURE_GOLD_IMAGE | Reserved for internal use. |  
  
## Remarks  

`D3D12XBOX_PIX_CAPTURE_FLAGS` enum  is used for controlling the kind of information captured for analysis, such as whether information is captured from all engines. 
  
The following functions use this enumeration:

* [PIXGpuBeginCapture](../../d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_pixgpubegincapture.md) 
* [PIXGpuCaptureNextFrame](../../d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_pixgpucapturenextframe.md) 
  
For more information about PIX GPU captures, see [PIX GPU Captures](https://learn.microsoft.com/gaming/gdk/_content/gc/tools-console/xbox-tools-and-apis/pix/gpu/pix-gpu-capture). 
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
  
[d3d12_x](../../d3d12_x/d3d12_x_members.md)
  
