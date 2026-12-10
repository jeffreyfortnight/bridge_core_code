---
author: sdgmiller
title: "Native resource management for Xbox One"
description: "A brief introduction to the Xbox Graphics (XG) library."
ms.assetid: 83ab838d-5639-605c-acef-f2052ddd5f85
kindex:
- Resources, Buffers, and Textures
- Subresource management
- ESRAM
- Graphics memory management
ms.author: mattlee
ms.topic: article
edited: 06/21/2019
ms.date: '08/01/2022'
permissioned-type: private
---


# Native resource management for Xbox One

## Xbox Graphics (XG) for native resource preparation  


The Xbox Graphics library (XG) is an auxiliary graphics library that's used for preparing resources and other graphics-related tasks that are performed outside the bounds of the Direct3D runtime interfaces. XG is similar to XGraphics in the Xbox 360 XDK.   


The XG library provides several APIs that allow you to interact with Xbox One hardware native resource layouts and resource memory. XG contains APIs to do the following.   

   *  Determine the size and layout of native texture resource memory, including subresources (MIP maps and array/volume slices)  
   *  Index and copy texels from linear ordering to swizzled ordering, and vice versa
   *  Create hardware native texture descriptors for resource layouts, and create resource layouts from hardware texture descriptors
   *  Compute address swizzle bits used for bank rotation of render target surfaces
   *  Compress and decompress surface data for the delta color compression (DCC) hardware feature in the Xbox One X GPU

The XG library is provided in two forms: a runtime version that can be linked with your title and a 64-bit PC build for offline use that runs on any Windows system, including desktop and server platforms. The offline build of XG can be incorporated into content tools or build systems.

Use xg_x.dll and xg_x.lib.   

For more information, see [XG reference](/gaming/xbox-nda-docs/_content/gc/reference/graphics/xg__nr/xg_members).   


## Resource placement in memory for buffers and textures  


To create the offline/placement resources at runtime that you pre-process using the [XG library](/gaming/xbox-nda-docs/_content/gc/reference/graphics/xg__nr/xg_members), call these methods of **ID3D12Device**:   

   *  [ID3D12Device::CreatePlacedResourceX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_createplacedresourcex)  
   *  [ID3D12Device::CreateComponentPlacedResourceX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_createcomponentplacedresourcex)  


 [D3D12XBOX_COMPONENT_PLACED_ADDRESSES](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_component_placed_addresses) is a structure that is used with the [ID3D12Device::CreateComponentPlacedResourceX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_createcomponentplacedresourcex) method. This method is similar to [ID3D12Device::CreatePlacedResourceX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_createplacedresourcex), but allows the title to specify up to four separate virtual addresses that represent the individual pieces of the resource.   


In some situations, the [ID3D12Device::CreatePlacedShaderResourceViewX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_createplacedshaderresourceviewx) and [ID3D12Device::CreatePlacedUnorderedAccessViewX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_createplacedunorderedaccessviewx) APIs can be used to skip over the resource creation step and create resource view descriptors directly from a graphics virtual address and resource format and dimensions.

<a id="ID4EPAAC"></a>



## Using direct memory access (DMA) engines for rapid compression/decompression  


There are four hardware direct memory access (DMA) engines on the Xbox One GPU, three of which are available for use by Game OS titles. You can access the three DMA engines by using either the standard copy command list and queue (D3D12_COMMAND_LIST_TYPE_COPY) or the Xbox One extension [ID3D12XboxDmaCommandList](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12xboxdmacommandlist/id3d12xboxdmacommandlist) interface. These DMA engines can be used to move data rapidly, and compress and decompress data. The DMA engines can copy any data located within graphics memory, including graphics resources and even data intended only for CPU use.