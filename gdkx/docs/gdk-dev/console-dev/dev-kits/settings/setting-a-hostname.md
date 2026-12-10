---
author: M-Stahl
title: "Setting a host name for the console IP address"
description: "Describes setting a host name for the console IP address."
ms.assetid: 4a78e3a7-d72f-d7be-1f49-62beb6c4def7
kindex:
- Setting a host name for the console IP address
- xbconfig, setting a host name
ms.author: bunmiogidan
ms.topic: article
edited: 07/24/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Setting a host name for the console IP address


You can set a friendly name (called a *host name*) for a Development Kit to use as an alternative to the console IP address when communicating with the console from the development PC. Typically, your development PC and the console must be on the same subnet for host name connectivity to work. For more information, see [Network considerations](#ID4EIH) later in this topic.   

> [!NOTE]
> Tools and the console IP address are largely interchangeable. However, a host name is still preferred if IPs for your dev kit console are refreshed.   

   *  [Specify a host name](#ID4E2)  
   *  [Connect to the dev kit by using the host name](#ID4EZD)  
   *  [Network considerations](#ID4EIH)  


<a id="ID4E2"></a>



## Specify a host name  


You can define a host name for a dev kit by using any of the following approaches.  

   *  In [Xbox Manager](../tools\tools-console\xbom/xbom.md):   
      1. Add a console by using the **Add Console** button.  
      1. Select the console.  
      1. Select the **Settings** tab as shown in the following screenshot.  
      1. Change the value for the host name.  
      1. Select **Save Settings**.  
      1. Select **Yes** to restart the console.  
         ![Screenshot of the Settings tab for Xbox Manager, showing the device name and other information for the selected dev kit](setting_hostname_xbom.png)  
   *  On the dev kit, go to **Settings / System**, and then specify a **Name** as shown in the following screenshot.   
      ![Screenshot of the Settings page for the dev kit, showing the host name and other console information](setting_hostname_app.png)  
   *  In [Xbox Device Portal (Windows Device Portal on Xbox)](../tools\tools-console\wdp/wdp.md), go to the **Settings** page, and then enter the host name in the **Device name** field as shown in the following screenshot.  ![Screenshot of the Settings page for Xbox Device Portal, showing the device name and other settings for the selected dev kit](xdp_settings.png)  
   *  Use the [Configuration (xbconfig.exe)](../tools\tools-console\commandlinetools/xbconfig.md) tool from an Xbox Gaming command prompt with the following syntax.   
      ```
      xbconfig HostName=name  
      ```



> [!NOTE]
> There's no enforcement of name uniqueness, so take care to avoid name duplication. Consider deriving the name from the development PC's name, which is typically unique within an organization.  

<a id="ID4EZD"></a>



## Connect to the dev kit by using the host name   


If you're using Windows 7, you must configure your development PC to work correctly with host name support. Run the following from an Administrator command prompt.  

```
reg add HKEY_LOCAL_MACHINE\SYSTEM\CurrentControlSet\Services\DNSCache\Parameters /v MaxNegativeCacheTTL /d 0 /t REG_DWORD  
```


This step isn't necessary if you're running Windows 8 or later. For more information, see [Disable DNS client-side caching on DNS clients](https://support.microsoft.com/kb/318803).   


The host name can be used with the remote tools in the same way as the console IP address. For example, both of the following can connect to the dev kit by using the host name.   

   *    
      ```
      xbconnect name  
      ```

   *    
      ```
      xbtool /x:name  
      ```
       Where `xbtool` is any of the [remote tools](../tools\tools-console\commandlinetools/commandlinetools.md) that take the `/x` switch.   



If the factory reset option is used in the recovery process, the host name is reset. This causes the later stages of recovery to fail. To avoid this, consider doing one of the following:  

   *  Don't use the factory reset option as part of the recovery process.  
   *  If a factory reset is required, use the `/factoryreset:savesettings` option, which preserves settings like Hostname and Sandbox ID. Note that setting `savesettings` is the default behavior for recovering. If you're using your own custom recovery script, the setting should be explicitly added. 

      If you need to factory reset as part of recovery, you can do it manually by using the Settings UI. Alternatively, you can run `xbcleanup /F`. If you recover your console to a build older than the one installed on the console, the recovery process forces a reset (perhaps after experimenting with a preview recovery before returning to a production recovery).

      In any of these cases, pass the console IP address by using the `/x:` switch.

   *  Consider the following process.

      To retrieve the IP address and reset the host name  
      1. Before running recovery for an older build or before running a factory reset, retrieve the IP address by running the following:   
         ```
         xbconnect.exe /q /b /t <hostname>  
         ```

      1. Connect to the console by using this IP address to run recovery or a factory reset.   
      1. Reset the host name by running the following:   
         ```
         xbconfig HostName= <HostName>
         xbreboot  
         ```

      1. It's now possible to reconnect to the console by the host name instead of by an IP address.  

      Also, consider the following command script to load a console (host name "Xb1") Tools IP address into an environment variable (for later use by any of your build scripts). Note that this script does require that the host name can be reached during the `xbconnect` call. Otherwise, `CONSOLE_Xb1_LAST_TOOLS_ADDRESS` is set to blank and recovery doesn't work as expected.

      ```cmd
      xbconnect /Q /B /T Xb1>%TEMP%\console_Xb1_last_tools_address.txt
      set CONSOLE_Xb1_LAST_TOOLS_ADDRESS=
      FOR /F %%i IN (%TEMP%\console_Xb1_last_tools_address.txt) DO SET CONSOLE_Xb1_LAST_TOOLS_ADDRESS=%%i
      del %TEMP%\console_Xb1_last_tools_address.txt
      REM Recover 'Xb1' by using its last known raw tools address.
      XboxOneUpdate.bat /x:%CONSOLE_Xb1_LAST_TOOLS_ADDRESS%

      REM Restore the hostname for 'Xb1', and restart for it to take effect.
      xbconfig /x:%CONSOLE_Xb1_LAST_TOOLS_ADDRESS% HostName=Xb1
      xbreboot /x:%CONSOLE_Xb1_LAST_TOOLS_ADDRESS%  
      ```



<a id="ID4EIH"></a>



## Network considerations  


Typically, your development PC and the console must be on the same subnet for host name connectivity to work. If your DNS servers don't allow updates from unauthenticated devices, such as non-domain&ndash;joined computers or Xbox One consoles, host name resolution will fall back to using Link Local Multicast Name Resolution (LLMNR). In this case, if your development PC and console are on the same IP subnet, host name resolution works. However, if your development PC and console are on different subnets, your development PC can't resolve the console's host name.   


For your organization, this requirement might mean that host name resolution works well for individual developers, artists, and producers who are working with an Xbox One console. However, host name resolution might not work for your lab scenarios.   

<a id="ID4ETH"></a>


