---
author: sdgmiller
title: "PIXGpuCaptureNextFrame (Xbox One family)"
description: "Captures the next frame of data for the GPU."
kindex: ID3D12CommandQueue::PIXGpuCaptureNextFrame
ms.author: mattbron
ms.topic: reference
edited: 07/30/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12CommandQueue::PIXGpuCaptureNextFrame (Xbox One family)  
  
Captures the next frame of data from the GPU.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
HRESULT PIXGpuCaptureNextFrame(  
         UINT Flags,  
         LPCWSTR lpOutputFileName  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters
  
*Flags* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The flags for controlling this PIX GPU capture, as a bitwise-OR combination of [D3D12XBOX_PIX_CAPTURE_FLAGS](../../../enums/d3d12xbox_pix_capture_flags.md) enumeration constants.  
  
*lpOutputFileName* &nbsp;&nbsp;\_In\_z\_  
Type: LPCWSTR  
  
The filename of the file in which to store the data.  
  
<a id="retvalSection"></a>
  
### Return value
  
Type: HRESULT  
  
One of the [Direct3D 12 return codes](https://msdn.microsoft.com/library/windows/desktop/dn706075(v=vs.85).aspx).  
  
<a id="remarksSection"></a>
  
## Remarks
  
This function performs a PIX GPU capture in which the next single frame is captured to a file on the console for later analysis, without having to call [PIXGpuBeginCapture](../tools\tools-console\pix/pix.md) or [PIXGpuEndCapture](../tools\tools-console\pix/pix.md). The data captured by this function is stored as an .xpix file on the console. You must copy the file to your development PC before analysis. For more information about PIX GPU captures, see [PIX GPU Captures](https://learn.microsoft.com/gaming/gdk/_content/gc/tools-console/xbox-tools-and-apis/pix/gpu/pix-gpu-capture).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** d3d12_x.h  
  
**Library:** d3d12_x.lib  
  
**Supported platforms:** Xbox One family  
  
<a id="seealsoSection"></a>
  
## See also
  
[ID3D12CommandQueue](./id3d12commandqueue_beginevent_public.md)  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
  


