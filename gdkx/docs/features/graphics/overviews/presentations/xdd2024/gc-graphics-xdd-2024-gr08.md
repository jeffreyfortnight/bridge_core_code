---
title: "GPU performance tips and tricks"
description: "This presentation discusses GPU performance tips and tricks for Xbox consoles."
kindex: 
ms.topic: article
permissioned-type: private
ms.date: 02/05/2025
---

# GPU performance tips and tricks

[Presentation video](https://developer.microsoft.com/games/events/devdays/en-dev-days-2024/gpu-performance-tips-and-tricks/)

## Abstract

The Advanced Technology Group (ATG) does performance reviews for many games before they ship. Common performance problems are seen across many titles. This talk presents several common performance issues, shows how to identify them by using PIX, and provides recommended solutions. Resources are provided to help developers identify and address common GPU performance issues in their games.

## Summary

* Microsoft Game Development Kit (GDK) updates: recent GDK enhancements include improved enhanced barriers, mesh shader oversubscription, updated 3D texture swizzle mode, the new `XGSuggestSwizzleMode` API, rasterizer ordered view (ROV) support, and Xbox Series S memory optimizations.
* Parameter cache bottleneck: explores parameter cache writes, benchmarks, unused vertex export removal, parameter packing rules, real-world examples, manual packing, 16-bit floating point (FP16) attributes, and packing strategies.
* Back-to-back copies and clears: discusses buffer copy, non-overlapped buffer copies, API and performance choices, and custom multi-copy shader for improved performance.
* Geometry: addresses issues with excessive small triangles, completely culled draws, and triangles outside the view frustum.
* Variable rate shading (VRS): covers VRS savings, tips, shading rate image computation, and accidental VRS disabling.
* Display planes: provides information about display planes, UI compositing recommendations, and High Dynamic Range (HDR) display planes.
* AMD FidelityFX™ Super Resolution (FSR): shares FSR performance numbers and suggestions.
* Xbox Series S scaling: highlights console differences, geometry processing, offline pipeline state objects (PSOs), and additional memory savings.
* Async compute: offers async suggestions, multiple async compute pipes use, and shader limits.
* Delta Color Compression (DCC) and texture compatibility: discusses DCC and texture compatibility usage.
* Context rolls: provides context roll information, Dr. PIX experiments for context rolls, and ways to reduce context rolls.
* Miscellaneous: includes tips on matching viewport and render target size, using 2 MB pages for depth buffers, constant buffer value math, and converting a full-screen quad pixel shader (PS) to a compute shader (CS).

## Learning objectives

* Understand the highlights from recent GDK updates, including enhanced barriers, oversubscription for mesh shaders, and Xbox Series S memory savings.
* Learn about parameter cache bottlenecks, including parameter cache writes, benchmark, and parameter packing strategies.
* Explore back-to-back copies and clears, including memory copy, API choices, performance choices, and custom multi-copy shaders for better performance.
* Gain insights into geometry processing, including issues with small triangles, culled draws, and triangles outside the view frustum.
* Discover the benefits and tips for using VRS, including VRS savings, computing shading rate image, and avoiding accidental disabling of VRS.
* Understand the use of display planes, including UI compositing recommendations and HDR compositing.
* Learn about FSR performance numbers and suggestions for optimizing FSR.
* Understand the differences between Xbox Series X and Xbox Series S, including geometry processing and memory savings.
* Explore async compute suggestions, including using multiple async compute pipes and shader limits.
* Learn about DCC and texture compatibility use.
* Gain insights into context rolls, including ways to reduce them.
* Discover miscellaneous tips, including matching viewport and render target size, using 2 MB pages for depth buffers, and converting a full-screen quad PS to a CS.