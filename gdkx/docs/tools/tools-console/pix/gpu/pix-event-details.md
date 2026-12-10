---
author: aablackm
title: "PIX Event Details"
description: "The PIX GPU Event Details tab shows information about the Direct3D API call and the parameters passed to it."
kindex:
- PIX Event Details
- PIX, Event Details
- Event Details (PIX)
ms.topic: article
edited: 01/10/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# PIX Event Details  

The PIX Event Details tab can be used to look at the parameter values passed to an event in more detail. Looking at the following figure for the DrawInstanced call, you can see the name of the parameters and the values that were passed.  

![PIX GPU Event Details for DrawInstanced call](pix_gpu_event_details_drawinstanced.png)  

Any API objects (like pQueryHeap, pDestinationBuffer) will show up here as links to the [API Objects](../tools\tools-console\pix/pix.md) tab. An example can be seen for the event details of the ResourceBarrier call where the pResource has the value obj#1, which is an API object, as shown in the following figure.

![PIX GPU Event Details for ResourceBarrier call](pix_gpu_event_details_resourcebarrier.png)  

## What's next

Familiarize yourself with the [API Objects](../tools\tools-console\pix/pix.md) tab.

## See also  

 [PIX](./pix-gpu-resources.md)



