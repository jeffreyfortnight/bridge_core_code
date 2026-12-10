---
author: sdgmiller
title: "DXGI_MODE_DESC (Xbox Series consoles)"
description: "Describes a display mode.  "
kindex: DXGI_MODE_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---


# DXGI_MODE_DESC (Xbox Series consoles)  

Describes a display mode.    

## Syntax  
  
```cpp
typedef struct DXGI_MODE_DESC {  
    UINT Width;  
    UINT Height;  
    DXGI_RATIONAL RefreshRate;  
    DXGI_FORMAT Format;  
    DXGI_MODE_SCANLINE_ORDER ScanlineOrdering;  
    DXGI_MODE_SCALING Scaling;  
} DXGI_MODE_DESC  
```
  
### Members  
  
*Width*  
Type: UINT  
  
A value that describes the resolution width. If you specify the width as zero when you call the IDXGIFactory::CreateSwapChain method to create a swap chain, the runtime obtains the width from the output window and assigns this width value to the swap-chain description. You can subsequently call the IDXGISwapChain::GetDesc method to retrieve the assigned width value.  
  
*Height*  
Type: UINT  
  
A value describing the resolution height. If you specify the height as zero when you call the IDXGIFactory::CreateSwapChain method to create a swap chain, the runtime obtains the height from the output window and assigns this height value to the swap-chain description. You can subsequently call the IDXGISwapChain::GetDesc method to retrieve the assigned height value.  
  
*RefreshRate*  
Type: DXGI_RATIONAL  
  
A DXGI_RATIONAL structure describing the refresh rate in hertz.  
  
*Format*  
Type: [DXGI_FORMAT](../enums/dxgi_format.md)  
  
A DXGI_FORMAT structure describing the display format.  
  
*ScanlineOrdering*  
Type: [DXGI_MODE_SCANLINE_ORDER](../enums/dxgi_mode_scanline_order.md)  
  
A member of the DXGI_MODE_SCANLINE_ORDER enumerated type describing the scanline drawing mode.  
  
*Scaling*  
Type: DXGI_MODE_SCALING  
  
A member of the DXGI_MODE_SCALING enumerated type describing the scaling mode.  
  
## Remarks  
  
Deprecated on Xbox.
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

