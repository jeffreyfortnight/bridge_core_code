---
author: sdgmiller
title: "DXGIXBOX_MODE_DESC (Xbox Series consoles)"
description: "Describes a display mode."
kindex: DXGIXBOX_MODE_DESC
ms.author: copritch
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# DXGIXBOX_MODE_DESC (Xbox Series consoles)  

Describes a display mode.    

## Syntax  
  
```cpp
typedef struct DXGIXBOX_MODE_DESC {  
    UINT Width;  
    UINT Height;  
    DXGI_RATIONAL RefreshRate;  
    DXGI_FORMAT Format;  
    DXGI_MODE_SCANLINE_ORDER ScanlineOrdering;  
    DXGI_MODE_SCALING Scaling;  
    DXGIXBOX_MODE_FLAGS Flags;  
} DXGIXBOX_MODE_DESC  
```
  
### Members  
  
*Width*  
Type: UINT  
  
A value that describes the resolution width.  
  
*Height*  
Type: UINT  
  
A value describing the resolution height.  
  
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
  
*Flags*  
Type: [DXGIXBOX_MODE_FLAGS](../enums/dxgixbox_mode_flags.md)  
  
A member of the DXGIXBOX_MODE_FLAGS enumer type indicating Xbox Series X&#124;S specific display information. 
  
## Remarks  
  
This structure is used by the [IDXGIOutput::GetDisplayModeListX](../interfaces/IDXGIOutput/methods/idxgioutput_getdisplaymodelistx.md) method.
  
## Requirements  
  
**Header:** d3d12_xs.h    
**Supported Platforms**: Xbox Series consoles    
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

