---
author: sdgmiller
title: "Variable Rate Shading introduction (contents)"
description: "Provides an overview of the Variable Rate Shading feature."
kindex:
- VRS, Overview
- Variable Rate Shading Overview
ms.author: jianyelu
ms.topic: article
edited: 03/03/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Variable Rate Shading overview

Variable Rate Shading (VRS) is a new Direct3D 12 hardware and software feature to enable allocation of rendering performance/power at varying rates across the rendered image. Visually, there are cases where shading rate can be reduced with little or no reduction in perceptible output quality, leading to "free" performance.

The 1911 Microsoft Game Development Kit (GDK) for Xbox Series X&#124;S includes support of VRS Tier 2 on Xbox Series X&#124;S hardware. Sample code is available that demonstrates the usage of VRS. This feature will continue to be updated in subsequent Microsoft Game Development Kit (GDK) releases.

## In this section  

[Why Variable Rate Shading?](./why-vrs.md)  
Describes why the Variable Rate Shading feature is useful.

[Variable Rate Shading feature design](./vrs-feature.md)  
Describes the feature design of Variable Rate Shading.

[Variable Rate Shading Direct3D 12 API preview](./vrs-api.md)  
Provides an overview of the Direct3D 12 API for Variable Rate Shading.


## See also  
[Xbox Series X&#124;S graphics feature overviews](../features\graphics/graphics-newfeatures-toc.md)  
[Graphics overview](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist\methods/id3d12graphicscommandlist_dispatchx.md)  
[Graphics](../features\graphics\overviews/graphics.md)  
[Xfest 2019: Variable-rate shading and sparse lighting](../../overviews/presentations/xfest2019/gc-graphics-xfest-2019-gr08.md)


