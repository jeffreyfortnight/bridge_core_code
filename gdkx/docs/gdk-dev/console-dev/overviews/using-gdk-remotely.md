---
author: aablackm
title: "Using the GDK Remotely"
description: "Describes tips and best practices for using the GDK while working remotely."
kindex:
- Using the GDK remotely
- Best practices, Using the GDK remotely
ms.author: bunmiogidan
ms.topic: article
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# Using the GDK remotely


With today's work environments requiring us to work from home or remotely more often, we want to ensure that everyone has the tools they need to be efficient in all working environments. This article describes tips and best practices for configuring your development environment for working remotely.


## Xbox Manager on Local Machine, Development Kit Accessible via VPN
   
  
In this scenario you have the Xbox Manager application installed on a PC directly with you physically, and the Xbox is somewhere else on the VPN.

Remote View, on Xbox One/Xbox One X kits works well in this mode (subject to VPN performance), as the H.264 video stream from the console will decoded directly into the Xbox Manager on your local machine.

To use a controller with this scenario, plug it in and check Control Panel\Hardware and Sound\Devices and Printers to verify your controller is connected and working.

Note: that you can use an Xbox 360 Controller with Xbox Manager, though it must either be a wired controller, or a wireless one with the adapter. The Play&amp;Charge cable does not work. If you want to use the Nexus button you will have to use the Game Bar settings (under shortcuts) to stop it from getting to it first.

 
<a id="ID4ERC"></a>

## Xbox Manager and Development Kits Both Accessible via VPN

In this scenario you have the Xbox Manager application installed on a remote development PC in your office, with the Xbox development kit located remotely as well. You are using a local PC to Remote Desktop (RDP) into your development PC.

Remote View is sometimes not quite as smooth in this mode, as RDP needs to "catch" the video output and transport it over the RDP network to the client app, then decode it there. If you have a controller plugged into your local PC, as described above, it will be "invisible" to the remote Xbox Manager as RDP does not support controllers directly at this time.

Once you connect remotely you can use Control Panel\Hardware and Sound\Devices and Printers to verify that the controller is available, then start Xbox Manager on the remote machine.


<a id="ID4E1D"></a>

## Additional tips for working with a remote Development Kit  


### Console Settings

While using Xbox Manager to interact with your kit remotely, we recommend that you check to ensure that "Automatically boot console when connected to power" is checked. This setting can be found in Xbox Manager under, Settings->Power -> "Automatically boot console when connected to power", or use the command <b>xbconfig autoreboot=yes</b>.

Note: that older consoles may not have the option to automatically boot when the console is connected to power. In this case, someone will physically need to turn the kit back on.

You can use the above option in combination with a Network Power Switch to forcibly remove and restore power to a Development kit and boot it back up.


### Wake-On-Lan

When a console is set to 'Instant On' mode, turning it off will put the console into Connected Standby instead of a full power off state. That means Wake-On-Lan functionality is available to turn it back on remotely. Wake-On-Lan functionality is only available on kits where 'Instant On' is set and the kit is currently in its Connected Standby state.

Wake-On-Lan is available from both Xbox Manager when attempting to connect to a devkit in Connected Standby as well as from the command line with <b>XbReboot /W</b>.

Note: that Wake-On-Lan is most reliable, and only works across subnets, when the MAC address wake method is used. This method will be used by default for Xbox Manager and the command line when the MAC address is available (i.e. the console has previously been added to Xbox Manager). Otherwise Xbox Manager attempts a fall back to using SmartGlass broadcast which is less reliable.

Because Wake-On-Lan is inherently best effort (broadcasting packets across the network to get the console NIC to come out of a low power state long enough for a reboot command to be issued), it may take several attempts to wake a sleeping console in some cases.


### Timed Power On

To save power when working remotely, the `/T:<number of hours>` flag can be used in combination with 'Xbreboot /S', which allows developers to power off their console for a specified number of hours before automatically powering the console back on. This can be called manually, by doing something like 'XbReboot /S /T:14' before stopping work for the day, but we recommend using the Task Scheduler built into Windows (or another scheduled task system) to setup working hours where the devkit will be powered on, and allowing it to remain powered off the rest of the time.

We are providing some sample command line calls to schtasks.exe which create tasks in Windows Task Scheduler (these can be further modified via the Task Scheduler UI after creation). These command lines must be modified to include the IP Address or hostname of the desired console as well as changing the start time and number of hours to reflect an individual's work schedule.

Sample command line for Monday through Thursday task:

``` schtasks /create /tn "Weekday Console Shutdown of console <IP Address or hostname> from 6pm - 8am" /tr "\"C:\Program Files (x86)\Microsoft GDK\bin\XbReboot.exe\" /x:<IP Address or hostname> /S /T:14" /sc weekly /d MON,TUE,WED,THU /st 18:00 ```

Friday night task to power off through the weekend:

``` schtasks /create /tn "Weekend Console Shutdown of console <IP Address or hostname> 6pm Friday - 8am Monday" /tr "\"C:\Program Files (x86)\Microsoft GDK\bin\XbReboot.exe\" /x:<IP Address or hostname> /S /T:62" /sc weekly /d FRI /st 18:00 ```


## See also  

 [Xbox Manager](../../../tools/tools-console/xbom/xbom.md)  
