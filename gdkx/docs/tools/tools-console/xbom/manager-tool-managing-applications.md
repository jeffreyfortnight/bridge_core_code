---
author: aablackm
title: "Managing applications and files"
description: "Installs and opens apps and browses the console file system."
ms.assetid: bb57dd85-4208-badf-ed99-565ffb0ec4ea
kindex:
- Managing applications and files
- "Xbox Manager, managing applications and files"
ms.topic: article
edited: 10/19/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Xbox Manager: managing apps and files

The Games & Apps tab of Xbox Manager shows the apps that are installed on a selected console. You can open, redeploy, or uninstall apps from this tab. When you open an app, you can specify open parameters by using the Parameters box as shown in the following screenshot. The app opens by using deep-linking when the **Launch as URI** check box is cleared. 

> [!NOTE]
> You can use the Tools SKU to upgrade the tools from the Microsoft Game Development Kit without upgrading other GDK components (for example, headers, libraries, and Game OS). However, the Overlay Folders feature depends on support from the Game OS, which is released as part of the GDK but not the Tools SKU.

![Screenshot of the Games & Apps management tab of Xbox Manager](xbom-home-overlay-folders.png)

> [!NOTE]
> If your app has an overlay folder that's configured, the app icon in the Games & Apps tab appears with the Overlay Folder indicator in its lower-right corner. The text "**Overlay Active**" appears below the app status. These cues are provided to help you remember that you've configured an overlay folder for your app. 

