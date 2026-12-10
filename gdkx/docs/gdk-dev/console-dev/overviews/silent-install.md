---
author: aablackm
title: "Silent installation of the Microsoft Game Development Kit (GDK)"
description: "Describes the process to silently install and uninstall the Microsoft Game Development Kit (GDK)."
kindex:
- Silent installation of the Microsoft Game Development Kit (GDK)
- "Microsoft Game Development Kit (GDK), silent installation"
ms.author: aaronste
ms.topic: article
edited: '08/21/2020'
ms.date: '09/28/2026'
permissioned-type: private
---

# Silent installation of the Microsoft Game Development Kit
   
  
Advanced users can silently install and uninstall the Microsoft Game Development Kit (GDK). This topic describes these two options.  
   
   *  [Silently install the Microsoft Game Development Kit (GDK)](#ID4EDC)  
   *  [Silently uninstall the Microsoft Game Development Kit (GDK)](#ID4EYH)  

   
  
To see the full range of command-line options for GDK.exe, enter *GDK.exe /?* at the command line.  
   
> [!NOTE] 
> Microsoft Game Development Kit (GDK) Setup doesn't support installing to a non-default location. Don't use the `/installpath` command-line switch, which is listed in the Help output for `GDK.exe /?`. The `/installpath` switch doesn't work correctly.  
  
<a id="ID4EDC"></a>

   

## Silently install the Microsoft Game Development Kit (GDK)  
   
  
> [!IMPORTANT]
> Beginning with the October 2026 GDK, setup installs only the simplified layout by default. The legacy layout remains available as an optional, deprecated compatibility path for teams that need additional migration time.
>
> The legacy layout will no longer be supported and will be removed from the installer starting with the April 2027 GDK release.

To silently install the Microsoft Game Development Kit (GDK), run GDK.exe from a command prompt or script.  
   

#### To install the Microsoft Game Development Kit (GDK) from a command line  

   1. In an elevated command prompt window, navigate to the folder where you extracted the Microsoft Game Development Kit (GDK) package.  
   1. To silently install the Microsoft Game Development Kit (GDK), enter the following command: <br/>*GDK.exe /quiet /norestart*<br/>  
   1. To navigate to the directory where the log files are created, enter the following command: <br/>*cd %temp%\GDK*<br/>   
   1. Verify the *exit code* in the log file. Exit codes are described in the following table.<br/>  

    

| Exit code (hex)| Exit code (decimal)| Description| 
| --- | --- | --- | 
| 0x0| 0| Success with no restart required.| 
| 0xBC2| 3010| Success with a restart required.| 
| 0x3E8| 1000| Invalid command line parameter.| 
| 0x3E9| 1001| Invalid value provided to a command line parameter.| 
| 0x7D5| 2005| An instance of setup is already running.| 
| 0x7D7 or 0x7DA| 2007 or 2010| The PC has a pending restart that needs to be completed before setup can run.| 
| 0x7DC| 2012| Setup is not supported on the version of Windows on the PC.| 
| 0x7EB| 2027| An instance of Visual Studio requires a PC restart that needs to be completed before setup can run.| 
| 0x7EC| 2028| The Microsoft Game Development Kit (with Xbox extensions) cannot be installed because the same edition of the Microsoft Game Development Kit is already installed. You must uninstall the Microsoft Game Development Kit first.| 
| 0x7ED| 2029| The Microsoft Game Development Kit cannot be installed because the same edition of the Microsoft Game Development Kit (with Xbox extensions) is already installed. You must uninstall the Microsoft Game Development Kit (with Xbox extensions) first.| 
| 0x80070642| 1602| Setup was canceled during installation of one of the components.|
| 0x80070643| 1603| Setup failed during installation of one of the components.| 

  
<a id="ID4EYH"></a>

## Silently uninstall the Microsoft Game Development Kit (GDK)  

#### To silently uninstall the Microsoft Game Development Kit (GDK) from a command line   
   
   1. End any processes that might be using Microsoft Game Development Kit (GDK) files and cause `uninstall` to request a restart.   
      ```
      call taskkill /F /IM devenv.exe
      call taskkill /F /IM msbuild.exe
      call taskkill /F /IM xbtplinksvc.exe
      net stop msiserver  
      ```
        
 1. Enter the following command at the command line:<br/>*GDK.exe /quiet /norestart /uninstall*<br/> [!NOTE] Optionally, you can use a command like the following in a script to automatically find and uninstall the Setup program.<br/>  
      ```
      for /F "delims=" %%G in ('dir /b /s "%programdata%\package cache\*G*DK*.exe"') DO (
        call "%%G" /uninstall /norestart /q
      
        set _EXITCODE=!errorlevel!
      
        if not "!_EXITCODE!" == "0" (
          if not "!_EXITCODE!" == "3010" (
            echo Process returned exit code !_EXITCODE!. See logs in %temp%\GDK for more details.
            goto :END
        )
      )
      
      echo Uninstall completed successfully with exit code !_EXITCODE!
      )  
      ```
        
## See also

[Manual extraction of the Microsoft Game Development Kit setup payload](../usingwithoutinstall/extract-setup-payload.md)  

[Xbox console game development: environment and tools](../_content/TOC.md)

[Windows Installer error messages](/windows/win32/msi/error-codes)  

