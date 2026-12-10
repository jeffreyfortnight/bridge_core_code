---
title: "GPU-driven rendering with mesh shaders in Alan Wake 2"
description: "Describes GPU-driven rendering with mesh shaders in Alan Wake 2"
kindex: 
ms.topic: article
permissioned-type: private
ms.date: 02/05/2025
---

# GPU-driven rendering with mesh shaders in Alan Wake 2®

[Presentation video](https://developer.microsoft.com/games/events/devdays/en-dev-days-2024/gpu-driven-rendering-with-mesh-shaders-in-alan-wake-2/)

## Abstract

Remedy Entertainment’s Alan Wake 2 features vast and highly detailed outdoor environments with dense vegetation. Compared to Control, Remedy’s previous game, the level of geometric complexity increased so much that it was necessary to move to a GPU-driven rendering pipeline. This talk covers the design and technical details needed to make it perform well. Mesh shaders are a core part of this pipeline and allow for efficient culling and rendering of meshlets to take full advantage of the Xbox Series X|S GPU.

## Summary

* CPU culling is insufficient in modern games featuring high-quality photogrammetry scanned assets that are used in large quantities. GPU-driven rendering becomes a necessity to remain performant.
* GPU-driven rendering using meshlets and mesh shaders provides a natural fit for the current generation of console hardware. It’s possible to do much more precise culling using meshlets as the culling primitive (in Alan Wake 2 the visible primitives went from 200M to just 10.6M!).
* Per-primitive culling in a mesh shader is a performance win on RDNA 2 GPUs, even though it might not be such a good idea on other PC GPUs. It’s advisable to try this on Xbox Series X|S.
* Recent GDKs have improved overall mesh shader occupancy considerably on Xbox Series X|S.
* Re-Z is a worthwhile optimization to try on alpha-test heavy passes (like drawing vegetation).

## Learning objectives

* Understand the architecture and process of GPU-driven rendering.
* Learn about the generation and importance of meshlet data for efficient culling.
* Explore various culling techniques including frustum, contribution, normal cone, and occlusion culling.
* Gain insights into the implementation and benefits of mesh shaders in modern graphics pipelines.
* Discover the advantages of Re-Z in rendering alpha-tested geometry.
* Recognize the performance improvements and flexibility achieved through the integration of mesh shaders into the Northlight® engine.