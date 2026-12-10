---
author: anhwang
title: "PIX State View"
description: "The State View shows information about the Direct3D state for each event with a Global ID, and also the hardware's state, including registers and CeRAM."
kindex:
- PIX State View
- PIX, State View
- GPU State (PIX)
- Direct3D State (PIX)
ms.topic: article
edited: 07/26/2022
ms.date: '08/01/2022'
permissioned-type: private
---

# State View
The State View shows information about the Direct3D state for each event with a Global ID, and also the hardware's state, including registers and CeRAM. In this view there is the option to flip between viewing the Direct3D state and the hardware GPU state, which can be flipped with the toggle button in the upper toolbar.

Both the Direct3D state and the hardware GPU state is categorized into parent categories, and the entries can be colored blue, red, or purple. These represent when state has been set, and whether or not it was set to the same value or to a new value - red represents the same value, a redundant set while blue represents a set that modified the value. Purple is used only for the parent elements in the table, where it has children that are modified or redundantly set.

Depending on if the mode is Direct3D or hardware GPU, the contents of the table differs. 

 * [View Controls](#IDSTATECONTROLS)
 * [View Panels](#IDVIEWPANELS)
 * [D3D State](#IDD3DSTATE)
 * [GPU State](#IDGPUVIEW)


<a id="IDSTATECONTROLS"></a>
## View Controls
There are several options available to modify the view contents and appearance. There are several controls that are only available in the GPU State mode.

| Control | Description |
| --- | --- |
| ![D3D/GPU toggle](pix_gpu_state_d3d_gpu.png) | Toggle between the D3D State and the GPU State modes. |
| ![Resize button](pix_state_view_resize_control.png) | Resize the table to its currently viewable content. |
| ![Copy to clipboard button](pix_state_view_copy_to_clipboard.png) | Copy the table contents to clipboard. Only available in GPU State mode. |

<a id="IDVIEWPANELS"></a>
## View Panels
There are several panels available in the State View, some of which that are only available in GPU State mode.

| Panel | Icon | Description | Image |
| --- | --- | --- |
| State Settings | ![State Settings Panel Icon](pix_state_view_state_settings_panel_icon.png) | Contains several options that alter the contents of the State View, a legend that describes the colors used in the view and their meanings, and other such options. One area of note is the "Shown State" options, which can be used to only display state of interest, such as showing only modified state and or redundantly written to state. Purple is used just for parents in the table, where there are children that are redundantly-written and others that are modified. | ![State Settings Panel](pix_state_view_state_settings_panel.png) |
| State History | ![State History Panel Icon](pix_state_view_state_history_panel_icon.png) | Contains entries for each Global ID for which the selected register was set. By clicking the different Global ID entries, the selected Global ID will be selected in the Event List. Only available in the GPU State mode. | ![State History Panel](pix_state_view_state_history_panel.png) |
| Description | ![Description Panel Icon](pix_state_view_description_panel_icon.png) | Contains descriptions for the enums used in the registers, and descriptions for each register and its fields. When a register or its fields are selected in the table, the filter will be set to that register for your convenience. | ![Description Panel](pix_state_view_description_panel.png) |


<a id="IDD3DSTATE"></a>
## D3D State
The D3D State mode shows the Direct3D state at the selected Global ID. For example, you can see values for the viewport, rasterization, and depth stencil. If applicable, the value column will contain a hyperlink that links to the pipeline resource view or to the API Objects table.

The following are displayed:
* Viewports
* Scissor Rects
* Rasterizer State
* Blend State
* Depth-Stencil State
* Static Samplers
* DXR State Objects
* Compute Pipeline State
* Graphics Pipeline State
* Root Signatures
* DXR Root Signatures
* Descriptor Heaps


![PIX D3D State tab](pix_state_view_d3d_state.png)


<a id="IDGPUVIEW"></a>
## GPU State
The GPU State mode shows the hardware GPU state, in the form of registers and CeRAM. There are columns that include additional information about the register and its fields: the read-write status, the type of the register field (in the form of enum, or an intrinsic data type), the value before the current Global ID, and the current value. To look up what the enum means, refer to the Description Panel and search for the type in the search bar.

The following are displayed:
* Context Registers
* Shader (SH) Registers
* UConfig Registers
* CeRAM (in raw form and in specific allocations of note)


The State History and Description Panels are specifically for the GPU State mode.


![PIX GPU State tab](pix_state_view_gpu_state.png)  


## What's Next
To inspect which parameters are passed to the Direct3D API calls, the [PIX Event Details](../tools\tools-console\pix/pix.md) feature is extremely helpful. It can be used to look at the parameter values passed to an event in more detail.


## See Also
 [Analyzing GPU performance](../features\graphics\overviews\presentations\xdd2024/gpu-performance-tips-and-tricks.md)
 [PIX](./pix-gpu-resources.md)



