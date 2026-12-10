---
author: aablackm
title: "Xbox Manager overview"
description: "Manages the configuration and setup of Xbox development kits."
kindex:
- Manager tool
- XboxManager
- "Xbox Manager"
ms.author: bunmiogidan
ms.topic: article
edited: 10/14/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Xbox Manager

This section describes how to manage and configure consoles by using the GUI app Xbox Manager. You can also deploy and manage apps on consoles that are selected in Xbox Manager. 

> [!NOTE]
> Please provide your feedback for Xbox Manager, and the workflow scenarios that you want supported, by using the **Send Feedback** button to the left of the **Minimize** button. You can submit your feedback by sending an email to [xbomfeedback@microsoft.com](mailto:xbomfeedback@microsoft.com) or by contacting your Microsoft representative.  

 * [User interface](#ID4ECB)  
 * [Using Xbox Manager](#ID4E6AAC)  
 * [Reporting a problem](#ID4EHCAC)  


<a id="ID4ECB"></a>


## User interface  


The Xbox Manager user interface is divided into separate areas as shown in the following screenshot.

 * [Tools App Launcher](#ID4ENA)  
 * [App Title Bar](#ID4ENB)  
 * [Console Status Bar](#ID4ENC)  
 * [Console Selector Panel](#ID4END)  
 * [Console Quick Actions](#ID4ENE)  
 * [Console Feature Details](#ID4ENG)  

<br/>![Screenshot of the Xbox Manager user interface](xbom_ui.png)


<a id="ID4ENA"></a>


### Tools App Launcher  
The Tools App Launcher makes it easier to discover and launch other Xbox developer tools such as those in the following list.  
 * MicrosoftGame.config Editor  
 * PIX for Xbox  
 * Visual Studio 2019
 * Visual Studio 2019 Command Prompt    
 * Xbox Device Portal  
 * xbWatson  


<a id="ID4ENB"></a>


### App Title Bar  
You can use the App Title Bar to send feedback, minimize, restore, or close the window by using the provided buttons.

<a id="ID4ENC"></a>

### Console Status Bar
The Console Status Bar is located below the Tools App Launcher. It shows the console's IP Address, host name (if available), sandbox ID, console OS version, and connectivity status.

<a id="ID4END"></a>

### Console Selector Panel
The Console Selector Panel is on the left side of the window, and it displays consoles and console groups. For more information about console and console groups, see [Managing consoles and groups](./manager-tool-groups.md). 

#### Consoles section

When you select a console from the Console Selector Panel, the right side of Xbox Manager displays the following features that are relevant to the selected console. 
 * Home
 * Remote Control
 * Media Capture
 * Network Tools
 * Settings
 * Automation 
 
 
For more information about managing and configuring consoles and console groups, see [Console feature details](#ID4ENG) later in this topic.

#### Console groups section

When you select a console group from the Console Selector Panel, the right side of Xbox Manager shows a selection of features that are relevant to each group of consoles as shown in the following table.  


| Feature | Description |
| --- | --- |
| Group details | View the details of each console in a group and change which consoles are members of that group by using the <b>Group Details</b> feature. For more information about viewing and editing console group details, see [Managing consoles and groups](./manager-tool-groups.md). |
| Remote control | Send input to the console group and see what appears on each console in that group by using the <b>Remote control</b> feature. For more information about gamepad input configurations, see [Remote control](./manager-tool-gamepad-input.md). |


<a id="ID4ENE"></a>


### Console Quick Actions

The Console Quick Actions toolbar has buttons for common operations that are used when a console is selected in the Console Selector Panel. When a console group is selected, a smaller set of operations becomes available as shown in the following table.   


| Button | Operation | Description |
| --- | --- | --- |
| ![Screenshot of the Restart Console button in Xbox Manager](xbom_icon_reset.png) | Restart Console | Restarts the console. |  
| ![Screenshot of the Shut Down Console/Wake Up Console button in Xbox Manager ](xbom_icon_shutdown.png) | Shut Down Console/Wake Up Console | Performs  a power-aware shutdown if the console is awake. If the console's power policy is set to *Instant On*, this feature puts the console into the connected standby mode. If the power policy of the console is set to *Energy Saving*, this feature turns the console off. <br/><br/> [!NOTE] If Xbox Manager detects that a console is in the connected standby mode, the Shut Down Console/Wake Up Console button attempts to wake the console. Also, the context menu for the console shows a *Wake Up Console* command instead of a *Shut Down Console* command. <br/><br/>If a console group is selected, the Shut Down Console/Wake Up Console button and the context menu command affects all consoles that are found in the console group. |  
| ![Screenshot of the Update Console OS button in Xbox Manager](xbom_icon_update.png) | Update Console OS | Updates the software on the selected console. For more information about console updates, see [Updating a console](./manager-tool-updating-console.md).|
| ![Screenshot of the Deploy or Install Application button in Xbox Manager](xbom_icon_deploy.png) | Deploy or Install Application | Deploys or installs an app to the console.<br /><br/> [!NOTE] Xbox Manager also supports moving an app's Loose folder or moving an app's .xvc file. For more information about app management, see [Managing applications and files](./manager-tool-managing-applications.md). |
| ![Screenshot of the Browse Console Files button in Xbox Manager](xbom_icon_browse.png) | Browse Console Files | Opens a directory that displays the console file system. For more information about console file management, see [Managing applications and files](./manager-tool-managing-applications.md). |
| ![Screenshot of the Run Unattended Script button in Xbox Manager](xbom_icon_run_unattended_script.png) | Run Unattended Script | Opens an unattended script on the console. |
| ![Screenshot of the Apply Boot Script button in Xbox Manager](xbom_icon_apply_boot_script.png) | Apply Boot Script | Applies a boot script to the console. |
| ![Screenshot of the Record Video button in Xbox Manager](xbom_icon_recordvideo.png) | Record Video | Records a video of gameplay on the console. For more information about recording gameplay videos, see [Media capture](./manager-tool-media-capture.md).<br/><br/> [!NOTE] The Record Video feature in Xbox Manager is only supported for exclusive resource apps. Video recording doesn't work with shared resource apps. |
| ![Screenshot of the Capture Screenshot button in Xbox Manager](xbom_icon_capture.png) | Capture Screenshot| Captures a screenshot of gameplay on the console. For more information about capturing gameplay screenshots, see [Media capture](./manager-tool-media-capture.md).|
  
<br/>
> [!NOTE]
> Most operations in the Console Quick Actions toolbar are in the context menu for a console or console group. The context menu is accessible by right-clicking the Console Selector Panel.

<a id="ID4ENG"></a>


### Console Feature Details  


When a console is selected in the Console Selector Panel, the content window to the right shows a set of features that display information or perform actions on that console as shown in the following table. 


| Feature | Description |
| --- | --- |
| Home | Shows the apps that are installed on the selected console. From this window, you can launch, redeploy, or uninstall apps. For more information about managing apps on the console, see [Managing applications and files](./manager-tool-managing-applications.md). |
| Remote control | Send input to the console and view what appears on the console. For more information about gamepad input, see [Remote control](./manager-tool-gamepad-input.md). |
| Media capture | View captured screenshots and videos that are captured by using the **Capture Screenshot** and **Record Video** buttons. For more information about capturing gameplay, see [Media capture](./manager-tool-media-capture.md). |
| Settings | View and change the settings values that are on the selected console. For more information about settings, see [Managing console settings](./manager-tool-console-settings.md). <br/><br/> [!NOTE] If you've enabled [Xbox Device Portal (Windows Device Portal on Xbox)](../wdp/wdp.md) on your console, the 1706 Dev Preview 1 (or later) build of Xbox Manager recognizes Xbox Device Portal and replaces the Settings feature with a new version. Also, Xbox Manager adds an Automation feature that hosts the Xbox Device Portal UI for unattended scripts (and front panel scripts for Xbox One X and Xbox Series X development kits). <br /><br/>If you've set a username and password for Xbox Device Portal that's on your console, Xbox Manager prompts you for your credentials when you connect to the console. |
| Profiles | Manage the accounts that are on a console. For more information about profile management, see [Managing test accounts](./manager-tool-profiles.md). |
| Automation | Hosts the Xbox Device Portal UI for unattended scripts (and front panel scripts for Xbox One X and Xbox Series X development kits). <br /><br/> [!NOTE] The Automation feature is only available when Xbox Device Portal is enabled on your console. For more information about unattended scripts in Xbox Manager, see [Managing console automation](./manager-tool-automation.md). |


<a id="ID4E6AAC"></a>


## Using Xbox Manager  


Use the Xbox Manager section to understand how to manage and configure an Xbox development kit through the app that's installed on your development PC. To get started, select **Xbox Manager GDK** from the **Start** menu shortcut to open Xbox Manager.

<a id="ID4EKBAC"></a>


[Managing consoles and groups](./manager-tool-groups.md)  
Manage consoles and console groups by using the Console Selector Panel.  

[Updating a console](./manager-tool-updating-console.md)  
Update the system software on a console by using Xbox Manager.  

[Managing console settings](./manager-tool-console-settings.md)  
View and change the settings values for a selected console by using the Settings feature.  

[Managing applications and files](./manager-tool-managing-applications.md)  
Install and launch apps to the selected console, and browse the console file system. 

[Remote control](./manager-tool-gamepad-input.md)  
Send gamepad input to a connected console, record game macros, and view what currently appears on the console. 

[Media capture](./manager-tool-media-capture.md)  
View screenshots and videos that were previously captured by using the **Capture Screenshot** and **Record Video** buttons.  
 
[Managing test accounts](./manager-tool-profiles.md)   
Add profiles and add guests to individual consoles.  

[Managing console automation](./manager-tool-automation.md)  
Hosts the Xbox Device Portal UI that's used for unattended scripts (and front panel scripts for Xbox One X and Xbox Series X development kits). The Automation feature is only available when Xbox Device Portal is enabled on your console.  

<a id="ID4EHCAC"></a>


## Reporting a problem  


Xbox developers can report problems with developer tools, or with their consoles, by using Report a Problem in Xbox Manager. The information provided is only accessible to the Microsoft ATG team, approved Xbox platform developers, and your Microsoft representative.   

### Report a Problem  


From the Xbox Manager App Title Bar, select the **Send Feedback** button (to the left of the **Minimize** button), and then select **Report a Problem** as shown in the following screenshot.  

![Screenshot of the Send Feedback drop-down menu in Xbox Manager](xbom_report_problem_1.png) 

Use the following steps to provide feedback on Xbox Manager and the workflow scenarios that you want supported.

 1. Select a console, a console group, or a development PC that's experiencing the problem, and then select **Next** as shown in the following screenshot.<br/><br/>![Screenshot of the Report a Problem dialog box in Xbox Manager](xbom_report_problem_2.png) <br/><br/>
 1. Select the report type, and then select **Next**. The Xbox console has a small buffer of auto-loggers that are always running. If the problem occurred recently, there might be details still in the logging memory. If you have a specific problem that you want to capture, you can perform a trace by selecting **No, capture a trace of the problem.** <br/><br/>
    > [!NOTE] 
    > The Capture Trace dialog box only appears if you select **No, capture a trace of the problem.** Close the dialog box to perform the repro. After you've completed the repro, selecting **Report a Problem** returns you to this step to complete the trace as shown in the following screenshot.<br/><br/>![Screenshot of a trace from the Collect tab of Report a Problem in Xbox Manager](xbom_report_problem_3.png) <br/><br/>
 1. Select **Next**, and then enter your summary, your email address, and your description of the problem as shown in the following screenshot. <br/><br/>![Screenshot of the Summarize tab of Report a Problem in Xbox Manager](xbom_report_problem_4.png)<br/><br />
    > [!NOTE]
    > Be as specific as possible. Specificity helps Microsoft engineers more quickly diagnose and resolve your issue. Your email address is used for communication purposes and for determining which accounts you're associated with. Your email address is also used to determine who your Microsoft representative is. Use your work email address that's associated with your publisher account.  
 1. Select **Next**,  and then review the log files by selecting the **Review/edit logs** button in the Review tab as shown in the following screenshot. Add or remove anything from the folder, as needed. The folder is compressed and sent to Microsoft after selecting **Next**.<br/><br/>![Screenshot of the Review tab of Report a Problem in Xbox Manager](xbom_report_problem_5.png)<br/>  
 1. A summary of your report appears and includes the number of files and the size of the upload as shown in the following screenshot. Select **Submit** to send the report to Microsoft. <br/><br/>![Screenshot of the Summarize tab of Report a Problem](xbom_report_problem_6.png)<br/><br/>
> [!NOTE]
> An email is sent to the address you entered in step 2 with a bug ID typically within one business day. The email is sent from [XBOXFS@microsoft.com (Xbox Feedback Notifications)](mailto: XBOXFS@microsoft.com). You can provide this ID to your Microsoft representative for assistance.  



<a id="ID4ECEAC"></a>

## See also  

[Xbox console game development: environment and tools](../_content/TOC.md)  

[Configuration (xbconfig.exe)](../commandlinetools/xbconfig.md)  

[Application Management (xbapp.exe)](../commandlinetools/xbapp.md)  

[Screen capture (xbcapture.exe)](../commandlinetools/xbcapture.md)  

[Device portal overview](../wdp/wdp.md)  

[Dev Home overview](../devhome/devhome-settings.md)  


