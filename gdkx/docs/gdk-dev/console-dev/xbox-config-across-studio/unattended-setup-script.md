---
author: aablackm
title: "Configuring your Development Kit with an unattended setup script"
description: "Describes how to automatically configure a dev kit by using an unattended setup script."
ms.assetid: 11fc36ec-0a76-7392-9d0f-42eaf5da1985
kindex:
- Configuring your dev kit with an unattended setup script
- Unattended setup scripts for dev kits
- Setup scripts for dev kits
- Dev kit setup scripts
ms.topic: article
edited: '08/31/2020'
ms.date: '08/01/2022'
permissioned-type: private
---

# Configuring your Development Kit with an unattended setup script

This topic describes how to automatically configure a dev kit by using an unattended setup script.  
> [!NOTE]
> Your asset manager must complete the steps in the [Changing from Retail Mode to Developer Mode](../dev-kits/settings/change-dev-kit-mode.md) topic before you can enable Developer Mode and configure a dev kit with an unattended setup script.  
   
  
Follow these steps to use an unattended setup script.  
   
   *  [Prepare an unattended setup script](#ID4EGB)  
   *  [Export the script to a USB drive](#ID4EMD)  
   *  [Set up and turn on your new console](#ID4EFE)  

   
  
Configuration is automatic when you use an *unattended setup script*&mdash;no input is required unless it's required to set up a wireless network or an error occurs when trying to activate the dev kit. Input might be required to take a system update to the latest recovery version. After a few minutes, the dev kit restarts to Dev Home and finishes the configuration by using an unattended setup script.  
   
  
You have now configured your dev kit in Developer Mode.  
 
<a id="ID4EGB"></a>

   

## Prepare an unattended setup script  
   
  
To prepare an unattended setup script, use the *Xbox unattended setup tool*. This tool is integrated into Xbox Device Portal, which you can access from a web browser. Your dev kit must be running the March 2017 recovery or later and have Xbox Device Portal enabled.  

   1. From a web browser, connect to Xbox Device Portal over HTTPS. Enter the URL that's on the **Home** page in **Dev Home**.  
   1. On the menu at the left side of **Xbox Device Portal**, select **Automation**.  
      ![Screenshot of Xbox Device Portal, showing the Xbox automation pane](config_kit_setup_script_1.png)<br/>  
   1. Create a new script by adding actions. The actions that are available include the following:  
      * **Common**: For example, setting the sandbox ID, adding network credentials, updating the console recovery, and signing in a user  
      * **Application**: Registering an application and launching an application  
      * **Settings**: Nearly all configurable Xbox settings 
      * **Utilities**: For example, running other scripts, executables, showing Xbox notifications, and custom actions  
        ![Screenshot of Xbox Device Portal, showing the New action dialog box displayed from the Xbox automation pane](config_kit_setup_script_3.png)<br/>  
   1. Select the **Test** button. This validates the script by executing on the console that you're connected to. The output from the script appears in the log at the bottom of the workspace.  

   
> [!NOTE]
> An unattended setup script uses standard syntax for command scripts. We don't recommend editing the scripts by hand. Edited scripts might interfere with the ability to import the script and edit it in Xbox Device Portal.  
  
<a id="ID4EMD"></a>

   

## Export the script to a USB drive  
   
  
After you test your script, export it and then save it on an NTFS-formatted USB drive. The script can be used to apply these settings or take these actions during the initial (out-of-box) setup or factory reset setup of a dev kit. Save the script as follows.  
   
   *  **Oobe.cmd:** Use this file name if you want the console to use the script during the initial setup or after a factory reset.  
   *  **Boot.cmd:** Use this file name if you want to save the script to the console to be applied after every startup.  
   *  **.xboxunattend:** Use this file extension if you want the script to be applied after every startup *only* while the USB drive is plugged in and while this file is present. Note that only one script is run at startup.  

> [!NOTE]
> If you want to manually deploy a boot script without using a USB drive, you can copy the file to *xd:\boot\boot.cmd*. If you're using Server Message Block (SMB), copy the file to the \SystemScratch\boot directory. Xbox Manager also offers an **Apply Boot Script** option if you right-click a console or group of consoles.  

<a id="ID4EFE"></a>

   

## Set up and turn on your new console  
   
  
At a minimum, a console must have power and Ethernet to successfully use the script during setup. Plug in the USB drive from the previous steps. Your dev kit might be required to take a system update if the build that it's running has expired. After a few minutes, the dev kit restarts to Dev Home and finishes the configuration by using the script. When the script is complete, a message appears on the console.  
  
<a id="ID4EPE"></a>

   

 
<a id="ID4EZE"></a>

   

## See also  

[Script authoring tool](../../../tools/tools-console/wdp/script-authoring-tool.md)

