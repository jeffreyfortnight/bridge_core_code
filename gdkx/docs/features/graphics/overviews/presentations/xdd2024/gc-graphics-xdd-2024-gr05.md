---
title: "Mesh shaders: Tales from the trenches"
description: "Discusses the implementation of Mesh Shaders on Xbox"
kindex: 
ms.topic: article
permissioned-type: private
ms.date: 02/05/2025
---

# Mesh shaders: Tales from the trenches

[Presentation video](https://developer.microsoft.com/games/events/devdays/en-dev-days-2024/mesh-shaders-tales-from-the-trenches/)

## Abstract

Multiple Xbox titles have now shipped with Mesh Shaders. This presentation covers performance, RAM optimization, best practices, including Xbox console specifics, tips and tricks. In addition, performance data and implementation details from both Avatar Frontiers of Pandora™ from Ubisoft and Alan Wake 2® from Remedy Entertainment are presented. 

## Summary

* Mesh Shader implementation: explains the execution of Mesh Shaders on the GPU, detailing the typical structure of Meshlets and the transformation of an index buffer into an array of Meshlets.
* Meshlet size considerations: discusses the trade-offs involved in choosing the size of meshlets, taking into account factors like culling efficiency and vertex sharing.
* Culling techniques: various culling techniques are examined, including per-meshlet and per-triangle culling, and their effects on performance are analyzed.
* Title achievements on Xbox: case studies from Avatar Frontiers of Pandora™ from Ubisoft and Alan Wake 2® from Remedy Entertainment are highlighted, demonstrating the performance enhancements achieved with Mesh Shaders.
* Best practices for Xbox: recommendations for effectively using Mesh Shaders on Xbox hardware are provided, with insights about amplification shaders versus ExecuteIndirect instancing, culling, efficient handling of 24-bit indices, and memory optimization.

## Learning objectives

* Understand the typical implementation of Mesh Shaders and Meshlets on Xbox.
* Learn about the structure and processing of Meshlets, including various trade offs.
* Explore different Mesh Shader implementations, including pass-through and with per-triangle culling.
* Get to know the effect of Meshlet size on culling efficiency and vertex sharing.
* Compare per-meshlet and per-triangle culling techniques and their applications.
* Analyze real-world examples of performance improvements and RAM savings that are achieved with Mesh Shaders in titles like Avatar: Frontiers of Pandora™ and Alan Wake 2®.
* Learn the best practices for implementing Mesh Shaders on Xbox, including instancing, culling, and handling 24-bit triangle indexes.
* Understand techniques for saving RAM with Mesh Shaders, such as compressing mesh data and optimizing vertex RAM use.


