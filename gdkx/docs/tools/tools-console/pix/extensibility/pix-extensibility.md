---
author: jbourdon
title: "Extensibility (contents)"
description: "Describes the extensibility options."
kindex:
- extensibility
- extension
- PIX
ms.author: jbourdon
ms.topic: article
edited: '09/22/2023'
ms.date: '09/22/2023'
permissioned-type: private
---

# Extensibility

Please note that extensibility is currently a ***preview feature***. It is turned off by default. If you want to enable it, you have to explicitly opt-in 
in the settings. Please see the [settings section](../tools\tools-console\pix/pix.md) for more information.

Extensibility allows you to do mainly two things:
1. Extend the [pipeline view](../gpu/pix-gpu-pipeline-view.md) [texture viewer](../gpu/pix-texture-viewer.md) to run a custom compute shader which 
can read any resource bound to any stage of the pipeline and output a 2D texture displayed in the viewer.
2. Extend the [pipeline view](../gpu/pix-gpu-pipeline-view.md) [mesh viewer](../gpu/pix-mesh-viewer.md) to run a custom compute shader which can read any 
resource bound to any stage of the pipeline and output both an index buffer and a vertex buffer to be displayed in the viewer.

## In this section

[Settings](../tools\tools-console\pix/pix.md)

Describes the settings available for extensibility.

[Texture Viewer Extensibility](../tools\tools-console\pix/pix.md)

Describes how to use extensibility in the texture viewer.

[Mesh Viewer Extensibility](../tools\tools-console\pix/pix.md)

Describes how to use extensibility in the mesh viewer.

[HLSL API](../tools\tools-console\pix/pix.md)

## See also

[Microsoft Game Development Kit (GDK) game development: environment and tools](../_content/TOC.md)


