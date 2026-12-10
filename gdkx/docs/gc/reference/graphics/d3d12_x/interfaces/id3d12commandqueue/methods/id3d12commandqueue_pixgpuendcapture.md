---
author: sdgmiller
title: "PIXGpuEndCapture (Xbox One family)"
description: "Ends the PIX GPU capture process."
kindex: ID3D12CommandQueue::PIXGpuEndCapture
ms.author: mattbron
ms.topic: reference
edited: 07/30/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12CommandQueue::PIXGpuEndCapture (Xbox One family)  
  
Ends the PIX GPU capture process.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
HRESULT PIXGpuEndCapture(  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters
  
None.  
  
<a id="retvalSection"></a>
  
### Return value
  
Type: HRESULT  
  
One of the [Direct3D 12 return codes](https://msdn.microsoft.com/library/windows/desktop/dn706075(v=vs.85).aspx).  
  
<a id="remarksSection"></a>
  
## Remarks
  
This function ends a PIX GPU capture previously started by invoking the [PIXGpuBeginCapture](../tools\tools-console\pix/pix.md) method, in which a number of frames are captured to a file on the console for later analysis. The data captured by this function is stored as an .xpix file on the console. You must copy the file to your development PC before analysis. For more information about PIX GPU captures, see [PIX GPU Captures](https://learn.microsoft.com/gaming/gdk/_content/gc/tools-console/xbox-tools-and-apis/pix/gpu/pix-gpu-capture).  
  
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
  


