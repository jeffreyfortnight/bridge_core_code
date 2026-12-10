---
author: jbourdon
title: "Settings"
description: "Describes the PIX extensibility settings."
kindex:
- extensibility
- extension
- settings
- PIX
ms.author: jbourdon
ms.topic: article
edited: '09/26/2023'
ms.date: '09/26/2023'
permissioned-type: private
---

# PIX Extensibility Settings

Mesh and texture viewers extensibility is currently a preview feature. To enable it, you have to tick the checkbox labelled 
`Enable Custom Mesh and Texture Visualization (Preview Feature)`.

You can specify any number of folders for PIX to search for extensions (*.hlsl files) in the `Extensibility Paths` setting.

If your extension shaders use any `#include` of files not sitting next to the main HLSL extension files, you can specify search paths to those
in the `Extensibility Include Search Paths` setting.

![Settings](settings-00.png)   

## See also

[PIX](../gpu/pix-gpu-resources.md)

[Extensibility](../tools\tools-console\pix/pix.md)

[Texture Viewer Extensibility](../tools\tools-console\pix/pix.md)

[Mesh Viewer Extensibility](../tools\tools-console\pix/pix.md)

[HLSL API](../tools\tools-console\pix/pix.md)


