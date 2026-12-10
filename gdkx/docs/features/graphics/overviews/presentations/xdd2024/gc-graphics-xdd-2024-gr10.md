---
title: "Xbox raytracing: 2024 update"
description: "Describes Xbox raytracing updates in 2024"
kindex: 
ms.topic: article
permissioned-type: private
ms.date: 02/05/2025
---

# Xbox raytracing: 2024 update

[Presentation video](https://developer.microsoft.com/games/events/devdays/en-dev-days-2024/xbox-raytracing-2024-update/)

## Abstract

This presentation provides an update on raytracing for Xbox, with a focus on new APIs to help improve your game's performance. Improvements to Inline Raytracing, a new bounding volume hierarchy (BVH) `Statistics` API, and recent information about on-disk BVH compression are covered.

## Summary

* Xbox raytracing 2024 update: this update enhances APIs and boosts performance, streamlining the Xbox raytracing experience.
* BVH compression: the March 2024 Microsoft Game Development Kit (GDK) introduces new APIs for BVH compression and decompression, optimizing performance.
* In-place rehydration: the new in-place rehydration process for BVHs minimizes the memory footprint during decompression.
* Performance gains: `InlineAHS` enhances performance by 15-20 % in scenes with Any Hit shaders.

## Learning objectives

* Understand the new templated `InlineAHS` and `InlineIS` functions for improved AnyHit and Intersection logic.
* Learn about the new templated Ray Flags using High-Level Shader Language (HLSL) 2021 for Inline Raytracing.
* Gain insights into the offline BVH `Feedback` API for better raytracing performance optimization.
* Explore the new BVH compression and decompression methods, including in-place rehydration.
* Learn about the history and evolution of BVH compression methods.
* Discover the benefits of the new universal BVH compression format supported by both CPU and GPU decompression paths.
* Learn how to implement these new features in Xbox development.