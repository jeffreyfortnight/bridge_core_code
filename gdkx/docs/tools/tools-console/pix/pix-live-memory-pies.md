---
author: anhwang
title: "PIX Memory Pies"
description: "Displays top-level memory information about the paused title."
kindex:
- PIX, memorypies
- PIX Memory Pies
ms.author: anhwang
ms.topic: article
edited: '09/26/2023'
ms.date: '09/26/2023'
permissioned-type: private
---

# Memory Pies

When a title is paused, the Memory Pies view in PIX can be used. This view shows an overview of the state of memory usage via virtual memory allocations on the console in the form of pie charts.

A combo box is used to select the memory pie to display. There are two panels available, one as the legend for the displayed pies and the other as detailed information about the memory pies themselves.

Hovering over the pie will display the selected pie slice's data in the bottom toolbar of the Memory Pie view.

PIX currently cannot query physical page mapping, so if physical page aliasing is performed through XMem APIs or D3D Reserved Resources APIs, PIX will not be able to correctly represent it.

There are currently three available memory pies available.

## Working Set Statistics
This chart gives an overall view of totally committed memory in the "Games" and "Tools" partitions. CPU and GPU memory totals are reported together. The values are obtained from querying XMemGetWorkingSetStatistics.

![Working Set Statistics](pix_working_set_statistics_pie.png)

## Virtual Allocation Mappings
PIX walks the XMem virtual allocation mappings using XMemVirtualQuery. Memory allocated with XMEM_GRAPHICS is considered graphics memory (despite being accessible from the CPU). Furtther subdivision of memory is done via optimal versus standard memory.

![Virtual Allocation Mappings](pix_virtual_allocation_mappings_pie.png)

## D3D Resources Virtual Mappings
This chart represents all graphics memory divided into several buckets. Virtual memory aliasing is taken into account (physical page aliasing is not, as per the explanation given above). PIX reports the distribution of optimal versus standard memory. If a resource is reported as a render target it will not be counted twice as a texture. The following categories of objects are provided: Render Target, Depth Stencil, Texture, Buffer, UAV, Acceleration Structure, Tile Pool, and Other. "Other" is graphics memory that couldn't be attributed to any of the categories above (i.e. placed views). To get the most of this feature we recommend titles use D3DResources whenever possible. 

![D3D Resources Virtual Mappings](pix_d3d_resources_virtual_mappings_pie.png)