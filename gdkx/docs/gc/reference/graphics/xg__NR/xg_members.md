---
author: sdgmiller
title: "XG reference (API contents) (Xbox One family)"
description: "XG is an auxiliary graphics library used for preparing resources and for other graphics-related tasks performed outside the bounds of the Direct3D runtime interfaces."
ms.assetid: 16e5ecb4-13db-1f6e-8eba-405e5e54b4f0
kindex: XG reference
ms.author: mattlee
ms.topic: conceptual
edited: 07/17/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG reference (Xbox One family)  
XG is an auxiliary graphics library used for preparing resources and for other graphics-related tasks performed outside the bounds of the Direct3D runtime interfaces. Header: `xg.h`.   

> This section might not be up to date with the Microsoft Game Development Kit (GDK) and will be updated in a future release. D3D11 is not supported in the Microsoft Game Development Kit (GDK).
   
  
## Interfaces  
  
| Interface | Description |  
| --- | --- |  
| [XGTextureAddressComputer](./interfaces/XGTextureAddressComputer/xgtextureaddresscomputer.md) | Holds a computed texture layout for a specified texture resource. Also holds the additional state that allows the user to perform texture element microtiling and macrotiling. |  
  
## Functions  
  
| Function | Description |  
| --- | --- |  
| [XGComputeBankRotationAddress](./functions/xgcomputebankrotationaddress.md) | Computes a bank-rotated address for a 2D tiled surface. |  
| [XGComputeBufferLayout](./functions/xgcomputebufferlayout.md) | Computes the hardware alignment for a buffer. |  
| [XGComputeOptimalDepthStencilTileModes](./functions/xgcomputeoptimaldepthstenciltilemodes.md) | Computes the correct tile modes for the specified depth stencil configuration. |  
| [XGComputeOptimalTileMode](./functions/xgcomputeoptimaltilemode.md) | Computes the bandwidth-optimal tile mode for the specified texture configuration. |  
| [XGComputeTexture1DLayout](./functions/xgcomputetexture1dlayout.md) | Computes the hardware layout for a 1D texture. |  
| [XGComputeTexture2DLayout](./functions/xgcomputetexture2dlayout.md) | Computes the hardware layout for a 2D texture. |  
| [XGComputeTexture3DLayout](./functions/xgcomputetexture3dlayout.md) | Computes the hardware layout for a 3D texture. |  
| [XGComputeTileShape](./functions/xgcomputetileshape.md) | Returns the shape of a single-tiled resource tile for the specified format. |  
| [XGCreateTexture1DComputer](./functions/xgcreatetexture1dcomputer.md) | Creates a texture address computer object for the specified description of a 1D texture. |  
| [XGCreateTexture2DComputer](./functions/xgcreatetexture2dcomputer.md) | Creates a texture address computer object for the specified description of a 2D texture. |  
| [XGCreateTexture3DComputer](./functions/xgcreatetexture3dcomputer.md) | Creates a texture address computer object for the specified 3D texture description. |  
| [XGCreateTextureComputer](./functions/xgcreatetexturecomputer.md) | Creates a texture address computer object for the specified D3D12-style resource description. |  
| [XGCreateTextureComputerFromDescriptor](./functions/xgcreatetexturecomputerfromdescriptor.md) | Creates a texture address computer object for the specified texture descriptor. |  
| [XGCreateTextureComputerWithPitch](./functions/xgcreatetexturecomputerwithpitch.md) | Creates a texture address computer object for a Direct3D12-style resource description. |  
| [XGDecodeDCC](./functions/xgdecodedcc.md) | Decodes (decompresses) a delta color compressed surface. |  
| [XGEnableExclusiveLocking](./functions/xgenableexclusivelocking.md) | Enable or disable exclusive locking of texture-address computation APIs. |  
| [XGEncodeDCC](./functions/xgencodedcc.md) | Encodes (compresses) a surface by using delta color compression (DCC). |  
| [XGEnterExclusiveLock](./functions/xgenterexclusivelock.md) | Enters an exclusive lock used to synchronize calls to XGSetHardwareVersion with the creation of the XG texture computer. |  
| [XGLeaveExclusiveLock](./functions/xgleaveexclusivelock.md) | Leaves an exclusive lock used to synchronize calls to XGSetHardwareVersion with the creation of the XG texture computer. |  
| [XGSetHardwareVersion](./functions/xgsethardwareversion.md) | Configures XG for the specified hardware version. |  
| [XGValidateDepthStencilTileMode](./functions/xgvalidatedepthstenciltilemode.md) | Checks whether the specified tile mode is valid for the depth stencil format and sample count. |  
| [XGValidateJpegFile](./functions/xgvalidatejpegfile.md) | Validates a JPEG file for hardware decoding. |  
  
