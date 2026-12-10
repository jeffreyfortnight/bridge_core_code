---
author: jbourdon
title: "PIX Texture Mip Stats"
description: "PIX Texture Mip Statistics."
kindex:
- PIX, Texture Stats
- Texture Mip Stats (PIX)
- PIX Texture Mip
ms.author: jbourdon
ms.topic: article
edited: 12/05/2022
ms.date: '08/01/2022'
permissioned-type: private
---

# PIX Texture Mip Statistics

The PIX Texture Mip Statistics tab shows the list of textures sampled from the graphics queue for the current GPU capture. For each texture, you get basic information, usage statistics, as well as a link to the associated [API Object](../tools\tools-console\pix/pix.md).

![PIX GPU Texture Mip Stats tab](pix_gpu_texture_mip_stats.png)

The available statistics are:

* Min Mip Requested: The minimum mip LOD value recorded for any sample generated against this resource, before clamping is applied.
* Min Mip Request Count: The number of samples at the minimum mip LOD generated against this resource.
* Clamped Sample Count: The number of samples generated against this resource that were clamped by the resource and/or sampler min LOD clamps and would otherwise have used a lower mip LOD.

## What's next

To interpret this sample for the purposes of texture streaming, look for nonzero Clamped Sample Count. This indicates that scene rendering desired a more detailed (lower) mip LOD value than what was allowed by the min LOD clamps currently in place. Then look at the Min Mip Requested value, which indicates the level to which mip LODs should be populated (and the min LOD clamps set to encompass).

## Known limitations

* Texture sampling performed from the async compute queue is not tracked.
* A single draw call or dispatch can not sample from more than 256 descriptors.

## See also  

 [Resources](../tools\tools-console\pix/pix.md)

 [Analyzing GPU performance](../features\graphics\overviews\presentations\xdd2024/gpu-performance-tips-and-tricks.md)

 [PIX](./pix-gpu-resources.md)


