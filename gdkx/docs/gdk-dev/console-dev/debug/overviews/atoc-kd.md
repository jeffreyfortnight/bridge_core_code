---
author: M-Stahl
title: "Kernel Debugger and WinDbg"
description: "Describes how to use the Kernel Debugger (KD) and WinDbg with exclusive apps."
ms.assetid: 0a095ee2-c582-ca31-b626-df6a0dafa8f9
kindex: Kernel Debugger and WinDbg
ms.topic: article
edited: 12/20/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# Kernel Debugger and WinDbg


This topic describes how to open the Kernel Debugger (KD) and WinDbg for use in debugging.  

> [!NOTE]
> WinDbg can only be used for kernel mode debugging on Xbox One.  

<a id="ID4ES"></a>



## Installing KD and WinDbg  


To install KD and WinDbg, see [Debugging Tools for Windows (WinDbg, KD, CDB, NTSD](https://docs.microsoft.com/windows/win32/api/) (if you don't already have them on your development PC).  

<a id="ID4EAB"></a>



## Targeting an exclusive app with KD and WinDbg  


Prevent app tear-down after a crash by using the [xbconfig](../tools\tools-console\commandlinetools/xbconfig.md) tool to set the **EnableKernelDebugging** key to true:   

```
xbconfig EnableKernelDebugging=true  
```


Start KD from the command line by using the following command (assuming the default installation path):  

```
C:\Program Files (x86)\Windows Kits\10\Debuggers\x64\kd -k net:port=50039,target=<your tools IP> -y  "C:\Program Files (x86)\Microsoft GDK\toolKit\symbols"  
```


Start WinDbg from the command line by using the same options as you did for KD (assuming the default installation path):  

```
C:\Program Files (x86)\Windows Kits\10\Debuggers\x64\windbg -k net:port=50039,target=<your tools IP> -y  "C:\Program Files (x86)\Microsoft GDK\toolKit\symbols"  
```


The **-k** option is used to tell the debugger how to connect to your console. Always specify port 50039. You'll also need the tools IP address of your console.  


The **-y** option points the debugger at the debug symbols for the Title OS. They are installed to "C:\Program Files (x86)\Microsoft GDK\toolKit\symbols" by the GDK setup. Be sure to include the quotes on the command line.  


If an exclusive app isn't yet running, KD and WinDbg will display **waiting to reconnect...** until an exclusive app is started.  

<a id="ID4EMC"></a>



## Getting more information  


For more information about using KD, see [Debugging Using KD and NTKD](https://docs.microsoft.com/windows/win32/api/).aspx).  


For more information about using Windbg, see [Debugging Using WinDbg](https://docs.microsoft.com/windows/win32/api/).  