## Structures  
  
| Structure | Description |  
| --- | --- |  
| [XG_BUFFER_DESC](./structs/xg_buffer_desc.md) | Describes a buffer resource. |  
| [XG_DCC_OPTIONS](./structs/xg_dcc_options.md) | Establishes the Delta Color Compression (DCC) configuration options. |  
| [XG_DESCRIPTOR_TEXTURE_VIEW](./structs/xg_descriptor_texture_view.md) | Represents a native binding descriptor for a texture. |  
| [XG_MIPLEVEL_LAYOUT](./structs/xg_miplevel_layout.md) | Describes a single mip level in the hardware layout of a texture. |  
| [XG_PACKED_MIP_DESC](./structs/xg_packed_mip_desc.md) | Describes the tile structure of a tiled resource with mipmaps. |  
| [XG_PLANE_LAYOUT](./structs/xg_plane_layout.md) | Describes a mip chain in the hardware layout of a texture. |  
| [XG_RESOURCE_DESC](./structs/xg_resource_desc.md) | Describes an XG resource. |  
| [XG_RESOURCE_LAYOUT](./structs/xg_resource_layout.md) | Describes the entire hardware layout of a single resource. |  
| [XG_SAMPLE_DESC](./structs/xg_sample_desc.md) | Describes multi-sampling parameters for a resource. |  
| [XG_SUBRESOURCE_TILING](./structs/xg_subresource_tiling.md) | Controls tiling of subresources. |  
| [XG_TEXTURE1D_DESC](./structs/xg_texture1d_desc.md) | Describes a 1D texture for the XG texture layout APIs. |  
| [XG_TEXTURE2D_DESC](./structs/xg_texture2d_desc.md) | Describes a 2D texture for the XG texture layout APIs. |  
| [XG_TEXTURE3D_DESC](./structs/xg_texture3d_desc.md) | Describes a 3D texture for the XG texture layout APIs. |  
| [XG_TILE_SHAPE_ELEMENTS](./structs/xg_tile_shape_elements.md) | Stores the width, height, and depth of a tile, in elements. |  
| [XG_TILE_SHAPE](./structs/xg_tile_shape.md) | Stores a tile's width, height, and depth, in texels. |  
| [XG_VALIDATED_JPEG_DESC](./structs/xg_validated_jpeg_desc.md) | Holds the validation results of a JPEG file stream. |  
  
## Enumerations  
  
| Enumeration | Description |  
| --- | --- |  
| [XG_BIND_FLAG](./enums/xg_bind_flag.md) | Specifies how a resource is to be bound to the pipeline. |  
| [XG_CPU_ACCESS_FLAG](./enums/xg_cpu_access_flag.md) | Specifies the types of CPU access allowed for a resource. |  
| [XG_DCC_COLOR_TRANSFORM](./enums/xg_dcc_color_transform.md) | Establishes the color transformation performed before Delta Color Compression (DCC). |  
| [XG_DCC_COMPRESSION_LEVEL](./enums/xg_dcc_compression_level.md) | Establishes the maximum Delta Color Compression (DCC) unit size. |  
| [XG_FORMAT](./enums/xg_format.md) | Resource data formats which includes fully-typed and typeless formats. |  
| [XG_HARDWARE_VERSION](./enums/xg_hardware_version.md) | Represents the different hardware versions in the Xbox One family of devices. |  
| [XG_PLANE_USAGE](./enums/xg_plane_usage.md) | Represents the intended usage of a plane in a texture resource. |  
| [XG_RESOURCE_DIMENSION](./enums/xg_resource_dimension.md) | Identifies the type of a resource. |  
| [XG_RESOURCE_MISC_FLAG](./enums/xg_resource_misc_flag.md) | Identifies options for resources. |  
| [XG_TEXTURE_LAYOUT](./enums/xg_texture_layout.md) | Specifies the options for a texture layout. On Xbox, this enumeration includes Xbox extension members. |  
| [XG_TILE_MODE](./enums/xg_tile_mode.md) | Represents the tile mode used by a 1D, 2D, or 3D texture. Special usages of texturesâ€”such as depth, stencil, and presentable buffersâ€”require the use of specific tile mode indices. |  
| [XG_USAGE](./enums/xg_usage.md) | Identifies the expected usage of resources during rendering. The usage directly reflects whether a resource is accessible by the CPU and/or GPU. |  
| [XG12_RESOURCE_MISC_FLAG](./enums/xg12_resource_misc_flag.md) | Identifies options for resources. |  

 
   

 
 

  
