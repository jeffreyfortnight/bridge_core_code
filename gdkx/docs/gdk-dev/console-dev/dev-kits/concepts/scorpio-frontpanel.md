---
author: aablackm
title: "Using the front panel display"
description: "Explains how to use the front panel display on the Xbox One&nbsp;X dev kit."
kindex: Xbox One X, Using the front panel display
ms.author: blhaugli
ms.topic: article
edited: 01/09/2021
ms.date: '08/01/2022'
permissioned-type: private
---

# Xbox One&nbsp;X: Using the front panel display

The front panel of the Xbox One&nbsp;X Development Kit (shown in figure 1) has a 256 Ã— 64 pixel OLED display and a directional button for navigation between screens. The front panel also has five programmable buttons, each with an associated LED.  

**Figure 1.   The Xbox One&nbsp;X front panel display**  
![Photo of the front panel with callouts of the display, D-pad, buttons, and LEDs](front_panel_display_small.png)  

The front panel display is always in one of two modes. When your title is running, you can switch modes by long-pressing the directional button (pressing the button for one second).  

   * [System mode](#system_mode): Contains several built-in screens that provide quick access to important system information and settings. The front panel display defaults to System mode whenever a title isn't running.  
   * [Title mode](#title_mode): Allows your title to programmatically control the front panel display. It automatically enters Title mode when you launch your title.  

<a id="system_mode"></a>

## System mode  

System mode provides several built-in system screens. You can cycle through these screens by pressing up or down on the front panel's directional button. You can also customize the front panel by mapping custom scripts to the buttons.  

The following table describes the system screens that are available in System mode.  

<table> 
<tr> <th>

System screen</th> <th>

Description</th> </tr>

<tr> <td>System Identity </td> <td>Shows the IP address and host name of the dev kit. You can easily identify a specific dev kit in a lab setting. This is also an easy way to get the IP address that you need to connect your development PC to the dev kit. Additionally, if you change your console mode from the default to either "Scorpio Retail" or "Xbox One&nbsp;S", this screen displays the current mode as a reminder. </td> </tr>
 
<tr> <td>System Configuration </td> <td> Shows the current value of the following system settings:  <ul>
<li>Language</li>
<li>Locale</li>
<li>Dev kit type</li>
<li>Sandbox</li>
<li>Recovery version</li>
<li>Console ID</li>
</ul>
</td></tr>

<tr><td>System Display </td><td>Shows the current display resolution and refresh rate, the color depth and space, the high dynamic range (HDR) mode, and the HDCP status. </td></tr>

<tr><td>System Performance </td><td>Shows a use graph of the eight CPU cores, the frame rate of the currently running title (if any), and the read/write speed of the Retail hard drive. </td></tr>

<tr><td>System I/O </td><td>Shows the read and transmit/write speeds for the system NIC, wireless NIC, hard drive, and NVMe drives. </td></tr>

<tr><td>System Storage </td><td>Shows the capacity and free space of the Internal and Development hard drives. </td></tr>

<tr><td>System Actions </td><td>Shows the actions that are mapped to the front panel buttons in System mode. These are updated whenever you re-map these actions. </td></tr>
</table>

<a id="mapping_custom_scripts"></a>

### Mapping custom scripts to the buttons on the front panel  

You can create a script to perform a custom action and map it to one of the front panel buttons for use in System mode. A custom action can be as simple as changing a single setting. A custom action can be more complex, such as setting the display resolution to 4K, turning on HDR, and registering and launching a daily game build from a remote share, all with a single button press.  

You edit and test these scripts by using the same tools for creating unattended setup scripts. For detailed instructions on creating and editing scripts, see [Configuring your Development Kit with an unattended setup script](../../xbox-config-across-studio/unattended-setup-script.md).   

After you create your custom script, you can map it to a front panel button by using Developer Home (Dev Home), as shown in figure 2, or Xbox Device Portal.  

**Figure 2.  Setting custom actions in Dev Home.**  
![Screenshot of Dev Home that shows custom actions assigned to front panel buttons](front-panel-display-devhome-scripts.png)  

You can share scripts with other members of your team by using the import function. You can also copy the scripts to the *\\consoleipaddress\SystemScratch\quickactions* folder on your dev kit, which is the location of custom scripts you create on the dev kit.  

<a id="title_mode"></a>

## Title mode  

Title mode allows your title to programmatically control the front panel display.   

<a id="ID4E6F"></a>

### Programmatically controlling the front panel display  

You can use the [XFrontPanelDisplay](../reference\devkit\xfrontpaneldisplay/xfrontpaneldisplay_members.md) API to work with the front panel buttons, LEDs, and display from your title.

## Reference API documentation

- [Xfrontpaneldisplay (API contents)](../reference\devkit\xfrontpaneldisplay/xfrontpaneldisplay_members.md)

