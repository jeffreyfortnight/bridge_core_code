---
author: M-Stahl
title: "Quick Resume Guidance for Developers"
description: "Quick Resume is a platform feature on the Xbox Series X&#124;S consoles that allows for users to preserve their games while they are suspended so that they can be resumed later within seconds."
kindex:
- Quick Resume
- Guidance for developers, Quick Resume
ms.author: blhaugli
ms.topic: article
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# Quick Resume Guidance for Developers  

## What is Quick Resume?  

Quick Resume is a platform feature on the Xbox Series X&#124;S consoles that allows for users to preserve their games while they are suspended so that they can be resumed later within seconds. The console supports saving the Quick Resume *state* for games when they otherwise would have been terminated, allowing for switching between multiple games quickly and easily.  

*Starting on August 18th 2021, Quick Resume will be enabled on all games built on Microsoft Game Development Kit (GDK) version 2104 (April 2021) or later.*  

## Quick Resume Requirements  

For your game to be automatically enabled for Quick Resume it must be built on the April 2021 Microsoft Game Development Kit (GDK) or later.  

> [!NOTE]
> As a reminder, we recommend that you always use the latest Update for a given Microsoft Game Development Kit (GDK) release.  

<a id="required_dev_settings"></a>

## Quick Resume Testing and Debugging Guidance for Developers  

Quick Resume can be tested on Xbox Series X&#124;S development kits using either the [xbApp](../../tools/tools-console/commandlinetools/xbapp.md) command line tool or [Visual Studio 2022](../../tools/tools-console/visualstudio/vs-2022-support-notes.md).  Testing is done by saving the state of a running title and then later restoring that state.  A title's suspend handler will be called during the save operation, and the resume handler will be called during the restore.  Quick Resume states can be restored either on the same console on which they were saved, or on a different console.

