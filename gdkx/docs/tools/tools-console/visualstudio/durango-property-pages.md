---
author: aablackm
title: "Visual Studio properties for Xbox development"
description: "The Microsoft Game Development Kit projects have custom Visual Studio property pages that are used to configure Xbox projects."
kindex:
- Visual Studio Properties for Xbox Development
- property pages, Xbox
- command-line arguments, passing to an application through Visual Studio
- Gaming Edition Target
- Gaming Extension Libraries
- Alternate Binary Subdirectory
- Remote IP Address
- Package Localization Dir
- Deployment folder path override
- Remove extra files from target device
- Title launch string
- Target devkit titles
- Network share path override
- Network share username
- Network share password
- Layout Directory
- Exclusion Filter
- Isolate Configurations
- Game OS
- Deploy from Outdir
- Debugger to launch
- Debugger Type
- Command Arguments
- Log Module Loading
ms.topic: article
edited: 10/05/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# Visual Studio properties for Xbox development

The Microsoft Game Development Kit (GDK) has custom Visual Studio property pages that are used to configure Xbox projects.


#### To access the Xbox property pages

   1. In **Solution Explorer**, right-click the project name, and then select **Properties**.
   1. Expand **Configuration Properties**.
   1. Observe the **Xbox General**, **Xbox Deploy**, **Xbox Layout** and **Debugging** property pages.


