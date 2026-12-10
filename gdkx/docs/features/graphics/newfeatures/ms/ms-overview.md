---
author: sdgmiller
title: "Mesh Shader introduction (contents)"
description: "Provides an overview of the Direct3D 12 Mesh Shader pipeline."
kindex:
- MS
- Mesh Shaders, Introduction
ms.topic: article
edited: 02/14/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Mesh Shader pipeline overview

RTX Turing and AMD RDNA 2.0 GPUs introduce a new geometry-processing pipeline. This pipeline consists of two new programmable shader stages&mdash;the Amplification Shader and Mesh Shader&mdash;and doesn't use the input assembler and tessellator hardware. Both stages are compute-like, exposing threadgroups and using generated thread IDs as the only supplied inputs, but also provide functionality pertinent to submitting geometry processing.

This new paradigm has the effect of offloading the index/vertex fetches to programmable shaders, allowing them to scale with GPU core count and memory bandwidth. This side-steps a growing bottleneck of the input assembler and facilitates launching work into the GPU at an improved and consistent rate. It also provides an interface for early culling of geometry at several granularities, down to the per-primitive level, in a pipelined way with onchip memory.

**Figure 1.  The stages of the Mesh Shader pipeline. Green-tinted stages are programmable. Blue-tinted stages are fixed-function.**

![Stage diagram of the Mesh Shader pipeline](ms_mesh_shader_pipeline.png)

## Mesh Shaders

Mesh Shaders (MS) are essentially compute shaders featuring stage-specific intrinsics to export vertices, indices, and primitive data to the primitive assembler. All data must be explicitly fetched from constant buffer views (CBVs) and shader resource views (SRVs) in shader code.

This means that developers will need to readjust their view of draw calls to be more in line with the workflow of compute shaders. The shader author determines the threadgroup size and how each thread is used to complete the workload. They'll have access to shader wave intrinsics and groupshared memory to share data and efficiently build a list of primitives for rasterization.

**Figure 2.  Visualization of the GPU work dispatched from a DispatchMesh(4, 1, 1) call with a Mesh Shader&ndash;only pipeline bound. Like compute shaders, DispatchMesh requires threadgroup counts in the x-, y-, and z-dimensions. This dispatches the specified number of Mesh Shader threadgroups for execution.**

![Visualization of the work dispatched from a DispatchMesh command with a bound Mesh Shader&ndash;only pipeline.](ms_pipeline.png)

## Amplification Shaders

The Amplification Shader (AS) is an optional stage that precedes the Mesh Shader stage. This stage is also compute-like with the ability to dynamically dispatch a cluster of Mesh Shader threadgroups. Each threadgroup computes its own number of Mesh Shader threadgroups to dispatch. Each threadgroup also consists of up to 16 KB of shared, custom payload data to be passed to its spawned Mesh Shader threadgroups. This data may be exported directly from groupshared memory.

The functionality of Amplification Shaders enables shader programs to dynamically reduce or amplify their workload based on custom criteria. This unlocks the possibility of efficient, lower-granularity culling or custom tessellation.

**Figure 3.  Visualization of dispatching an AS-MS pipeline state (PS) object. Some AS threadgroups will choose to dispatch MS threadgroups. Others might dispatch none.**

![Visualization of the work dispatched from a DispatchMesh command with a bound AS-MS pipeline.](ms_as_pipeline.png)

## In this section  
  


## See also  
[Xbox Series X&#124;S graphics feature overviews](../features\graphics/graphics-newfeatures-toc.md)  
[Graphics overview](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist\methods/id3d12graphicscommandlist_dispatchx.md)  
[Graphics](../features\graphics\overviews/graphics.md)  


