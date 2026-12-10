---
author: stevenjpr
title: "Saving and Loading PIX Settings"
description: "Describes how to save and load PIX settings.  The ability to save and load settings enables the sharing of settings between different users in a studio."
kindex:
- PIX Settings
ms.author: stevenpr
ms.topic: article
edited: 05/12/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Saving and Loading PIX Settings

The **Settings** layout, accessible from the PIX Home tab, provides several controls for configuring various aspects of the PIX user interface and capturing experience.  These settings, along with [Timeline configurations](new-timing-captures.md#lane_config), [Metrics view configurations](pix-metrics-view.md#metrics_view_configs), and [Metrics View Consolidated Event Patterns](pix-metrics-view.md#consolidated_events) can be exported from PIX and saved to a file.  These files can then to imported into other instances of PIX.  The ability to export and import settings makes it easier for multiple users to collaborate in a studio.  For example, a studio may wish to create a custom Timing Capture configuration for use by all developers.  

Click the **Save Settings** button at the top to ensure the save settings panel appears. Then select the set of settings and configurations you wish to export, enter a filename, and click the **Save** button at the bottom of the panel.

![Saving Settings from an instance of PIX](pix-save-load-settings.png)

 Use the **Load Settings** button to import a settings file into an instance of PIX.  When importing a file, PIX checks to see if the groups of saved settings and configurations already exist in the target instance of PIX.  If an existing group of settings or configurations are found, PIX displays a warning indicating that the settings will be overwritten.
 
![PIX warns if a group of settings or configurations will be overwritten](pix-save-load-settings-overwrite-warning.png)


## See also

[Analyzing Title Performance](./analyzing-system-performance.md)  

[Timing Captures](./new-timing-captures.md)  

[Timing Capture Metrics View](./pix.md)  

[PIX](../tools\tools-console\pix\gpu/pix-gpu-resources.md)  


