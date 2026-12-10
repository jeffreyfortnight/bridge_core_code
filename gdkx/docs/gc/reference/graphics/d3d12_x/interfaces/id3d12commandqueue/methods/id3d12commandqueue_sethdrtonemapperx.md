---
author: sdgmiller
title: "SetHDRToneMapperX (Xbox One family)"
description: "Sets a High Dynamic Range (HDR) tone mapper used to produce a Standard Dynamic Range (SDR) image at runtime when an HDR game enables automatic tone mapping. The SDR image is used for GameDVR, streaming, and broadcasting, but not for screenshots. Screenshots are always produced automatically by the system."
kindex:
- ID3D12CommandQueue::SetHDRToneMapperX
- SetHDRToneMapperX
ms.author: mattbron
ms.topic: reference
edited: 07/30/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12CommandQueue::SetHDRToneMapperX (Xbox One family)  

Sets a High Dynamic Range (HDR) tone mapper used to produce a Standard Dynamic Range (SDR) image at runtime, when an HDR title enables automatic tone mapping for Xbox One.

## Syntax  
  
```cpp
HRESULT SetHDRToneMapperX(  
         ID3D12Resource* pHDRToneMapper  
)  
```  
  
### Parameters  
  
*pHDRToneMapper* &nbsp;&nbsp;\_In\_opt\_  
Type: ID3D12Resource*  

Pointer to a 3D texture that encodes a title's HDR tone mapper into a 3D lookup table (LUT). Pass a nullptr to use a default tone mapper during automatic tone mapping.
  
### Return value

Type: HRESULT
  
An HRESULT return value.

## Remarks

The SDR image is used for GameDVR, streaming, and broadcasting, but not for screenshots. Screenshots are always produced automatically by the system. This API is only applicable to auto tone mapping on Xbox One and does not affect auto tone mapping for Xbox Series X&#124;S consoles. Refer to the automatic tone mapping section in [High Dynamic Range (HDR) Output](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/overviews/hdr-support).  

A texture must have a size of 32x32x32 and a format of [DXGI_FORMAT_R10G10B10A2_UNORM](https://learn.microsoft.com/windows/win32/api/dxgiformat/ne-dxgiformat-dxgi_format). Values in the LUT should encode SDR colors that are linear and not gamma corrected. Refer to the HDRAutoToneMapping sample.

## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12CommandQueue](./id3d12commandqueue_beginevent_public.md)  
[GameDVR and broadcasting](https://learn.microsoft.com/gaming/gdk/_content/gc/system/overviews/gamedvr-broadcast)
  