> [!NOTE]
> The March 2023 release of the  Microsoft Game Development Kit (GDK) contains a rich set of features for testing and debugging Quick Resume.  Testing Quick Resume using older releases of the Microsoft Game Development Kit (GDK) is possible, but limited. See [Testing Quick Resume using a Microsoft Game Development Kit (GDK) released before March 2023](#pre_2303_qr_testing) for information on testing Quick Resume using older releases.

Support for testing Quick Resume using [xbApp](../../tools/tools-console/commandlinetools/xbapp.md) is provided by the [save](xbapp.md#xbapp_save), [restore](xbapp.md#xbapp_restore) and [quickresume](xbapp.md#xbapp_quickresume) commands.  Quick Resume testing in Visual Studio is provided by the [Xbox Gaming Explorer](../../tools/tools-console/visualstudio/xbox-gaming-explorer.md). 


Several aspects of the console environment into which a title is restored much match the environment from which the title was saved, regardless of whether the save and restore happen on the same console or on different consoles.  Specifically:

* Console type (Xbox Series X or Xbox Series S). Restoring a state on an Xbox Series X that was created on an Xbox Series S is not supported, for example.
* Packaging method (loose file or packaged).  Saving a loose file build and then attempting to restore it on a console that has a packaged build of the same title (or vice versa) is not supported.
* Title build.  Both the 'save' and 'restore' consoles must have the same build of the title installed.  For packaged builds, the system checks the package's information as reported by [packageutil's info command](../../features/common/packaging/deployment/packageutil.md) during restore.  If the information doesn't match that in the saved state, the restore will fail.  For a loose file build, the system ensures that no files have changed, by default.  If a file has changed, the restore will fail.  Diagostic information describing which files changed between the two builds is displayed in both [xbWatson](../../tools/tools-console/xbWatson/xbwatson.md) and [Visual Studio's system monitor](../../tools/tools-console/visualstudio/xbox-system-monitor.md).  For loose file builds, the consistency checks can be relaxed using the **/Validate** parameter to [xbapp restore](xbapp.md#xbapp_restore).  Note that relaxing the consistency checks may result in unexpected errors if title binaries or content has changed.
* Files on title scratch.  For both loose and packaged builds, the system ensures that no files have changed, by default.  This check can be relaxed using the **/Validate** parameter to [xbapp restore](xbapp.md#xbapp_restore).
* The [Profiling Mode](../../features/console/memory/system-memory-tooling.md) setting must match.
* The 'save' and 'restore' consoles must be in the same [Console Mode](../archive/console-modes-toc.md).
* The version of the recovery must be the same on the 'save' and 'restore' consoles.

If testing your game's response to Quick Resume differs from your results when testing typical suspend/resume functionality via provided Microsoft Game Development Kit (GDK) tools, and if the Visual Studio debugging support doesn't help resolve the issue, please reach out to your Microsoft Representative so that we can investigate the issue with you. 

### Testing using xbApp

Use the following series of [xbApp](../../tools/tools-console/commandlinetools/xbapp.md) commands to test Quick Resume for your title by saving and restoring its state:  

1. Open an Xbox Scarlett Gaming Command Prompt and ensure that you are connected to your devkit by running:  
&nbsp;&nbsp; `xbconnect [IP Address of Development Kit]`  

2. Execute `xbapp list` to display all currently installed packages on the console and identify your title's AMUID.  
&nbsp;&nbsp; It will be listed as `FullPackageName!Entrypoint`.  

3. Launch your title by executing the following command:  
&nbsp;&nbsp; `xbapp launch FullPackageName!Entrypoint`  

4. Your game will launch as normal. Proceed to any area of the game that you wish to test for Quick Resume.  

5. When ready, initiate the state saving process by executing the following command:  
&nbsp;&nbsp; `xbapp save FullPackageName!Entrypoint`  
&nbsp;&nbsp; Your game will lose focus on the console and be suspended.  

6. Initiate Quick Resume of your title by executing the following command:  
&nbsp;&nbsp; `xbapp restore FullPackageName!Entrypoint`  

Quick Resume states saved using this set of commands can only be restored once.  The state is automatically deleted from the console after being restored.  This save and restore behavior matches that of Quick Resume on a retail console.

Quick Resume states can also be assigned a name when they are saved.  Assigning a name to a state enables additional testing and debugging scenarios.  Specifically, the ability to create multiple saved states for the same title, to restore a state multiple times and the ability to move states between consoles.  Named states will also overwrite the connected storage state and the PLS drive for the game when they are restored.  These additional capabilities are useful in several scenarios.  For example, when a tester encounters an issue they can save a Quick Resume state and send it to a developer to debug on a different console, assuming the console environments match. 

The following series of [xbApp](../../tools/tools-console/commandlinetools/xbapp.md) commands demonstrate how to name a state and move it between consoles.

1. Use the **/State** parameter to [xbapp save](xbapp.md#xbapp_save) to assign a name to the saved Quick Resume state:  
&nbsp;&nbsp; `xbapp save FullPackageName!Entrypoint /State:Dec09_Build`  

2. Use the **/Retrieve** parameter to [xbapp quickresume](xbapp.md#xbapp_quickresume) to copy the named state from the console and save it to a file on a development PC.  
&nbsp;&nbsp; `xbapp quickresume /Retrieve Dec09_Build Dec09_Build.qrstate`  

3. Copy the saved state to another console using the **/Deploy** parameter to [xbapp quickresume](xbapp.md#xbapp_quickresume).  
&nbsp;&nbsp; `xbapp quickresume /x:10.159.14.89 /Deploy Dec09_Build.qrstate Dec09_Build`  

4. Use the **/State** parameter to [xbapp restore](xbapp.md#xbapp_restore) to restore the named state.  Use the optional **/Validate** and **/CreateMissing** parameters to control how strictly file consistency is checked, and missing scratch files are handled, during the restore.  In the following example, only readonly files are checked for consistency and any missing files on the title scratch drive are recreated.  
&nbsp;&nbsp; `xbapp restore FullPackageName!Entrypoint /State:Dec09_Build /Validate:readonly /CreateMissing`
 

### Testing and Debugging using Visual Studio 2022

Quick Resume states can be saved, restored and debugged using the [Xbox Gaming Explorer](../../tools/tools-console/visualstudio/xbox-gaming-explorer.md) in the Visual Studio 2022 IDE.

> [!NOTE]
> Quick Resume testing and debugging is only available in Visual Studio 2022.  Visual Studio 2019 is not supported.

To initiate a save, select **Quick Save** from the Gaming Explorer's context menu.

![Initiating a Quick Save from the Visual Studio Gaming Explorer](vs-qr-debugging-save.png)

If a title has a saved Quick Resume state, a **QR** graphic is added next to the title in Gaming Explorer.

![A title with saved state as shown in the Visual Studio Gaming Explorer](vs-qr-debugging-saved-state.png)

To resume the title, select **Quick Resume** from the context menu.  To debug through a Quick Resume, choose **Debug Quick Resume** from the context menu.  If you previously had a break set on your resume handler, that breakpoint will be triggered when the Quick Resume state is restored and the debugger attaches.

![Debugging a Quick Resume](vs-qr-debugging-debug.png)

Quick Resume states can be named when they are saved using the context menu for a title in the [Xbox Gaming Explorer](../../tools/tools-console/visualstudio/xbox-gaming-explorer.md).  Use the **Create Quick Resume State** context menu to save a Quick Resume state and assign it name.  Enter a **Name** and a **Description** and select the checkmark to save the state.

![Saving a named Quick Resume state](vs-qr-save-named-state.png)

Named states are listed under the **Quick Resume States** section of the [Xbox Gaming Explorer](../../tools/tools-console/visualstudio/xbox-gaming-explorer.md) home tab.  Use the context menu for a state to copy it from the console back to a development PC, or to resume, debug, delete, or view the state's properties.

![A set of saved Quick Resume states in the Xbox Gaming Explorer](vs-qr-saved-states.png)

If a state cannot be restored because the environment on the 'restore' console doesn't match that of the 'save' console due to a property mismatch, [Xbox Gaming Explorer](../../tools/tools-console/visualstudio/xbox-gaming-explorer.md) will display a warning icon, with a tooltip, that describes why the state can't be restored.

![A warning is displayed if a state cannot be restored on the target console](vs-qr-saved-states-restore-warning.png)

When resuming a saved state for a loose file build, all files opened read-only will be checked for consistency with the files from the build of the title on the console.  When resuming a state that is not named, all files including those open for write, will be checked for consistency.  This checking can be relaxed using the **Validate** and **Create Missing Files** options in the **Xbox** node of Visual Studio's options dialog.  See [xbapp resume](xbapp.md#xbapp_resume) for more details on this settings.

![Settings to console the consistency checks performed when resume a saved Quick Resume state](vs-qr-resume-vs-options.png)

States that have been copied to a development PC from a console can be deployed to a different console using the **Deploy**  button.

![Copying a saved Quick Resume state to a console](vs-qr-deploy-state.png)

<a id="pre_2303_qr_testing"></a>
## Testing Quick Resume using a Microsoft Game Development Kit (GDK) released before March 2023

To test Quick Resume using a Microsoft Game Development Kit (GDK) released before March 2023, please ensure that your development environment is setup as follows:  

* **Development kit**  
  * The development kit must be set to either Anaconda or Lockhart Profiling Modes.  
  * Other profiling modes are not supported.  
  * Ensure the following debug options are set via Xbox Manager or [xbconfig.exe](../../tools/tools-console/commandlinetools/xbconfig.md) using the command line below:  
    * `ExtraTitleMemory=0`  
    * `ToolingMemoryOverflow=false`  
    * `ProfilingMode=off`  
    * `ERAGraphicsDriverMode=Retail`  
  * Command Line:  
    * `xbconfig.exe ExtraTitleMemory=0 ToolingMemoryOverflow=false ProfilingMode=off ERAGraphicsDriverMode=Retail`  
  * Ensure PIX is **not** connected to the development kit.  
* 
**Title Configuration**  
  * The title must be deployed to the development kit as a packaged build.  
    * Loose file and "Run From PC" deployment modes are not supported.  
  * Title may not use title scratch storage as it will cause the title to hang after being Quick Resumed.  
    * This is also true for titles being released to retail.  
    * Temporary and Persistent Local Storage are both safe to use.  

The following limitations also apply:

* Quick Resume states cannot be moved between consoles.
* The ability to debug through a Quick Resume is off by default in Visual Studio 2022.  Use the **Enable Quick Resume Features** setting under the **Xbox** node of Visual Studio's Tools/Options dialog to enable Quick Resume debugging.

![Enabling Quick Resume debugging using Tools/Options](vs-qr-debugging-option.md.png)

* A quick save cannot be triggered from Visual Studio if the title is currently being debugged.  If a debugger is attached, the Quick Save menu item will be disabled in the Xbox Gaming Explorer.



## Quick Resume Testing Guidance for QA  

While validating your game's Quick Resume experience, consider testing your title's behavior under many of the same scenarios you would test for normal suspend and resume including:  

* Controller changes that occur after suspending  
* User and controller pairing that occur after suspending  
* Network changes that occur after suspending  
* Audio device changes that occur after suspending  
* Privilege changes/child account settings changes that occur after suspending  
* Console reboots that occur after suspending  
* Extended time passing between save and restore  

