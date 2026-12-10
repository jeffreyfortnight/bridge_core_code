---
author: anhwang
title: "PIX Memory Viewer"
description: "A viewer to show the console's current state in memory."
kindex:
- PIX, memoryviewer
- PIX Memory Viewer
ms.author: anhwang
ms.topic: article
edited: '09/26/2023'
ms.date: '09/26/2023'
permissioned-type: private
---

# Memory Viewer

This view is used to display the console's memory at a specified address and size, and a customizable formatter.

![Memory Viewer](pix_memory_viewer.png)

Formatting the memory contents is done through the Buffer Format panel. Various supported formats are available in the "Syntax Help" of the Buffer Format panel. If selecting a CBV from the pipeline view, the format will be auto populated from reflection data if available. Creation of new formats to be saved, exported, and imported is supported.

![Buffer Format Panel](pix_buffer_format_panel.png)

In a GPU capture, the selected Global ID is the event at which the memory will be queried from. There are several options available in the view to customize the memory contents, such as viewing the memory right before the selected Global ID, viewing integers with commas, and the main address and size fields. 

In the live view, the current console state will be queried.