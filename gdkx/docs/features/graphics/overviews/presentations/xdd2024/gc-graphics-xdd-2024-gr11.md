---
title: "Mesh and Texture Viewer Extensibility"
description: "Describes the Mesh and Texture Viewer extensibility feature"
kindex: 
ms.topic: article
permissioned-type: private
ms.date: 02/05/2025
---

# Mesh and Texture Viewer extensibility

[Presentation video](https://developer.microsoft.com/games/events/devdays/en-dev-days-2024/mesh-and-texture-viewer-extensibility/)

## Abstract

PIX includes a new extensibility feature for creating helpful custom visualizations, specifically for textures and meshes. This presentation provides some practical examples of how to use this feature to create your own visualizations by writing simple compute shaders.

## Summary

* Mesh and Texture Viewer extensibility: you can use this viewer to reinterpret buffers or images by using custom compute shaders, giving you new visualization methods.
* Extensibility programming model: explains the programming model, shader code injection, access to resources via special registers, and functions for emitting data back to the viewers, providing a robust framework for developers.
* Demonstration: the presentation showcases several visualizer examples, such as depthLogReverseCs.hlsl and stencilPalletizedCs.hlsl, demonstrating the viewer's versatility.

## Learning objectives

* Understand the extensibility of the Mesh and Texture Viewer in PIX for Xbox.
* Learn how to output data, which will be displayed in the viewer as a mesh or texture, with a dedicated API.
* Get to know the extensibility programming model and how PIX injects internal implementation code when compiling shaders.
* Explore the use of special registers to access resources available to the selected draw or dispatch.
* Learn how to send resulting data back to the Mesh and Texture Viewer using special functions.
* Review examples of visualizers such as depthLogReverseCs.hlsl, stencilPalletizedCs.hlsl, arrayQuiltCs.hlsl, cubemapUnwrapCs.hlsl, and infNanCs.hlsl.