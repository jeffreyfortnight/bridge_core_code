---
author: aablackm
title: "Group remote control"
description: "Remotely views, controls, and sends input to a group of consoles."
ms.assetid: fcc12c51-1dcb-bb38-5ba1-032bc69dccc5
kindex:
- Group remote control
- "Xbox Manager, remote control"
- input, Xbox Manager
- macro, macros
ms.author: bunmiogidan
ms.topic: article
edited: 10/19/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Xbox Manager: group remote control  

Use this tool to view and edit gamepad input for a group of consoles from the Remote Control tab of Xbox Manager. The Remote Control tab displays real-time gamepad input for each console that's in the selected group. For more information, see [Thumbnail display of the console screens](#ID4E6) in this topic. 

Controller input and macros are applied to every console that's in the console group. For more information, see [Sending input to the consoles](#ID4EYB) in this topic.  
  
> [!NOTE]
> The console names, IP addresses, and images that are in the Remote Control tab are links. To go to the Remote Control tab, you can single-click the console name or IP address, or double-click the console image. From there, you can interact with the selected group of consoles as shown in the following screenshot.

![Screenshot of a group of consoles in the Remote Control tab of Xbox Manager](xbom_group_remote_2.png)
<br/>

In Group remote control, you can view thumbnails of each console, control the layout of the thumbnails, view real-time connection statuses, review console errors, and control how button presses are sent to the group. 

You can view a subset of consoles at the maximum frame rate from the High FPS console view. Input is sent via one of the following: 

* a physical Xbox 360 or Xbox One controller plugged into the development PC

* the virtual gamepad: To use this option, select **Controller + Keyboard** from the **Input** menu:
![Screenshot of the Controller + Keyboard option selected from the Input menu of Xbox Manager](xbom_input_controller+keyboard.png). When this option is selected, the Virtual Controller sends button presses to all consoles that are in the console group. 

> [!NOTE]
> Up to four controllers can be mapped to one or more consoles.

Controller input can be recorded as input macros for playback.

 * [Thumbnail display of the console screens](#ID4E6)  
 * [Streaming panel](#ID4E7)  
 * [Remote group view settings](#remote-group-view-settings)
 * [Sending input to the consoles](#ID4EYB) 
 * [Controller drivers](#ID4EIH)  

<a id="ID4E6"></a>

## Thumbnail display of the console screens 

Select a console group from the **CONSOLE SELECTOR** panel, and then use the **Remote Control** tab to show what's on each console's screen within that group. If the Console View switch is set to **On**, the console's screen is mirrored in Xbox Manager. Thumbnails for each console are displayed in a two-column configuration by default. Change the number of columns from the **Consoles per row** option by entering the number of columns or by using the plus and minus buttons. 

![Screenshot of the dial that sets the number of columns that show consoles](xbom_remote_control_number_of_columns.png)

A green border appears around a console's thumbnail when the console is selected. You can simultaneously apply certain actions to all the selected consoles. The number of consoles that are selected is shown at the top of the Console View window. Some of the consoles might appear below the frame and require scrolling to see the full list. Use **Select All** or **Clear selection** for bulk actions that are taken within the console group. 

![Screenshot of the borders around selected consoles and of the number of consoles selected](xbom_selected_consoles.png)

To conserve bandwidth, thumbnails are displayed at a frame rate of 0.5 to 1 FPS. If you want to see a subset of consoles at the maximum frame rate, and if you haven't already selected some consoles for High FPS, do the following:

1. In the **Console list** view, click the consoles you would like to view at the maximum FPS.
2. Click on the expand button in the top right hand corner to view selected console at high FPS.
   
   The selected console will be popped out into a separate window at full fidelity.

![Screenshot of the consoles selected for High FPS presentation](xbom_remote_control_highFPS.png)


> [!IMPORTANT]  
> If your development PC is running a Windows N edition, you must manually install the Media Feature Pack to enable Remote View.
>
> If the Media Feature Pack is not installed, Xbox Manager reports the following error in the Remote Control pane:
>
> `Could not find a required dll. The Media Feature Pack is required, see: https://support.microsoft.com/help/3145500"`

<a id="ID4E7"></a>


  
## Remote group view settings

The Remote group view settings panel on the right is used to sort, filter, and control audio for the console group. You can filter this setting by console connection statuses, console errors, and selection statuses. The audio settings simultaneously mute and unmute all consoles that are in the group.  

<a id="ID4EYB"></a>
  
## Sending input to the consoles  

Use the Remote Control tab to send controller input. However, raw keyboard input will not work in group remote view. 


### Gamepad input

Select **Controller + Keyboard**. You can then generate gamepad input with Xbox Manager by using one of the following three ways.  
  
* Connect a controller to the development PC, and then Xbox Manager can pass button presses from that controller to the console.
* Use the mouse to interact with the **Virtual Controller** image in the **Remote Control** tab.
* Use the keyboard that's plugged into your development PC to emulate gamepad button presses by using the following steps.  
  
   1. Select the remote console view (the image of the console), or the **Virtual Controller** image.
   1. Emulate gamepad input by pressing the appropriate key on your keyboard that coincides with the button press on the gamepad as shown in the following table.  
  
Use the following table to emulate gamepad button presses with your connected keyboard.  

Gamepad Key | Keyboard Key
--- | ---
A | **A** or **Enter**
B | **B** or **Backspace**
X | **X**
Y | **Y**
DPad Up/Down/Left/Right | **Up**/**Down**/**Left**/**Right** arrow keys
Xbox button | **Home**
Menu | **Ctrl+M**
Share | **Ctrl+S**
View | **Ctrl+V**
Left Trigger | **Ctrl+T**
Left Bumper | **Ctrl+G**
Right Trigger | **Ctrl+Y**
Right Bumper | **Ctrl+H**

> [!NOTE]
> If you have the **Open Game bar using Nexus on a controller** setting selected in the Game bar, the Xbox button press isn't sent to the console from the Remote Control tab. To enable Xbox button presses, select **Windows+G** to open the Game bar, select **Settings** (gear icon), and then clear the **Open Game bar using Nexus on a controller** option.

<a id="ID4EIH"></a>

## Controller drivers  
  
See [Connect an Xbox Wireless Controller to a Windows device](https://support.xbox.com/help/hardware-network/controller/connect-xbox-wireless-controller-to-pc) for information on connecting an Xbox Controller to the PC.  

The Xbox Controller drivers automatically download from Windows Update.

## See also  
  
[Remote control](./manager-tool-gamepad-input.md)

