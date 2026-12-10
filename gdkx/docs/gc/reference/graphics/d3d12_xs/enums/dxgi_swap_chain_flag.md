---
author: sdgmiller
title: "DXGI_SWAP_CHAIN_FLAG (Xbox Series consoles)"
description: "Options for swap-chain behavior."
kindex: DXGI_SWAP_CHAIN_FLAG
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# DXGI_SWAP_CHAIN_FLAG (Xbox Series consoles)  

Options for swap-chain behavior.    

## Syntax  
  
```cpp
typedef enum DXGI_SWAP_CHAIN_FLAG    
{  
    DXGI_SWAP_CHAIN_FLAG_NONPREROTATED = 1,  
    DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH = 2,  
    DXGI_SWAP_CHAIN_FLAG_GDI_COMPATIBLE = 4,  
    DXGI_SWAP_CHAIN_FLAG_RESTRICTED_CONTENT = 8,  
    DXGI_SWAP_CHAIN_FLAG_RESTRICT_SHARED_RESOURCE_DRIVER = 16,  
    DXGI_SWAP_CHAIN_FLAG_DISPLAY_ONLY = 32,  
    DXGIX_SWAP_CHAIN_FLAG_QUANTIZATION_RGB_FULL = 0,  
    DXGIX_SWAP_CHAIN_FLAG_QUANTIZATION_RGB_LIMITED = 0x00100000,  
    DXGIX_SWAP_CHAIN_FLAG_COLORIMETRY_sRGB_TO_REC709 = 0x00200000,  
    DXGIX_SWAP_CHAIN_MATCH_OTHER_CONSOLES = ( DXGIX_SWAP_CHAIN_FLAG_QUANTIZATION_RGB_FULL ),  
    DXGIX_SWAP_CHAIN_MATCH_XBOX360_AND_PC = ( DXGIX_SWAP_CHAIN_FLAG_QUANTIZATION_RGB_FULL | DXGIX_SWAP_CHAIN_FLAG_COLORIMETRY_sRGB_TO_REC709 ),  
    DXGIX_SWAP_CHAIN_FLAG_COLORIMETRY_RGB_BT2020_ST2084 = 0x00800000,  
    DXGIX_SWAP_CHAIN_FLAG_AUTOMATIC_GAMEDVR_TONEMAP = 0x02000000,  
} DXGI_SWAP_CHAIN_FLAG  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| DXGI_SWAP_CHAIN_FLAG_NONPREROTATED | Set this flag to turn off automatic image rotation; that is, do not perform a rotation when transferring the contents of the front buffer to the monitor.
Use this flag to avoid a bandwidth penalty when an application expects to handle rotation. This option is valid only during full-screen mode.   |  
| DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH | Set this flag to enable an application to switch modes by calling IDXGISwapChain::ResizeTarget.
When switching from windowed to full-screen mode, the display mode (or monitor resolution) will be changed to match the dimensions of the application window.   |  
| DXGI_SWAP_CHAIN_FLAG_GDI_COMPATIBLE | Set this flag to enable an application to render using GDI on a swap chain or a surface.<br/>This will allow the application to call IDXGISurface1::GetDC on the 0th back buffer or a surface.<br/>This flag is not applicable for Direct3D 12.   |  
| DXGI_SWAP_CHAIN_FLAG_RESTRICTED_CONTENT | Set this flag to indicate that the swap chain might contain protected content; therefore, the operating system supports the creation of the swap chain only when driver and hardware protection is used. If the driver and hardware do not support content protection, the call to create a resource for the swap chain fails. <br/>Direct3D 11:  This enumeration value is supported starting with Windows 8.   |  
| DXGI_SWAP_CHAIN_FLAG_RESTRICT_SHARED_RESOURCE_DRIVER | Set this flag to indicate that shared resources that are created within the swap chain must be protected by using the driver's mechanism for restricting access to shared surfaces.<br/>Direct3D 11:  This enumeration value is supported starting with Windows 8.   |  
| DXGI_SWAP_CHAIN_FLAG_DISPLAY_ONLY | Set this flag to restrict presented content to the local displays. Therefore, the presented content is not accessible via remote accessing or through the desktop duplication APIs.<br/>This flag supports the window content protection features of Windows. Applications can use this flag to protect their own onscreen window content from being captured or copied through a specific set of public operating system features and APIs.<br/>If you use this flag with windowed (HWND or IWindow) swap chains where another process created the HWND, the owner of the HWND must use the SetWindowDisplayAffinity function appropriately in order to allow calls to IDXGISwapChain::Present or IDXGISwapChain1::Present1 to succeed.<br/>Direct3D 11:  This enumeration value is supported starting with Windows 8.   |  
| DXGIX_SWAP_CHAIN_FLAG_QUANTIZATION_RGB_FULL | Deprecated   |  
| DXGIX_SWAP_CHAIN_FLAG_QUANTIZATION_RGB_LIMITED | Deprecated   |  
| DXGIX_SWAP_CHAIN_FLAG_COLORIMETRY_sRGB_TO_REC709 | Deprecated   |  
| DXGIX_SWAP_CHAIN_MATCH_OTHER_CONSOLES | Deprecated   |  
| DXGIX_SWAP_CHAIN_MATCH_XBOX360_AND_PC | Deprecated   |  
| DXGIX_SWAP_CHAIN_FLAG_COLORIMETRY_RGB_BT2020_ST2084 | Deprecated   |  
| DXGIX_SWAP_CHAIN_FLAG_AUTOMATIC_GAMEDVR_TONEMAP | Deprecated   |  
  
## Remarks  
  
This enumeration is used by the DXGI_SWAP_CHAIN_DESC structure and the IDXGISwapChain::ResizeTarget method.

This enumeration is also used by the DXGI_SWAP_CHAIN_DESC1 structure.

You don't need to set DXGI_SWAP_CHAIN_FLAG_DISPLAY_ONLY for swap chains that you create in full-screen mode with the IDXGIFactory::CreateSwapChain method because those swap chains already behave as if DXGI_SWAP_CHAIN_FLAG_DISPLAY_ONLY is set. That is, presented content is not accessible by remote access or through the desktop duplication APIs.

Swap chains that you create with the IDXGIFactory2::CreateSwapChainForHwnd, IDXGIFactory2::CreateSwapChainForCoreWindow, and IDXGIFactory2::CreateSwapChainForComposition methods are not protected if DXGI_SWAP_CHAIN_FLAG_DISPLAY_ONLY is not set and are protected if DXGI_SWAP_CHAIN_FLAG_DISPLAY_ONLY is set. When swap chains are protected, screen scraping is prevented and, in full-screen mode, presented content is not accessible through the desktop duplication APIs.

When you call IDXGISwapChain::ResizeBuffers to change the swap chain's back buffer, you can reset or change all DXGI_SWAP_CHAIN_FLAG flags.  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

