---
author: aablackm
title: "Updating a console"
description: "Updates the system software of a console."
ms.assetid: d2257133-4251-25da-1bed-8bac4346c9e3
kindex:
- Updating a console
- "Xbox Manager, updating a console"
- Manager tool, updating a console
ms.author: bunmiogidan
ms.topic: article
edited: 10/02/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Xbox Manager: updating a console
   
  
Use Xbox Manager to update the system software on a console and perform a factory reset on a console.  
   
> [!NOTE]
> If you opted into automatic console OS updates on your Development Kit by using Xbox Device Portal (XDP) or Developer Home (Dev Home), manually updating the console by using Xbox Manager or by running *XboxOneUpdate.bat* fails. If you want to manually update the console OS, go to the OS recovery update policy setting and select **I install OS recovery updates manually**. After you select the manual recovery option, run the manual OS update from Xbox Manager.  

For more information, see the following sections of this topic.

* [To update a console and perform a factory reset](#ID4E3)  
* [To perform a factory reset without updating the console](#ID4EMD)  

 
<a id="ID4E3"></a>

   

## To update a console and perform a factory reset  
   
1. Download the compressed OS program file available from the XDP. The OS update program files are formatted as *XboxOneUpdate_[version].zip*. 
1. Extract the compressed program files' contents. 
1. Select **Xbox Manager GDK** from the **Start** menu shortcut. 
1. Select the console that you want to update.
   > [!NOTE] 
   > You can update multiple consoles at the same time by selecting a console group instead of a single console. 
1. Select **Update** or select **Update Console OS** in the context menu for a console or console group as shown in the following screenshot. <br/><br/>![Screenshot of the update options in Xbox Manager](xbom_update_button_and_context.png)<br/> 
1. After you're prompted, browse File Explorer for the saved, extracted program files. 
1. Select the update option you want, either by selecting **Update** or by selecting **Update and Factory Reset**. Then select **Update** as shown in the following screenshot. <br/><br/>![Screenshot of prompt to choose the location of the console update program files](xbom_update_chooser.png)<br/>
   > [!NOTE] 
   > If you select **Update** instead of **Update and Factory Reset**, the **Update** option factory resets if the build that you're installing is *older* than the one that's currently on your console.   
1. When you update the console by using Xbox Manager, the update package then updates the console by using the following update process. 
   1. Xbox Manager downloads the update package to the console. 
   1. The console restarts before starting the update. 
   1. After the update starts, a green bar is displayed on screen as the console updates to the OS as shown in the following screenshot.<br/><br/>![Screenshot of update in progress in Xbox Manager](xbom_update_progress.png)<br/>
   1. When the update has been completed, the console restarts to the Xbox shell. <br/>
      > [!NOTE] 
      > Consoles updated by using Xbox Manager create log files in %temp% on your development PC. There's one log per update, and the logs are formatted as <i>XboxOneUpdate_[console IP or hostname]_[datetime].txt</i>. 

  
<a id="ID4EMD"></a>

   

## To perform a factory reset without updating the console  
   
1. Select **Xbox Manager GDK** from the **Start** menu shortcut. 
1. Select the console that you want to factory reset from the list. 
   > [!NOTE] 
   > You can factory reset multiple consoles at the same time by selecting a console group instead of a single console.
1. Select **Factory Reset** in the context menu for a console or console group as shown in the following screenshot. <br/><br/>![Screenshot of the Factory Reset option in Xbox Manager](xbom_console_factory_reset.png)<br/><br/>

> [!NOTE]
> This process is the equivalent of running [xbcleanup.exe /F](../commandlinetools/xbcleanup.md).  
  
<a id="ID4EPE"></a>

   

## See also  
[Xbox Manager](./xbom.md)

