---
author: sdgmiller
title: "Overview of Direct3D 12 on the Microsoft Game Development Kit (GDK)"
description: "Direct3D 12 on Xbox One provides a low-level, high-performance API similar to Direct3D 12 on PC."
ms.assetid: 5542db1e-70bd-6f3b-d183-4bb820bdef7f
kindex:
- Overview of Direct3D 12 on the Microsoft Game Development Kit (GDK)
- D3D12.x
- Direct3D 12.x
ms.topic: article
edited: 12/23/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# Overview of Direct3D 12 on the Microsoft Game Development Kit


Direct3D 12 on Microsoft Game Development Kit (GDK) provides a low-level, high-performance API similar to Direct3D 12 on PC. Direct3D 12.x is tailored for the ultimate console graphics performance for both CPU and GPU. Many of the changes to Direct3D from the Windows version are because the Microsoft GDK Game OS uses a single specific hardware platform, and Game OS titles require very high graphics performance.   


Direct3D 12 extensions have been added to the Microsoft Game Development Kit (GDK).   

   *  [Documentation for Direct3D 12](#ID4ECB)  
   *  [Samples that use Direct3D 12 on the Microsoft Game Development Kit (GDK)](#ID4EAC)  
   *  [Header files](#ID4E6C)  
   *  [Return values for D3D12.x methods](#ID4END)  
   *  [DirectX Tool Kit utility libraries](#ID4E5D)  



<a id="ID4ECB"></a>



## Documentation for Direct3D 12  



The API is the same for Direct3D 12 on the Microsoft Game Development Kit (GDK) (D3D12.x) and Direct3D 12 on PC (D3D12 on PC), except for the Xbox extensions.   

   *  The documentation for D3D12 on PC is available at Microsoft Docs: [Direct3D 12 graphics](/windows/win32/direct3d12/direct3d-12-graphics). The documentation for D3D12 on PC also applies to Direct3D 12 on Xbox One.   
   *  The engineering specs for Direct3D features can be found on GitHub at [DirectX-Specs](../features\graphics/directx-specs.md).
   *  The Xbox extensions for Direct3D 12 are documented only in the Gaming eXtensions Development Kit (GXDK). For more information, see [d3d12_x](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/d3d12_x_members). The GXDK documentation doesn't duplicate the documentation for D3D12 on PC, but only covers the Microsoft Game Development Kit (GDK) extensions (API items that are specific to D3D12.x).   



<a id="ID4EAC"></a>



## Samples that use Direct3D 12 on  on the Microsoft Game Development Kit (GDK) 


Some samples have been updated to be compatible with D3D12.x, and some samples were created for D3D12.x. 


To download the latest samples, see the following locations:

* [Xbox-ATG-Samples](https://github.com/microsoft/Xbox-ATG-Samples/tree/main/XDKSamples/Graphics)  
* [XGD Fast Downloads](https://aka.ms/xgddl), under file type Developer Education Materials and build/version All NDA Samples  


To compile and run the D3D12.x version of a sample, in the **Solution Configuration** drop-down menu, select an option that contains "12", such as **Debug12**.   


<a id="ID4E6C"></a>



## Header files  


The header file for D3D12.x is `d3d12_x.h`. The default location of this header file is `C:\Program Files (x86)\Microsoft GDK\build_number\GXDK\gameKit\Include\d3d12_x.h`. Note that this is the *default location*. You will have to determine the path based on where you install the Microsoft Game Development Kit (GDK). This header file contains almost exactly the same set of API items as the desktop header `d3d12.h`, but some API items aren't implemented yet for Xbox One.   
> [!NOTE]
> In the previous example path, *build_number* represents the build installed on your system (for example, 190700).

<a id="ID4END"></a>



## Return values for D3D12.x methods  


In most cases, if a method is declared in d3d12_x.h, and returns an HRESULT, but the method isn't yet supported on Xbox One, the method returns the error code **E_NOTIMPL**, meaning "Not Implemented."   


Some non-implemented methods that return an HRESULT return S_OK instead of E_NOTIMPL because the method will never do anything on the Microsoft Game Development Kit (GDK). The method is effectively a no-op.   


Some non-implemented methods that return an HRESULT return S_OK instead of E_NOTIMPL because a sample calls the method, but the sample doesn't actually rely on the method. For example, the SimpleCompute sample has options for both asynchronous and synchronous compute operation. This sample runs synchronous by default, but has initialization code that calls async compute and would trigger a premature exit if the non-implemented method returned E_NOTIMPL.   

<a id="ID4E5D"></a>



## DirectX Tool Kit utility libraries  


The  DirectX Tool Kit for DirectX 12 has utility libraries to simplify programming DirectX. The design is intended to be general Direct3D 12 as much as possible, only using Xbox specifics where necessary for platform support. This codebase is published to GitHub as a Microsoft organizational project: [DirectXTK12](https://github.com/Microsoft/DirectXTK12). 





There are test suites for these libraries: [directxtk12test](https://github.com/walbourn/directxtk12test). 





<a id="ID4EZF"></a>



## See also  
 [d3d12_x](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/d3d12_x_members)

 [Differences between Direct3D 12 on a Windows PC and the Microsoft Game Development Kit (GDK)](./d3d12x-differences-from-pc.md)

 [Direct3D 12 reference](https://docs.microsoft.com/windows/win32/api/).aspx)




