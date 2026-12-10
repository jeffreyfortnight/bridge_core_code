---
author: M-Stahl
title: "Debugging and testing (contents)"
description: "Describes the debugging and testing facilities on Xbox One."
ms.assetid: 9282c7f1-fbc3-74b2-85a6-477633ceef0a
kindex: Debugging and testing
ms.topic: article
edited: 12/13/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# Debugging and testing

<a id="ID4EM"></a>

## In this section  
  
[Accessing debug memory](./accessing-debug-memory.md)  
Describes debug memory as extra memory that's made available to the exclusive partition for use during title development.  
  
[Accessing additional storage for development scenarios](../gdk-dev\console-dev\overviews\file-system/storage.md)  
An external USB drive can be used as an alternative place to store files that are required during development. By moving the storage of these files from the hard drive to a USB drive, the file IO performance of your title that's under development will more closely match the retail scenario.  
  
[Profiling Mode](./profiling-mode.md)  
Describes enabling, disabling, and the purpose of Profiling Mode.  
  
[Retrieving crash dumps](./retrieving-crash-dumps.md)  
We automatically collect a subset of crash information for titles from retail consoles and Development Kits, and transmit them in the background to the Xbox telemetry services. These crash dumps are available by request to help diagnose issues.  
  
[Xbox One title debugging checklist](./xbox-one-title-debugging-checklist.md)  
Discusses gathering information about unexpected behavior in titles.  
  
[Debugging your title without a network connection](./debugging-no-network.md)  
The ability to test and debug your title in an environment without a connection to the internet or to the Xbox network (also known as Xbox Live) is critical when ensuring that your title will function correctly when these network-down situations occur in the real world.  
  
[Simulating gamepad input](./xtf-gamepad-input-testing.md)  
Describes how to simulate gamepad input to an Xbox One development console for use in an automated test harness or standalone tool.  
  
[Testing with a trial license](./testing-trial-license.md)  
Describes how to test your game with a trial license.  
  
[Debugging with Overlay Folders](./debugging-with-overlay-folders.md)  
How to use Overlay Folders to locally debug and iterate on title changes without modifying files in the underlying on-disk folder structure.  
  
[Using the Xbox Development Kit second NIC](./devkit-second-nic.md)  
Describes how to enable the Xbox Development Kit Debug NIC, and then use it with tools.  
  



## Related topics

[Creating test discs](../features\common\packaging/creating-test-compilation-discs.md)  
Describes how to create test discs.



