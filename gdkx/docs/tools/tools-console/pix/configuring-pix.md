---
author: aablackm
title: "Configuring the PIX UI"
description: "Describes how to configure the PIX UI."
kindex:
- ConfiguringPIX
- Configuring PIX
- PIX, Configuring PIX
ms.author: stevenpr
ms.topic: article
edited: '08/27/2019'
ms.date: '08/01/2022'
permissioned-type: private
---

# Configuring the PIX UI

The default window layout that PIX uses for the device connection tabs and for each capture type can be customized. Each layout consists of a set of views. For example, the default layout for a [New Timing capture](./new-timing-captures.md) includes a Timeline view, a Range Details view, and an Element Details view.

![Default layout in PIX for a New Timing capture](pix_configuring_default_layout.png)

The set of views present in a layout, along with their locations in the UI, can all be changed. Moving some views to a second monitor is a common reason for customizing the view layout. You must enter a view editing mode to change the set of views and their locations in a layout. To enter editing mode, select the Views icon in the upper-right corner of the layout.

When the Views icon is selected, a panel opens that displays the set of views that are available in this layout. The set of views is divided into two categories: the views that can be added to any layout, and the views that can only be added to the layout you're currently editing.

![PIX edit mode for views](pix_configuring_enter_edit_mode.png)

To add a view to the layout, select the view you want from the list and drag it to its new location in the UI. While dragging, a location control appears that provides choices for how the view should be pinned in the layout. To separate a view completely (for example, so you can drag it to another window), drop the view outside the location control.

When in Views editing mode, any existing view can be moved by selecting its header tab and dragging it. To delete an existing view, select the X in its header tab.

![Configuring a view in PIX](pix_configuring_drag_view.png)

To revert to the default layout in PIX, select the **Revert to Default** button on the view editing panel.

Following are some tips for configuring your views.

* To prevent docking/tabbing, select and hold the Ctrl key.
* To activate layout tables, hover over them.
* To dock, drag the view over docking targets.
* To cancel, select the Esc key.


## See also

[Microsoft Game Development Kit (GDK) game development: environment and tools](../_content/TOC.md)

