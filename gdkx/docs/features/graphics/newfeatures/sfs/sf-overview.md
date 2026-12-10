---
author: sdgmiller
title: "Sampler feedback introduction (contents)"
description: "Provides an overview of the Sampler Feedback hardware, API design, and recommended title usage."
kindex:
- SFS, Overview
- Sampler Feedback, Overview
ms.author: mattlee
ms.topic: article
edited: 02/24/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Sampler Feedback overview

Sampler Feedback is a new Direct3D 12 hardware and software feature for retrieving texture sampling patterns from the GPU hardware. Previously, these sampling patterns were an internal implementation detail of GPU hardware that was inaccessible to titles. Titles can now use this sampling pattern data for many purposes, including tiled texture streaming and texture shading.

The Microsoft Game Development Kit (GDK) for Xbox Series X&#124;S includes full support for the Xbox Series X&#124;S GPU sampler feedback hardware, including Direct3D 12 API and high-level shader language (HLSL) compiler support. Sample code is available that demonstrates a texture streaming implementation by using Sampler Feedback to drive tile-based streaming decisions.

## In this section  

[Why Sampler Feedback](./why-sf.md)  
Describes why the Sampler Feedback feature is useful.

[Sampler Feedback GPU hardware design](./sf-gpu-design.md)  
Describes the custom-designed Xbox Series X&#124;S GPU hardware features that implement Sampler Feedback.

[Sampler Feedback Direct3D 12 API preview](./sf-api-design.md)  
Provides an overview of the Direct3D 12 API preview for Sampler Feedback.

[Sampler Feedback for Streaming (SFS) usage example](./sfs-usage.md)  
Provides a sample project demonstration for using Sampler Feedback for Streaming (SFS).


## See also  
[Xbox Series X&#124;S graphics feature overviews](../features\graphics/graphics-newfeatures-toc.md)  
[Graphics overview](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist\methods/id3d12graphicscommandlist_dispatchx.md)  
[Graphics](../features\graphics\overviews/graphics.md)  


