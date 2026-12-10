---
author: aablackm
title: "Converting previous versions of Timing Captures"
description: "Describes the steps required to convert a Timing Capture taken with a previous version of PIX."
kindex: Convert Timing Capture
ms.author: stevenpr
ms.topic: article
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# Converting previous versions of Timing Captures

In some releases of PIX, the Timing Capture file format must be changed as new features are added.  If you attempt to open a capture that contains an older file format, a dialog will be displayed with the following text:

*Capture was created with the "version" of PIX.  Please use the Convert menu to migrate this capture file to the latest version*

![The capture migration dialog](pix_convert_capture_open_dialog.png)

Select **Navigate to Converter** to open the **Convert** page.  The **Source File** field will be populated with the name of the file being opened.  By default, captures are migrated "in place" as indicated by the **Migrate in place** checkbox. 

![Migrating a Timing Capture "in place"](pix_convert_capture_in_place.png)

To migrate to a new copy of the file, uncheck the **Migrate in place** checkbox.  Doing so will display a field in which to enter the **Target File** name.  Note that migrating to a new file involves a file copy, so the operation will likely take longer than migrating in place.

![Migrating a Timing Capture to a new file](pix_convert_capture_different_file.png)

After entering the migration data, choose **Convert** or **Convert and Open** to convert the file.

The **Convert** page can also be accessed directly from the **Home** tab.

Timing Captures taken with the June 2020 or newer versions of the Microsoft Game Development Kit (GDK) can be migrated.  Migrating captures taken will versions of PIX prior to June 2020 is not supported. An error message stating *Source file is too old to migrate* will be displayed.

## See also  

 [PIX](../tools\tools-console\pix\gpu/pix-gpu-resources.md)

 [Timing Captures](./new-timing-captures.md)


