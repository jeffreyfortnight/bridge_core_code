---
author: aablackm
title: "Recovering multiple Xbox One development consoles"
description: "Describes how to recover multiple development consoles simultaneously from a single PC. This is common if you manage test labs and other environments that have multiple consoles. You can recover them by using the same recovery and update tools that you use to recover a single Development Kit."
ms.assetid: 1c86a3a5-0a38-388c-a2b7-040cc73dc950
kindex:
- Recovering multiple Xbox One development consoles
- consoles, recovering multiple
ms.topic: article
edited: '08/26/2020'
ms.date: '08/01/2022'
permissioned-type: private
---

# Recovering multiple Xbox One development consoles

This topic describes how to recover multiple development consoles by using command-line tools. Recovering multiple consoles simultaneously from a single PC is common if you manage test labs and other environments that have multiple consoles. You can recover them by using the same recovery and update tools that you use to recover a single Development Kit.  
  
> [!NOTE]
> There are no caps or limits in the update tools or the underlying communications infrastructure that determine the maximum number of consoles that you can recover simultaneously from a particular PC. However, this is subject to limitations in typical PC performance factors (such as RAM and hard-drive performance) and the performance characteristics of your network infrastructure. The number of dev kits that you can update simultaneously depends primarily on these hardware factors. 

Xbox Manager can also be used to recover multiple consoles. For more information about using Xbox Manager, see [Updating a console](../../../tools/tools-console/xbom/manager-tool-updating-console.md).
 
<a id="ID4ECB"></a>


## Using the /X parameter  
  
The process for recovering multiple consoles uses the `/X` parameter to specify the address of the console to be updated. By using this parameter, you aren't limited to communicating with the single default console that you set with `xbConnect`. This parameter works across the command-line tools (for example, `xbdir`, `xbapp`, and `xbcp`). `/X` accepts an IP address or a host name as shown in the following examples. Using `/X` doesn't change the default console that you might have set with [Connect (xbconnect.exe)](../../../tools/tools-console/commandlinetools/xbconnect.md).  
  
To update three dev kits on the network from a single PC, you could use the following commands in an Xbox One command window, selecting **Enter** after each line.  
   
```
  start cmd /c xboxoneupdate.bat /X:192.168.45.3
  start cmd /c xboxoneupdate.bat /X:192.168.45.4
  start cmd /c xboxoneupdate.bat /X:192.168.45.5  
```
  
This causes all three console updates to run simultaneously from a single PC.  
  
This same approach could be extended by using a batch file and logging the output to a file. Create the batch file as shown in the following example.  
   
```
  echo start cmd /c %XBOX_UPDATE_PATH%\XboxOneUpdate.bat /X:%DEVKIT1_IP% >> %LOGFILE%
  start cmd /c %XBOX_UPDATE_PATH%\XboxOneUpdate.bat /X:%DEVKIT1_IP%
  echo start cmd /c %XBOX_UPDATE_PATH%\XboxOneUpdate.bat /X:%TESTKIT1_IP% >> %LOGFILE%
  start cmd /c %XBOX_UPDATE_PATH%\XboxOneUpdate.bat /X:%TESTKIT1_IP%  
```
  
Before executing the batch file, set the environment variables as described in the following table.   

| Environment variable| Description of value| 
| --- | --- | 
| XBOX_UPDATE_PATH| The path to the update that you want to install on the dev kits.|  
| DEVKIT1_IP| The IP address of the dev kit.|  
| TESTKIT1_IP| The IP address of the dev kit that you want to update.<br/> [!NOTE] Exclusive app test kits are no longer available for purchase. However, these test kits are still supported. <br/>| 
| LOGFILE| The path and file name of the log file that output will be written to.|  

  
<a id="ID4ENE"></a>

## Adapting /X and xboxoneupdate.bat to your development environment  
  
Every development environment is unique. By using the `/X` parameter as part of xboxoneupdate.bat, you can create a variety of scripted approaches to multiple-console recovery that work for your specific situation. Using this approach, you can do several recoveries simultaneously. This is limited only by your PC and network capabilities.  
  
<a id="ID4EXE"></a>

   

## See also  

[Remote recovery (xbremoterecovery.exe)](../../../tools/tools-console/commandlinetools/xbremoterecovery.md)  

