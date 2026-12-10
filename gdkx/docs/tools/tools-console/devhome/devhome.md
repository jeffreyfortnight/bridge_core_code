---
author: aablackm
title: "Dev Home overview"
description: "Provides information about Developer Home on the console (Dev Home), which is the default experience for development consoles."
kindex:
- DeveloperHome
- Developer Home on the console (Dev Home)
- Dev Home
- Xbox services, Developer Home on the console (Dev Home)
- Xbox services, Dev Home overview
- Xbox services, Dev Home
- Xbox services, MicrosoftGame.config
- Xbox services, network credentials
ms.author: bunmiogidan
ms.topic: article
edited: 10/08/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# Developer Home on the console (Dev Home)  

  
Dev Home is a tools experience on the Xbox One development kit designed to help your productivity. Dev Home offers functionality to help you to manage and configure your development kit, manage users, launch installed titles, and perform captures and traces. In future releases, we will continue to expand the functionality to enable additional features based on your feedback, and also to enable extensibility and the addition of your own tools.  
  
We are very interested in your feedback on Dev Home and the scenarios you that you want it to support. Please provide your comments through the methods described under **Provide feedback** in the main menu of the app (press the **Menu** button on the controller) or through your developer account manager (DAM).  
  
You can launch Dev Home from the application list in the [Xbox Manager](../xbom/xbom.md).  

**Figure 1.  Xbox Manager Development Home**  
![Development Home](dev_home_1.png)  
<a id="ID4EIB"></a>


## User interface  

The header of the Dev Home user interface contains the following important *at a glance* information about the development console:  

   * **Console IP:** The current IP address of the console.  
   * **Console name:** The current hostname of the console. For more information about the hostname, see [Setting a hostname for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/config-dev-kit-settings.md).  
   * **Sandbox:** The name of the sandbox that the console is in. For more information about sandboxes, see [Setting up sandboxes for Xbox services development](../../../gdk-dev/console-dev/dev-kits/settings/config-dev-kit-settings.md).  
   * **OS version:** The current recovery version that is running on the console. For more information about Xbox One operating system versions, see [Flashing the OS recovery onto your dev kit](../../../gdk-dev/console-dev/dev-kits/settings/dev-kit-os.md).  
   * Current system time.  

  
The rest of the Dev Home UI is divided into the following pages. For more information about the tools on these pages, see their individual topics.  
   
   * [Home](./devhome.md)  
   * [Xbox services](./devhome.md)  
   * [Settings](./devhome-settings.md)
   * [Networking](./devhome.md)  
   * [Performance](./devhome.md)
   * [Streaming](./devhome.md)


<a id="ID4ERD"></a>


## Main menu  
  
Press the **Menu** button on your controller to access the Main menu that allows configuration of the app workspace, the ability to manage credentials for accessing network locations, and information on providing feedback on the app.  
  
<a id="ID4E4D"></a>


## Customize Dev Home  

  
Dev Home is designed to be customizable and personal. You can configure the app to suit your workflow, then save that as a workspace. This new workspace can then be exported and imported, allowing you to copy the layout to other consoles as needed. You can find these options in the Main menu under **Workspace**. The exported file is located on the system scratch drive (or **SystemScratch**) in the **Dev Home\Workspaces** directory. You can browse the console's files on your PC using the [Xbox Manager](../xbom/xbom.md).  
 
<a id="ID4ENE"></a>


### Resize and reorder tools  
  
To change the size or position of a panel, click the **View** button on your controller while the title has focus. From the Context menu, select **Move** or **Resize**, then customize the position and size of the panel.  

**Figure 2.  Resize and reorder tools.**  
 ![Developer Home](developer-home-1.png)  

<a id="ID4E5E"></a>


### Change theme color and background image  
  
From the Main menu, you can select **Workspace** and then **Change theme color**. Select a new color and select **Save** to update the theme color used for focus highlighting.  

**Figure 3.  Change theme color and background image.**  
![Developer Home](dev_home_7.png)  
<a id="ID4EPF"></a>


### Set the default application for a package  

If a package contains multiple applications, Dev Home lets you set the default application to be launched. Highlight the package in the **Games & apps** section, then press the **A** button to open the list of available applications. Highlight the app you want to set as the default, then press the **View** button and choose **Set as default** from the Context menu.   
![Dev Home set default](dev_home_setdefault.png)  
<a id="ID4EFG"></a>


### Use Dev Home to register and launch titles from a network share  
  
From the **Quick actions** section, you can select the option **Register a game from a shared network location** to remotely run a loose file version of a title.  

**Figure 4.  Use Dev Home to register and launch titles from a network share.**  
![Dev Home](developer-home-2.png)  
  
Next, you can enter the network path to the **MicrosoftGame.config** file for the title you want to register. Dev Home will attempt to register the title using any existing credentials for that share, and if needed, will prompt for new network credentials. If you need to access additional shares (for example, to access symbolically linked resources on a separate server), then you will need to add those using the following option.  
  
You can manage these stored credentials (and add additional credentials) on the console using the **Manage network credentials** option from the Main menu.  

**Figure 5.  Manage network credentials.**  
![Manage network credentials](dev_home_9.png)   
  
You can view the credentials currently on the console, edit credentials by selecting the path of the credential and pressing the **A** button, and remove a credential by selecting the remove link and pressing the **A** button.  
   
<a id="ID4EJH"></a>


## In this section  
  
[Home page](./devhome.md)  
Provides quick access to the tasks that are routinely performed on a development console.  
  
[Xbox Live page](./devhome.md)  
Captures multiplayer information and displays the current status of Xbox services.  
  
[Settings page](./devhome-settings.md)  
Provides access to various settings for the development console.  

[Networking page](./devhome.md)  
Simulates various networking conditions for troubleshooting purposes.  

[Performance page](./devhome.md)  
Simulates various disk activity and CPU usage conditions for troubleshooting purposes.

[Streaming page](./devhome.md)  
Provides access to various settings related to game streaming. 

[Report a problem](./devhome.md)  
Simulates various disk activity and CPU usage conditions for troubleshooting purposes.  

[Overlay folders](./devhome.md)
Provides an interface to configure an overlay folder for your game.  

## See also

[Tools](../_content/TOC.md)

