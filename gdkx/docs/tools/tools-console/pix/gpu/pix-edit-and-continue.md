---
author: aablackm
title: "PIX Edit and Continue"
description: "The Edit and Continue feature of PIX enables editing and re-running shader code and compile options from within PIX, with the results of the changes made being readily visible. You can see the difference in the render targets, see the modified code, and compare the tables of performance counters."
kindex:
- PIX Edit and Continue
- PIX, Edit and Continue
- Edit and Continue (PIX)
ms.topic: article
edited: 01/10/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# PIX Edit and Continue

Shader Edit and Continue (as shown in the following figure) provides the ability to modify high-level shader language (HLSL) code, GPU instructions, and Compiler Options and see the resulting effects. For example, to performance and output. Additionally, you can switch between the original and edited states for comparison. Saving your capture also saves the edits you made, so you can easily pick up where you left off or send the capture to another developer to view the edits you made. You can view all the edits in the [PIX Edits](../tools\tools-console\pix/pix.md) tab.

![PIX GPU Edit and Continue feature](pix_gpu_edit_and_continue.png)  

If you have any modifications, the Edit button turns yellow. The button is at the top right side of your PIX window. Click the button, and you can choose from the following:

1. **Apply** (the keyboard shortcut is F6): Apply the changes to all events.
2. **Apply to Global ID** (the keyboard shortcut is Shift+F6): Apply the changes to the selected Global ID.
3. **Show original**: See the original code, instructions of options.  


You can run the shader against any of the previously mentioned options.


## See also  

 [Using PIX with shaders](../tools\tools-console\pix/pix.md)

 [PIX](./pix-gpu-resources.md)