<a id="ID4EFB"></a>

 * [Deploying apps](#ID4ELB) 
 * [Opening apps](#ID4EWE) 
 * [Uninstalling all developer-installed apps](#ID4E2G) 
 * [Browsing console files](#ID4EJAAC) 

 
<a id="ID4ELB"></a>

 

## Deploying apps 
 
 * [Deploying an app by using the deploy or install app interface](#ID4ERB) 
 * [Initializing push-deployment of an app](#ID4EOE) 
 * [Differentiating deployment types](#ID4DDT) 

 
<a id="ID4ERB"></a>

 

### Deploying an app by using the deploy or install app interface 

Use the following steps to deploy or install an app to the console from Xbox Manager.
 
 1. Open **Xbox Manager** from the **Start** menu shortcut. 
 1. Select the console that you want to deploy your app to from the list on the left side. 
 1. Right-click the selected console, and then select the **Deploy or Install Application** button or select **Deploy or Install Application** in a console's context menu as shown in the following screenshot. <br/><br/>![Screenshot of the context menu with the Deploy or Install Application option in Xbox Manager](xbom_deploy_button_and_context.png) <br/> 
 1. Use the following options to select the deployment type that you want to use.<br/> 
      * **Copy files to the console** uses push-deployment and copies the unpackaged app files to the console from the development PC or a network location. When using this option, specify the location of the Loose directory that contains the app files as shown in the following screenshot. 
  > [!NOTE] 
  > The Loose directory is in your Visual Studio project directory. If your project is in *C:\Projects\Triangle2D*, deploy the *C:\Projects\Triangle2D\Triangle2D\Durango\Layout\Image\Loose* directory. 
<br/><br/>![Screenshot of the Deploy/Install Application window in Xbox Manager](xbom_deploy_or_install_application.png)<br/> 
      * **Streaming Install** installs a packaged app from the development PC, from a web server that's accessible to the console, or from an optical disc in the console. When using this option, you must specify the location of the app package. You have the option to specify the location of the mapping file as shown in the following screenshot. Be aware that the `/l` switch isn't supported on dev kits. <br/><br/>![Screenshot of the Streaming Install option in the Deploy/Install Application window of Xbox Manager](xbom_deploy_or_install_application_2.png)<br/><br/> Select **Advanced options** to set content types, device types, languages, and tags that support testing Intelligent Delivery scenarios. You can simulate an installation by using an optical disc and specify an Xbox Instant Play (XIP) streaming plan file by using the Advanced options.
     * **Run from this PC** registers a Loose package that runs from a network share or a folder on your development PC as shown in the following screenshot. This is the fastest deployment option. For more information, see [Deploying your title to your Xbox Development Kit](../../../gdk-dev/console-dev/dev-kits/concepts/deployment.md). <br/><br/>![Screenshot of the Run from this PC option in Xbox Manager](xbom_deploy_or_install_application_3.png)<br/><br/> 
 1. Select **Deploy: Run from PC** after you've chosen your file location. The status bar at the top of the screen displays the installation progress. <br/><br/> 
      > [!NOTE] 
      > If a console has multiple deployment drives, the Deploy/Install Application window has a drop-down list named **Deployment Drive** that you can select to deploy the app to a specific location. The default value is taken from the default storage device setting of the console.<br/><br/>For example, an Xbox One&nbsp;X Development Kit that has a development drive, a retail drive, and an external USB drive.<br/> 
 1. When deployment has been completed, select the Games & Apps tab to view the deployed app that's on the console. You can perform other actions with the app from this screen as shown in the following screenshot. <br/><br/>![Screenshot of an app deployed to a console in the Games & Apps tab in Xbox Manager](xbom_deployed_apps.png) 

 
<a id="ID4EOE"></a>

 

### Initializing push-deployment of an app 
 
 
To deploy an app, move the app's Loose folder to Xbox Manager to initiate push-deployment, or move the app's .xvc file to initiate streaming installation. 
 

<a id="ID4DDT"></a>


### Differentiating deployment types

After a title is deployed, the app list displays the build type for your title as part of the Type column as shown in the following screenshot. For more information about deployment types, see [Deploying your title to your Xbox Development Kit](../../../gdk-dev/console-dev/dev-kits/concepts/deployment.md).

<br/>![Screenshot of the Type column for app deployment in Xbox Manager](XBOM_DeploymentType.png)<br/>

<a id="ID4EWE"></a>



## Opening apps 
 
 
You can use Xbox Manager to remotely open apps that are on a console and set the current running state of those apps. 
 

### To open an app 

Use the following steps to open an app on the console through the Games & Apps tab of Xbox Manager.
 
 1. Open **Xbox Manager** from the **Start** menu shortcut. 
 1. Select the console that you want to open the app on. 
 1. Select the Games & Apps tab. 
 1. Select the app that you want to open. 
 1. Optional steps: specify any launch parameters in the **Parameters** box.
 1. Optional step: configure an overlay folder path by using the **Overlay Folder** box.
 1. Optional step: select the **Launch as URI** check box. 
 1. Select the **Actions** drop-down list, and then select **Launch**. 
 1. After the app starts, select the **Actions** drop-down list to change the app state by selecting **Constrain**, **Suspend**, **Terminate**, **Unconstrain**, or **Resume**. 
 
<br/>> [!NOTE] You can't suspend your title when Fast Iteration Mode is enabled. Turn off Fast Iteration Mode by using the [Enable fast game launch setting](./manager-tool-console-settings.md) before suspending the title.

 
<a id="ID4E2G"></a>

 

## Uninstalling all developer-installed apps 
 
 
You can use Xbox Manager to uninstall all developer-installed apps from a console or console group by using the Uninstall All Applications command. 
 

### To uninstall all apps from a console or console group 

Use the following steps to uninstall an app from a console or console group by using Xbox Manager.
 
 1. Open **Xbox Manager** from the **Start** menu shortcut. 
 1. Select the console or console group that you want to remove an app from. 
 1. Right-click the selected console, and then select **Uninstall All Applications** from the context menu of a console as shown in the following screenshot. <br/><br/>![Screenshot of the console's context menu in Xbox Manager](xbom_console_right_click.png) <br/><br/>
 
> [!NOTE]
> This process is the equivalent of running [xbcleanup.exe /U](../commandlinetools/xbcleanup.md).<br/> 

 
<a id="ID4EJAAC"></a>

 

## Browsing console files 
 
 
You can view file shares for the console that's selected by using Xbox Manager. 
 

### To browse console files 

Use the following steps to view and browse a selected console's files.
 
 1. Open **Xbox Manager** from the **Start** menu shortcut. 
 1. Select the console that has the files that you want to browse. 
 1. Right-click the selected console, and then select **Browse Console Files** or select **Browse Console Files** in the context menu for the selected console as shown in the following screenshot. <br/><br/>![Screenshot of the selected console's context menu with the Browse Console Files button in Xbox Manager](xbom_browse_button_and_context.png)<br/><br/>
> [!NOTE]
> When you select **Browse Console Files**, Xbox Manager opens File Explorer. The console's file system is displayed in the new window. <br/> 

### Troubleshooting

If the Browse Console Files button isn't available, the development PC can't access file shares for the selected console. 
<a id="ID4EUBAC"></a>

 

## See also 

[Xbox Manager](./xbom.md)  <br/>
[Deploying your title to your Xbox Development Kit](../../../gdk-dev/console-dev/dev-kits/concepts/deployment.md)  


