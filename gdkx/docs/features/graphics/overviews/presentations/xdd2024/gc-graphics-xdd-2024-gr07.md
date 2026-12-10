---
title: "Xbox raytracing: Performance and optimization"
description: "This presentation describes performance advice and tooling for raytracing on Xbox"
kindex: 
ms.topic: article
permissioned-type: private
ms.date: 02/05/2025
---

# Xbox raytracing: Performance and optimization

[Presentation video](https://developer.microsoft.com/games/events/devdays/en-dev-days-2024/xbox-raytracing-performance-and-optimization/)

## Abstract

This presentation focuses on strategies for improving raytracing performance in your title. The PIX Bounding Volume Hierarchy (BVH) Viewer is demonstrated, along with how to use it to gain insights about your BVH quality, including some updates for the latest Microsoft Game Development Kit (GDK). General raytracing performance tips are provided. Explanations about how to use Xbox extensions for finer-grained control over your BVH build are also covered.

## Summary

* Xbox raytracing: discusses Xbox raytracing performance and optimization, featuring key insights from Xbox Graphics and Advanced Technology Group (ATG) teams
* PIX updates: examines the PIX BVH Viewer, highlighting new features, performance enhancements, and significant latency reductions
* Performance tips: offers tips for aligning meshes to world axes and using the PIX BVH Viewer to understand costs
* Offline builder: describes the Offline BVH Builder's various data structures and options for performance and memory optimization
* Conclusion: provides additional resources and contact information for further support

## Learning objectives

* Understand the new features and tools in the PIX BVH Viewer.
* Learn how to diagnose and address performance issues in raytracing content by using the PIX BVH Viewer.
* Gain insights into optimizing raytracing performance on Xbox.
* Explore the PIX Raytracing Pipeline State Object (RTPSO) and Shader Trace features to identify where raytracing passes are spending time.
* Discover performance tips for ensuring meshes are well-aligned to Bottom Level Acceleration Structures (BLAS) build space and using Inline Raytracing for performance gains.
* Get the most out of the Offline BVH Builder by understanding relevant data structures, optional inputs, and tradeoffs of different build options.