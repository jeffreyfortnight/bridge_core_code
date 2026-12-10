---
author: sdgmiller
title: "Xbox One overview of graphics (contents)"
description: "Describes how Xbox One graphics are based on customized versions of DirectX 12 and a high-performance GPU."
kindex: Graphics overview
ms.author: jianyelu
ms.topic: article
edited: 07/11/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Xbox One overview of graphics 

This section describes how Xbox One graphics are based on customized versions of DirectX 12 and a high-performance GPU.

## In this section  
  
[Xbox One GPU Compute Units](../whitepapers/xbox-one-gpu-compute-units.md)  
Gives a detailed description pf the compute unit (CU), a GPU core capable of independent execution of shader code.

[Xbox One GPU Memory Access: ONION, GARLIC, and more](../whitepapers/xbox-one-gpu-memory-access.md)  
Discusses the Xbox One GPU memory system, including the ONION and GARLIC buses, ESRAM, and the texture cache hierarchy. Also covers using PIX to profile memory traffic.

[Overview of XG Memory](../d3d12x/xg-memory-overview.md)  
Describes XG Memory, an auxiliary runtime library for creating specialized memory mappings for Xbox One titles.

[Caches and Coherency on the Xbox One GPU](../whitepapers/caches-and-coherency-on-xbox-one-gpu.md)  
Examines the GPU as a pipeline and describes data coherency and synchronization in terms of moving through the pipeline.

[How Do VMEM Instructions Work?](../whitepapers/how-do-vmem-instructions-work.md)  
Explains the vector memory class of shader instructions. A solid understanding of how VMEM instructions work is important for making the right decisions during the shader optimization process.

[Xbox One Occupancy Quick Reference](../whitepapers/xbox-one-occupancy-quick-reference.md)  
Provides an easy reference to factors influencing occupancy and also documents LDS bank conflicts. A thorough understanding of how occupancy works is essential in undertaking effective GPU optimization work.

[Checkerboard Rendering on Xbox One](../whitepapers/checkerboard-rendering-on-xbox-one.md)  
Describes checkerboard rendering (CBR), which is a novel graphics technique that reduces shader work without significant loss in image quality.

[Automatic Shader Modification for Checkerboard Rendering](../whitepapers/automatic-shader-modification-for-checkerboard-rendering.md)  
Describes automatic shader modification for checkerboard rendering (CBR).

[Xbox One Dynamic Resolution](../whitepapers/xbox-one-dynamic-resolution.md)  
Covers *dynamic resolution*, and the Xbox One hardware, APIs, and best practices for dynamically scaling a title's resolution in order to achieve a smooth frame rate while handling variations in scene-rendering complexity.

[Implementing an ESRAM Memory Manager (DirectX, Xbox One)](../whitepapers/xbox-one-esram-manager.md)  
Describes Enhanced Static Random Access Memory (ESRAM), the 32 MB of dedicated RAM that can only be directly accessed by the GPU. ESRAM is used with Direct3D resources, such as shadow maps, buffers, and textures. 

## See also 

[Graphics](./graphics.md)

