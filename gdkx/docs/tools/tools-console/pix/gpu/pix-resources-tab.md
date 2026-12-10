---
author: aablackm
title: "PIX Resources view"
description: "PIX Resource view."
kindex:
- PIX Resources View
- PIX, Resources View
- GPU Resources View (PIX)
ms.topic: article
edited: 01/10/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# PIX Resources view

The Resources view provides general information about the resources in your capture as shown in the following figure. 

![PIX GPU Resources tab](pix_gpu_resources_tab.png)

Depending on the resource type, there are different fields to describe the resource. Resources can be viewed by type by using the drop-down menu next to the filter bar. The types of resources are as follows: textures, shaders, buffers, acceleration structures, and unbound resources.
General information is specified in the table. For more specific information, open the Info panel.

In addition, it's possible to view resource history by opening the Resource History panel. It shows you how the resource was accessed throughout the capture. Selecting entries in the history table takes you to the resource at that particular event in the Pipeline view. If you suspect that a resource is corrupted, this helps you see which events have utilized or modified the resource and determine which events are suspect.

## What's next

View the edits that were made with [PIX Edits](../tools\tools-console\pix/pix.md).

## See also  

 [Analyzing GPU performance](../features\graphics\overviews\presentations\xdd2024/gpu-performance-tips-and-tricks.md)

 [PIX](./pix-gpu-resources.md)



