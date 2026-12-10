---
author: sdgmiller
title: "Raytracing introduction (contents)"
description: "Provides an overview of raytracing support on Xbox Series X&#124;S hardware."
kindex:
- DXR, Overview
- Raytracing, Overview
- Raytracing and DXR
- DirectX Raytracing
- BVH, Raytracing Introduction
- XDXR, Overview
ms.author: adamile
ms.topic: article
edited: 02/19/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Raytracing and DXR

Announced in March 2018 and released in October 2018, DirectX Raytracing (DXR) added raytracing-specific capabilities to the DirectX 12 API. Combined with dedicated raytracing hardware in consumer-grade desktop GPUs, the era of real-time raytracing in Windows PC video games truly began.

Now, with the launch of the Xbox Series consoles, (Xbox Series S and Xbox Series X), those same capabilities are available for the first time to console game developers. With support for the DXR API on Xbox, Xbox DXR (XDXR) extensions and direct, low-level access to the custom-built raytracing hardware, Xbox developers have the freedom to adopt raytracing in their titles in the way that best suits their needs.

## In this section  
  
[Raytracing hardware design](./rt-hardware-design.md)  
Describes the custom-designed Xbox Series X&#124;S GPU hardware features that implement raytracing.

[XDXR (Xbox DXR)](./rt-xdxrbestpractices.md)  
Describes the implementation details about how DirectX Raytracing (DXR) is implemented on Xbox Series X&#124;S.

[XDXR BVH Builders](./rt-bvhbuilders.md)  
Describes the BVH builder systems included in XDXR.

[XDXR Standalone Traversal](./rt-standalone.md)  
Describes the XDXRStandaloneTraverse header which replaces DXR 1.1 RayQuery.TraceRayInline() support.

[BVH Compression](./rt-compression.md)  
Provides an overview of BVH Compression / Decompression on Xbox Series X&#124;S hardware.

[XDXR Offline RTPSO](./rt-offlinertpso.md)  
Describes offline RTPSO system for XDXR.

[XDXR best practices and recommendations](./rt-xdxrbestpractices.md)  
Provides best practices and recommendations for using Xbox DXR (XDXR) on Xbox Series X&#124;S consoles.

[XDXR k-DOP Optimization](./rt-kdop.md)  
XDXR implements a scalable technique called an \"apex point map\" to mitigate the performance impact of rotating instances.


## See also  
[Xbox Series X&#124;S graphics feature overviews](../features\graphics/graphics-newfeatures-toc.md)  
[Graphics overview](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist\methods/id3d12graphicscommandlist_dispatchx.md)  
[Graphics](../features\graphics\overviews/graphics.md)  
[Xfest 2022: Best Practices for Raytracing on Xbox Series X&#124;S](../../overviews/presentations/xfest2022/gc-graphics-xfest-2022-gr09.md)


