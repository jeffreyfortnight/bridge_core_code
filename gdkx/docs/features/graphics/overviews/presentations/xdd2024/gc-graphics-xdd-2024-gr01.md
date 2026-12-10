---
title: "Fine-tuned loadout: Optimizing Call of Duty<sub>®</sub> rendering for Xbox"
description: "Describes CDN Texture Streaming, a technique used to reduce package size in Call of Duty<sub>®</sub> games on Xbox consoles while retaining high fidelity imagery."
kindex: 
ms.topic: article
permissioned-type: private
ms.date: 02/05/2025
---

# Fine-tuned loadout: Optimizing Call of Duty<sub>®</sub> rendering for Xbox

[Presentation video](https://developer.microsoft.com/games/events/devdays/en-dev-days-2024/optimizing-call-of-duty-rendering-for-xbox/)

## Abstract

Microsoft worked closely with the developers of Call of Duty<sub>®</sub>: Modern Warfare<sub>®</sub> II, Call of Duty<sub>®</sub>: Modern Warfare<sub>®</sub> III, and Call of Duty<sub>®</sub>: Warzone<sub>™</sub>   to get as much performance as possible from Xbox One family consoles and Xbox Series consoles. This presentation covered high-capacity feature scalability, enhanced DirectX Shader Compiler (DXC) strategies, and the use of Direct3D 12.x extensions to produce the ideal balance of high frame rate and compelling visuals across several hardware and game mode targets.

## Summary

* Optimization: Infinity Ward has enhanced the performance and responsiveness of Call of Duty<sub>®</sub> rendering on Xbox by implementing twelve optimization strategies.
* Game versions: the discussion covered multiple versions of Call of Duty<sub>®</sub>, emphasizing their compatibility with various platforms and game modes.
* Technical details: the presentation provided in-depth technical insights into rendering techniques.

Optimization strategies

1. GameDVR SwapChain: utilizing dedicated hardware on Xbox Series X|S for performance gains and memory savings 
1. Volumetric swizzle with tiling mode overrides: adjusting texture swizzle modes for optimal Unordered Access View (UAV) access
1. Xbox Iterative Compiler (XIC): compiling shaders multiple times with different options for improved performance
1. Wave32 pixel shaders: using 32-bit masks and operations to improve occupancy and performance
1. MSAA with DCC: combining MSAA with DCC for efficient rendering
1. Overlapped clear and copy operations: reducing synchronization latency by overlapping resource clears and copies
1. Pseudo Enhanced Barriers: emulating enhanced barriers for reduced sync latency and flexible resource aliasing
1. Shader prefetching: prefetching shaders to reduce load times and improve performance
1. 120 Hz: ensuring no effect on cross-play fairness while implementing 120 Hz support
1. Variable refresh rate (VRR) tearing: implementing VRR and managing tearing for a smoother experience
1. Xbox Series S considerations: adjusting settings for the Xbox Series S to maintain cross-play fairness and performance
1. Scalability settings: managing game performance across different Xbox models with scalability settings

## Learning objectives

* Learn about the twelve optimization strategies deployed to enhance Call of Duty<sub>®</sub> rendering for Xbox.
* Explore the specific techniques used, such as volumetric swizzle/tiling mode overrides, Xbox Iterative Compiler (XIC), and more.
* Evaluate the impact of these optimizations on game performance, including improved responsiveness and reduced latency.
* Understand considerations for Xbox Series S to ensure cross-play fairness and optimal performance.
* Recognize the importance of scalability settings in managing game performance across different Xbox consoles.