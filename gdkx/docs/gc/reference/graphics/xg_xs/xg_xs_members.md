---
author: sdgmiller
title: "xg_xs (Xbox Series consoles)"
description: "Reference topics for xg_xs.h."
kindex: xg_xs
ms.author: xgdev
ms.topic: conceptual
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# xg_xs (Xbox Series consoles)  



  
## Enumerations  
  
| Enumeration | Description |  
| --- | --- |  
| [XG_DCC_COMPRESSION_LEVEL](./enums/xg_dcc_compression_level_xs.md) | Establishes the maximum Delta Color Compression (DCC) unit size. |  
| [XG_HARDWARE_VERSION](./enums/xg_hardware_version_xs.md) | Represents the different hardware versions in the Xbox One family of devices. |  
| [XG_SUGGEST_SWIZZLE_MODE_FLAGS](./enums/xg_suggest_swizzle_mode_flags.md) | Flags that affect the selection of swizzle modes. |  
| [XG_SWIZZLE_MODE](./enums/xg_swizzle_mode.md) | Enumeration of swizzle modes that select texture swizzling patterns. |  
| [XG_TEXTURE_LAYOUT](./enums/xg_texture_layout_xs.md) | Specifies the options for a texture layout. On Xbox, this enumeration includes Xbox extension members. |  
  
## Functions  
  
| Function | Description |  
| --- | --- |  
| [XGComputeOptimalDepthStencilSwizzleMode](./functions/xgcomputeoptimaldepthstencilswizzlemode.md) | Computes the correct swizzle mode for the specified depth stencil configuration. |  
| [XGComputeOptimalSwizzleMode](./functions/xgcomputeoptimalswizzlemode.md) | Computes the bandwidth-optimal swizzle mode for the specified texture configuration. |  
| [XGConvertExtensionTextureLayoutToSwizzleMode](./functions/xgconvertextensiontexturelayouttoswizzlemode.md) | Converts an Xbox extension XG_TEXTURE_LAYOUT value to the equivalent XG_SWIZZLE_MODE value. |  
| [XGConvertSwizzleModeToExtensionTextureLayout](./functions/xgconvertswizzlemodetoextensiontexturelayout.md) | Converts an XG_SWIZZLE_MODE value to the equivalent extension XG_TEXTURE_LAYOUT value. |  
| [XGCreateBVHComputer](./functions/xgcreatebvhcomputer_xs.md) | Creates a BVH computer with which to decompress and deserialize BVHs |  
| [XGCreateBVHComputer2](./functions/xgcreatebvhcomputer2_xs.md) | Creates a BVH computer with which to decompress and deserialize BVHs |  
| [XGDecodeDCC](./functions/xgdecodedcc_xs.md) | Decodes (decompresses) a delta color&ndash;compressed surface. |  
| [XGEncodeDCC](./functions/xgencodedcc_xs.md) | Encodes (compresses) a surface by using delta color compression (DCC). |  
| [XGInitializeLibrary](./functions/xginitializelibrary_xs.md) | Performs one-time allocation and initialization of global state within XG_XS. |  
| [XGSuggestSwizzleMode](./functions/xgsuggestswizzlemode.md) | Computes the correct swizzle mode for the specified resource description. |  
| [XGTerminateLibrary](./functions/xgterminatelibrary_xs.md) | Deallocates global state within XG_XS. |  
| [XGValidateDepthStencilSwizzleMode](./functions/xgvalidatedepthstencilswizzlemode.md) | Checks whether the specified swizzle mode is valid for the depth stencil format and sample count. |  
  
## Interfaces  
  
| Interface | Description |  
| --- | --- |  
| [XGBVHComputer](./interfaces/XGBVHComputer/xgbvhcomputer_xs.md) | Provides an interface for deserializing and decompressing raytracing acceleration structures (i.e. BVHs). |  
| [XGTextureAddressComputer](./interfaces/XGTextureAddressComputer/xgtextureaddresscomputer_xs.md) | Holds a computed texture layout for a specified texture resource. Also holds the additional state that allows the user to perform texture element swizzling. |  
  
## Structures  
  
| Structure | Description |  
| --- | --- |  
| [XG_BUFFER_DESC](./structs/xg_buffer_desc_xs.md) | Describes a buffer resource, using a Direct3D 11-style structure. |  
| [XG_MIPLEVEL_LAYOUT](./structs/xg_miplevel_layout_xs.md) | Describes a single mip level in the hardware layout of a texture. |  
| [XG_PLANE_LAYOUT](./structs/xg_plane_layout_xs.md) | Describes a mip chain or metadata surface in the hardware layout of a texture. |  
| [XG_SWIZZLE_PATTERN_INFO](./structs/xg_swizzle_pattern_info.md) | Describes a swizzle pattern for a hardware texture layout. |  
| [XG_TEXTURE1D_DESC](./structs/xg_texture1d_desc_xs.md) | Describes a 1D texture for the XG texture layout APIs.  |  
| [XG_TEXTURE2D_DESC](./structs/xg_texture2d_desc_xs.md) | Describes a 2D texture for the XG texture layout APIs. |  
| [XG_TEXTURE3D_DESC](./structs/xg_texture3d_desc_xs.md) | Describes a 3D texture for the XG texture layout APIs. |  
