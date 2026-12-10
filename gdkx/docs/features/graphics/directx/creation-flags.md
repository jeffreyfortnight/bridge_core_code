---
author: sdgmiller
title: "Direct3D creation and usage on Xbox One"
description: "There are some differences between Direct3D on Xbox One versus Windows regarding runtime selection, swap resources, planar video formats, getting the full-screen state, HLSL, and the Windows Imaging Component (WIC)."
kindex:
- Direct3D Creation Flags and Supported Formats on Xbox One
- D3D_DRIVER_TYPE, overview
- Swap chain
- Swap resource
- Planar video formats
- Full-screen state
- WIC resources
- High Level Shader Language (HLSL)
ms.author: mattbron
ms.topic: article
edited: 06/21/2019
ms.date: '08/01/2022'
permissioned-type: private
---


# Direct3D creation and usage on Xbox One
There are some differences between Direct3D on Xbox One versus Windows regarding runtime selection, swap resources, planar video formats, getting the full-screen state, high-level shader language (HLSL), and the Windows Imaging Component (WIC).   
   *  [Runtime selection](#ID4EWB)  
   *  [Swap resources](#ID4EGC)  
   *  [Planar video formats](#ID4E5C)  
   *  [Getting the full-screen state](#ID4ERD)  
   *  [High-level shader language (HLSL)](#ID4EYE)  
   *  [Windows Imaging Component (WIC)](#ID4EBG)  


<a id="ID4EWB"></a>



## Runtime selection  


For Xbox One title apps, the Windows Advanced Rasterization Platform (WARP) adapter is unavailable. ID3D12Debug::EnableDebugLayer may be used to enable debug validation in the runtime, though not through the traditional layering employed for Windows. ID3D12Debug::SetProcessDebugFlags may also be used to select an instrumented runtime that supports PIX profiling and runs with performance closer to that of retail.

<a id="ID4EGC"></a>



## Swap resources


Xbox One doesn't support swap chains, instead allowing for direct presentation of displayable resource objects. It's left to the title to create and manage its own pool of swap resources. For more information about changes to presentation, see [Presentation and frame scheduling on Xbox One](./frame-scheduling-and-presentation.md).   

Currently, the formats that are supported for swap resources are listed as follows. The difference between some formats is simply the color ordering.   

   *  DXGI_FORMAT_B8G8R8A8_UNORM  
   *  DXGI_FORMAT_R8G8B8A8_UNORM  
   *  DXGI_FORMAT_B8G8R8A8_UNORM_SRGB  
   *  DXGI_FORMAT_R8G8B8A8_UNORM_SRGB  
   *  DXGI_FORMAT_R10G10B10A2_UNORM  



<a id="ID4E5C"></a>



## Planar video formats  


The currently supported video formats for Xbox One are NV12, P010, P016, 420_opaque, and NV11.   


For more information, see [DXGI_FORMAT enumeration](/windows/desktop/api/dxgiformat/ne-dxgiformat-dxgi_format).   

<a id="ID4ERD"></a>



## Getting the full-screen state  


**GetFullScreenState** can't be called on Xbox One. This is because swap chains can't be created, and the method is only for desktop DirectX applications. Instead, if you need to know when your first graphics are shown to the user, call ID3D12Device::GetFrameStatisticsX with the D3D12XBOX_FRAME_STATISTICS_TYPE_DISPLAY type.   


You should assume that your game window stays in the same state as long as your game window is in the running process lifetime management (PLM) state.   


For more information, see:
   * [Xbox Game Life Cycle](../../../gdk-dev/console-dev/overviews/xbox-game-life-cycle.md)


<a id="ID4EYE"></a>



## High-level shader language (HLSL)  


The high-level shader language (HLSL) on Xbox One is a full implementation of [Microsoft HLSL](https://docs.microsoft.com/windows/win32/api/).aspx).   


HLSL and the [graphics pipeline](https://docs.microsoft.com/windows/win32/api/).aspx) are documented on Microsoft Docs. However, there are a number of small documentation errors:   

   *  **GetRenderTargetSamplePosition** is listed as returning a UINT, but this method actually returns a **float2**.   
   *  The return type UINT doesn't apply in the shader language. The correct value is lowercase **uint** or spelled out as **unsigned int**.   


<a id="ID4EBG"></a>



## Windows Imaging Component (WIC)  


The Windows Imaging Component (WIC) is an extensible platform that provides a low-level API for digital images.   


Xbox One supports WIC2. For details about the new features of WIC2, see [What's New in WIC](/windows/win32/wic/what-s-new-in-wic-for-windows-8-1). For details about the WIC format, see [Windows Imaging Component](/windows/win32/wic/-wic-lh) or [DirectXTex wiki on GitHub](https://github.com/microsoft/DirectXTex/wiki/DirectXTex).


There are a number of caveats to the Xbox One title (Game OS) support of WIC.   

   *  Photo metadata policy expressions aren't supported.  
   *  The HD Photo / JPEG-XR codec (identified by GUID_ContainerFormatWmp and with the file extensions .jxr, .hdp, and .wdp) aren't supported.   
   *  The BMP codec doesn't support some older GDI-specific format variants.  
   *  Some pixel format conversions aren't supported.  
      *  GUID_WICPixelFormat48bppRGBFixedPoint  
      *  GUID_WICPixelFormat48bppBGRFixedPoint  
      *  GUID_WICPixelFormat16bppGrayFixedPoint  
      *  GUID_WICPixelFormat96bppRGBFixedPoint   
      *  GUID_WICPixelFormat64bppRGBAFixedPoint  
      *  GUID_WICPixelFormat64bppBGRAFixedPoint  
      *  GUID_WICPixelFormat128bppRGBAFixedPoint   
      *  GUID_WICPixelFormat64bppRGBAHalf  
      *  GUID_WICPixelFormat48bppRGBHalf  
      *  GUID_WICPixelFormat32bppRGBE   
      *  GUID_WICPixelFormat16bppGrayHalf  
      *  GUID_WICPixelFormat32bppGrayFixedPoint  
      *  GUID_WICPixelFormat64bppRGBFixedPoint   
      *  GUID_WICPixelFormat128bppRGBFixedPoint  
      *  GUID_WICPixelFormat64bppRGBHalf  
      *  GUID_WICPixelFormat64bppPRGBAHalf  
      *  All CMYK formats, and nChannel formats   

See the [Windows Imaging Component (WIC) On Xbox](../features\graphics/image-processing-overview.md) for related information.


<a id="ID4EABAC"></a>