The following **Xbox** and related property pages are available.

   *  [Xbox General](#general)  
   *  [Xbox Deploy](#deploy)  
   *  [Xbox Layout](#layout)  
   *  [Debugging](#debugging)  
   *  [Related property pages](#related)  
   *  [Game Dependency Lookup](#gamedependency)  

<a id="general"></a>

## Xbox General  

The **Xbox General** property page contains the following properties.

* **Gaming Edition Target.** Specifies the GDK edition the project will be built with. Defaults to highest version of the GDK installed on your development PC.

* **Gaming Extension Libraries.** Specifies the set of Gaming Extension libraries to use (such as Xbox.Services.API.C).

* **Alternate Binary Subdirectory** This optional property is used to specify a subdirectory for binary and CRT dependencies under the game root. This is used to mirror the structure in the Layout folder and will be utilized by the Debugger to find the executable when debugging. When specifying a subdirectory, the MicrosoftGame.config should live in the root of the title still. Any changes to pathing in the MicrosoftGame.config for executable location should be updated as well.

* **Remote IP Address.** Specifies the remote console name or IP address. This is the console on which built projects are deployed, run, and debugged. If this property is left blank, or is set to blank, the default remote console specified by [Connect (xbconnect.exe)](../commandlinetools/xbconnect.md), [Xbox Manager](../xbom/xbom.md), or [Windows Device Portal](../wdp/wdp.md) is used.

* **Package Localization Dir.** Specifies an optional directory relative to the project directory for use when creating localized shell resources.  See [MicrosoftGame.config localization](../../../features/common/game-config/MicrosoftGameConfig-Localization.md) for additional information on adding localized resources to your project.

**Figure 1.   The Xbox General property page**   
![General property page](property_page_general.png)   

> [!NOTE]
> It's also possible to specify the remote IP within a *project*.vcxproj.user file, stored with *project*.vcxproj in the project's directory. That file should have the following format.

 ```
  <?xml version="1.0" encoding="utf-8"?>  
  <Project ToolsVersion="4.0" xmlns="https://schemas.microsoft.com/developer/msbuild/2003">  
    <PropertyGroup>  
      <RemoteAddress>10.10.10.10</RemoteAddress>  
    </PropertyGroup>  
  </Project>  
 ```

In the previous example, *10.10.10.10* is replaced by the address of your remote console.

<a id="deploy"></a>

## Xbox Deploy  

The **Xbox Deploy** property page allows for selection of each Deploy method. Based on the selection, the property page will include different options. For more information on deployment, see [Deploying your title to your Xbox dev kit](../../../gdk-dev/console-dev/dev-kits/concepts/deployment.md).

### Xbox Deploy Method: Push (Run from devkit)

This Deploy method deploys the title to a folder on the devkit (xD:\Titles by default). This Deploy method contains the following properties.

* **Deployment folder path override.** Optional property used to override the default deployment path on the devkit.

* **Remove extra files from target device.** Optional property that, when checked, removes files found on the console that are not part of the project build output (orphan files).

### Xbox Deploy Method: External (Visual Studio is not used for deployment)

This Deploy method defers deployment to an external, independent mechanism. This Deploy method contains the following properties.

* **Title launch string.** Launch string that is used to launch the title when debugging is started (F5).

* **Target devkit titles.** Select from a list of titles matching the current project on the target devkit to populate the title launch string.

### Xbox Deploy Method: Run from PC (Register network share)

This Deploy method runs the title from the development PC via a network share accessible to the devkit.

* **Network share path override.** Optional property used to override the default network share path for Run From PC deployment.

* **Network share username.** Optional property used to access network share location that require credentials (SMB network share).

* **Network share password.** Optional property used to access network share location that require credentials (SMB network share).

> ![caution](caution.gif)**CAUTION:** This username and password is passed as plain text and is stored locally in plain text. For added security, leave this field blank and manage your credentials as shown in [Xbox Device Portal (Windows Device Portal on Xbox)](../wdp/wdp.md) or [Developer Home on the Console (Dev Home)](../devhome/devhome.md).


**Figure 2.   The Xbox Deploy property pages based on Deploy method**  
![Deploy property page for Push](property_page_deploy.png)  
<br/>

![Deploy property page for External](property_page_deploy_external.png)  
<br/>

![Deploy property page for Run from PC](property_page_deploy_rfpc.png)  
<br/>

<a id="layout"></a>

## Xbox Layout  

The **Xbox Layout** property page contains the following properties.


* **Layout Directory.** Specifies the local directory where build results are laid out. It's from this directory that the application is deployed to the remote console.  

* **Exclusion Filter.** Specifies files and file types that won't be copied from the build output directory to the layout directory. Note that this property cannot be used to exclude files that reside outside of the build output directory.

* **Isolate Configurations.** When set to **Yes**, Visual Studio treats each build configuration as a separate output for determining the list of files copied to the layout directory. The default is **No**.  

* **Game OS.** Specifies the path to the Game OS to be provided with the loose file layout of a title.  

* **Deploy from Outdir.** When set to **Yes**, Visual Studio will deploy the contents of the build output directory rather than copying files to the layout directory before deployment.  The values of the **Layout Directory**, **Exclusion Filter**, and **Isolate Configurations** properties will be ignored.

**Figure 3.   The Xbox Layout property page**  
![Layout property page](property_page_layout.png)  

<a id="debugging"></a>

## Debugging  

The **Debugging** property page contains the following properties.

* **Debugger to launch:** For Xbox projects, select **Xbox Game Core Debugger**.

* **Debugger Type.** Specifies the debugger type to use. When set to Auto, the debugger type is selected based on contents of the .exe file.

* **Command Arguments.** The command-line arguments to pass to the application.

* **Log Module Loading.** Enable verbose debug output, which includes module loading information.  The **Log Module Loading** option is useful for debugging "dependent dll was not found" issues.

**Figure 4.   The Debugging property page**  
![Debugging property page](property_page_debug.png)  

<a id="related"></a>

## Related property pages  

There are additional properties that, while not unique to Xbox, have required or recommended settings for Xbox applications. These settings ensure proper and optimal functioning of Xbox applications and are as follows.

**RandomizedBaseAddress:** Must be set to **Yes**, which is the default for a GDK project. This setting is required for address space layout randomization (ASLR) to function. ASLR is required by Xbox applications. Don't set **RandomizedBaseAddress** to **No** or attempt to disable ASLR.

**RandomizedBaseAddress** is set on the **Linker**/**Advanced** property page.

<a id="gamedependency"></a>

## Game Dependency Lookup

When specifying a game dependency within your project, this will look at the local path in addition to the game root G:, and all subdirectories to find the dependent files.

<a id="ID4EIIAC"></a>

## See also
[Application Management (xbapp.exe)](../commandlinetools/xbapp.md)

[Connect (xbconnect.exe)](../commandlinetools/xbconnect.md)

[Deploying your title to your Xbox dev kit](../../../gdk-dev/console-dev/dev-kits/concepts/deployment.md)

[How to: deploying game resource files by using Visual Studio](./how-to-deploy-resources.md)



