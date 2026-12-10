---
author: sdgmiller
title: "PIXGpuBeginCapture (Xbox One family)"
description: "Starts the PIX GPU capture process."
kindex: ID3D12CommandQueue::PIXGpuBeginCapture
ms.author: mattbron
ms.topic: reference
edited: 07/30/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12CommandQueue::PIXGpuBeginCapture (Xbox One family)  
  
Starts the PIX GPU capture process.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
HRESULT PIXGpuBeginCapture(  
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
  
This function starts a PIX GPU capture in which multiple frames are captured until the [PIXGpuEndCapture](../tools\tools-console\pix/pix.md) method is called. The data captured by this function is stored as an .xpix file on the console, but only after the `PIXGpuEndCapture` method is called. You must copy the file to your development PC before analysis. For more information about PIX GPU captures, see [PIX GPU Captures](https://learn.microsoft.com/gaming/gdk/_content/gc/tools-console/xbox-tools-and-apis/pix/gpu/pix-gpu-capture).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** d3d12_x.h  
  
**Library:** d3d12_x.lib  
  
**Supported platforms:** Xbox One family  
  
<a id="seealsoSection"></a>
  
## See also
  
[PIXGpuCaptureNextFrame](../tools\tools-console\pix/pix.md)  
[ID3D12CommandQueue](./id3d12commandqueue_beginevent_public.md)  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
  


