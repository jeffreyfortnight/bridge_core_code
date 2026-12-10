---
author: aablackm
title: "Troubleshooting common issues in the Microsoft Game Development Kit (GDK)"
description: "This topic lists common issues in the Microsoft Game Development Kit (GDK) and offers possible resolutions."
kindex:
- Troubleshooting common issues in the Microsoft Game Development Kit (GDK)
- Troubleshooting
- Support
- Forums
- debugging
- Windows 7
ms.author: aaronste
ms.topic: article
edited: 10/07/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# Troubleshooting common issues in the Microsoft Game Development Kit
  
<a id="ID4E2"></a>

 
## Troubleshooting assistance  

  
Read the following information for help with troubleshooting issues:  

  * Some troubleshooting information is available on the console itself. To start the help system, say "Xbox help" or click the **Start** button on the Xbox controller, then select **Help** from the menu. <br/>  
  * Other issues are discussed on the [Xbox developer forums](https://forums.xboxlive.com/spaces/22/index.html) where you can ask questions about and comment on Xbox One. <br/>After logging in to the forum, ensure that **Filter** is set to **Xbox One**. Post questions and comments about Xbox One *only* to this forum and not to other forums.  

<a id="ID4E4C"></a>

## Resolutions  
   
  
Use the following solutions to resolve your issues:  
  
<a id="ID4ESD"></a>

   

## Files written to game drive not immediately available  
   
  
When you write files to the game drive and then terminate the game, it can take several minutes for those files to be available through the \\myconsole\packagepath file share, where:  
   * myconsole is the hostname or IP address of your console  
   * packagepath is the packagefullname  

   
   
  
For example: \\10.123.123.123\crashapp1_1.0.0.0_x64__zjr0dfhgjwvde  
   
  
This is a known Windows client issue. The solution is to set **DirectoryCacheLifetime** to *zero* on your development computer, then restart your development computer. For details on how to set **DirectoryCacheLifetime**, see SMB2 Client Redirector Caches Explained.  
   
  
There is also a hotfix in Windows support for Windows 7 that addresses this issue at https://support.microsoft.com/kb/2769790. See "File that a user adds to a remote folder is not displayed in File Explorer on a computer that is running Windows 7 or Windows Server 2008 R2".  
   
  
As an alternative to setting **DirectoryCacheLifetime** to *zero*, you can instead write a temporary file to the file share and then delete the temporary file from the file share.  
   
  
For example:  
   
  
echo hi! > \\myconsole\packagepath\temp.txt del \\myconsole\packagepath\temp.txt where myconsole and packagepath are defined as above.  
  
<a id="ID4EZE"></a>

   

## Xbox One X dev kit cannot connect to a wired network  
   
  
If your Xbox One X dev kit cannot connect to the wired network and falls back to the wireless network, follow these steps:  
  
   1. Turn off the dev kit.  
   1. Make sure that the cable for your wired network is plugged into the non-debug Ethernet port.  
   1. Press and hold both the *disc eject button* and the *controller binding button* until the dev kit boots to the flash menu.  
   1. Select **Factory Reset**. The factory reset takes some time; when it finishes, you should be at the developer desktop.  