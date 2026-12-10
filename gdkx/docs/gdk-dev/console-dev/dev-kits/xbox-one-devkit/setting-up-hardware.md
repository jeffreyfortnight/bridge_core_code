---
author: M-Stahl
title: "Connecting Xbox One development kit hardware"
description: "Describes connecting your Xbox One development kit hardware."
kindex:
- Connecting the Xbox One hardware
- Connecting Xbox One development kit hardware
ms.author: bunmiogidan
ms.topic: article
edited: 03/17/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Connecting Development Kit hardware

This topic applies to only the Xbox One Development Kit. For information about setting up the Xbox Series X Dev Kit, see [Setting up your Xbox Development Kit](../setup/setting-up-your-devkit.md).

<a id="xboxone_hardware"></a>

## Connecting the Xbox One hardware
   
Connect peripheral devices to the Xbox One console by using the following steps.   
   
The following figure shows the rear panel of the Xbox One console.  

**Figure 1.   The Xbox One console rear panel**   
![Xbox One X console rear panel](backpanel_cw.png)   

#### To set up the Xbox One console  
   
   1. Connect a standard Ethernet network cable to the Ethernet port. Note that you must use the standard Ethernet port for activation. The DEBUG port isn't enabled to connect to Xbox services. Attempting to use this port for activation causes activation to fail.
   1. Connect a display device that's capable of 1080p or 4K resolution to the HDMI OUT port.   
   1. Attach a keyboard to one of the two standard USB ports on the back of the console.   
      > [!NOTE]
      > The Caps Lock and Num Lock (the numeric keypad) keys aren't currently supported for USB keyboards. Titles can use USB keyboards during development, such as for shortcuts to debug and for diagnostic functionality. However, the Caps Lock and Num Lock keys aren't supported for exclusive applications in current releases. With USB keyboards, Caps Lock and Num Lock can't be set physically or programmatically.   
   1. Attach the Xbox controller to the other USB port on the back panel or to one of the three USB ports on the front of the console as shown in the following figure. All the USB ports have the same USB 3.0 specification.  
      **Figure 2.  Front panel USB ports**  
   ![Front panel USB ports](frontpanel_usb_ports.png)  
   1. Attach the power cable. If your dev kit has already been [activated](../setup/activating-dev-kit.md), you can turn on your dev kit now.
   If your dev kit hasn't been activated, don't turn it on until the [activation process](../setup/activating-dev-kit.md) has been completed. If this process hasn't been completed, your dev kit won't be able to start in Developer Mode.
