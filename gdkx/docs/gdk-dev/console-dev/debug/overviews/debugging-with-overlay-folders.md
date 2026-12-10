---
author: M-Stahl
title: "Debugging with Overlay Folders"
description: "How to use Overlay Folders to locally debug and iterate on title changes without modifying files in the underlying on-disk folder structure."
kindex:
- Overlay Folders
- Package debugging
ms.author: douglau
ms.topic: article
edited: 12/19/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# Overlay Folders

> [!NOTE]
> Generally, the Tools SKU enables you to upgrade the Tools from the GDK without having to upgrade other GDK components (for example, headers, libraries, and Game OS). The Overlay Folders feature is an exception in that it depends on support from the Game OS, which is released as part of the GDK but not the Tools SKU.


## Canonical uses of overlay folders

Overlay folders are well-suited to scenarios where a game developer wants to locally update a single file, or a few files, within a title but leave the underlying storage for the original game files intact. Consider the following examples.  
   *   Abigail is testing a packaged version of her title on her Xbox One ERA Development Kit. She encounters a bug in the title and knows the root cause. She quickly fixes the offending code locally on her development PC. On her devkit, she creates an overlay folder that's associated with her title's package. She copies the executable containing her fix into the overlay folder, launches the title, and is immediately able to verify that the fix corrected the bug. This dramatically increases her iteration time. Previously, she had to repackage the whole title and redeploy the package to the console before she could test this kind of fix.

   *   Felix maintains a playtest lab where devkits are configured to run a variety of games on demand, over his studio's network, from loose file builds stored on a centralized build server (using Run from a PC deployment model). One of the playtesters discovers a severe bug. A developer provides a private .dll to Felix, who configures it in an overlay folder on one of the lab machines. With the private .dll overlayed, the game now runs without issue. Felix was able to test the fix locally on one devkit without having to modify the network-shared version of the game, lowering the risk of disrupting other playtesters.

Overlay folders are designed to enable quick, iterative changes to a title, even when the original package that was used to install the title is unavailable, or can't be modified.

## Overlay folder concepts  
Using an overlay folder, a developer can *overlay* or replace the version of a file in a game with an alternate version that is stored elsewhere, including loose on a local drive or somewhere on the network. The core concepts you need to understand to use overlay folders successfully are the following:
   *  **Set:** Associate the package full name for your game with the path to a folder where your overlay files will be stored. When set, the package full name and path essentially form a key-value pair that persists across reboots of the devkit.
   *  **Get:** Retrieves the overlay folder path that's currently associated with a specific package full name.
   *  **List:** Lists all the package full name (PFN)/overlay folder path pairs registered on the dev kit.
   *  **Clear:** You can clear (also known as *reset*) the overlay folder for a specific package full name, or for all package full names. This simply removes any overlay folder path that was previously associated with the package full name.

Let's use an example to illustrate these concepts. Omar is testing a game called MyGame. The game's main executable is MyGame.exe, and it's installed as part of the game's launch chunk. Other parts of the game can be loaded while the game is running, so they're in chunks that are streamed to the console after the launch chunk has been installed. installlazily.dll is one binary that may be streamed to the console after the game is launched. A developer, Eugenia, fixed a couple of bugs in last night's packaged build of MyGame and would like for Omar to test the fixes.
He can set up to test the fixes easily, even without asking Eugenia to repackage MyGame, by using an overlay folder as follows.

   1. Omar uses the GDK command prompt to create a new folder on the system scratch drive of his Xbox dev kit.
      ```
      @REM Create the overlay folder on the devkit's system scratch drive.
      mkdir \\MyDevKit\SystemScratch\MyGameOverlay\
      ```
   2. He then copies the fixed binaries into the newly created overlay folder.
      ```
      @REM Copy two files to the overlay folder on the console.
      copy c:\Development\MyGame\game.exe \\MyDevKit\SystemScratch\MyGameOverlay\
      copy c:\Development\MyGame\installlazily.dll \\MyDevKit\SystemScratch\MyGameOverlay\
      ```
   3. Next, Omar sets his folder as the overlay folder for his game.
      ```
      @REM Register the overlay folder for the package. Because it's in the scratch drive, it's relative to D:\ on the console
      xbapp overlayfolder MyGame_1.0.0.0_neutral__cw5n1h2txyewy xD:\MyGameOverlay
      ```
   4. Finally, he installs the launch chunk from last night's package build.
      ```
      @REM Install the package's launch chunk and register the game.
      xbapp install /l c:\Development\MyGame\Packages\MyGame_1_0_0_0.xvc
      ```  
   5. Now he's ready to test. He launches his game as usual.

When the game is launched, game.exe from the overlay folder is loaded (that is, not the game.exe copied to the console as part of the package's launch chunk). After streaming installation progresses to the point that the chunk containing installlazily.dll has been installed, the game is notified that the chunk is available, and it loads installlazily.dll. The version of installlazily.dll from the overlay folder will be loaded. As a result, the fixed binaries from the overlay folder enable the unmodified package to run properly, and Omar reports that the issues are resolved.

## Design implications
The devkit is doing a lot of work transparently on behalf of the developer to make overlay folders easy to use. Although it's transparent, there are aspects that you should understand to maximize the benefits you get from overlay folders.

### Flexible workflow
In the previous example, Omar decided to set up the overlay folder first and then install last night's packaged build. He could just have easily decided to install the package first.
As long as the folder containing the overlay files exists and is reachable, the overlay folder has been set to associate the game's package full name with the overlay folder path. The game is installed/registered at the time the developer attempts to launch it, and the files in the overlay folder will be used to run the game. The order of those operations is up to the developer.
   *  The game doesn't have to be installed/registered at the time the overlay folder is set.
   *  The directory referenced in the overlay folder path doesn't need to exist or be reachable when the overlay folder is set.
   *  New files and directories added to the overlay folder, including during game execution, are used in subsequent FileOpen calls as the game runs.
   *  There is no side-effect caused by uninstalling/reinstalling the game after the overlay is set.

> [!NOTE]
> Overriding the MicrosoftGame.config of your title in an Overlay folder is not currently supported.

### Choice of development tools
In the previous example, Omar created a directory on the Xbox devkit and copied files into it by using the GDK command prompt (that is, using mkdir and copy).  Instead, he could have chosen to use other tools.
   *  GDK remote tools (for example, xbdir and xbcp)
   *  Windows graphical tools (for example, File Explorer)
   *  Bash shell commands
   *  Third-party tools

Similarly, Omar set his overlay folder by using xbapp on the command line. Overlay folder configuration is also supported via the following:
   *  Xbox Manager
   *  Xbox Device Portal
   *  Developer Home (Dev Home)
   *  Xbox Tools Framework API

### Transparent operation and diagnosis  

#### Visual indicator
An overlay folder is easy to "set and forget." After an overlay folder is set, files and directories within it can be added/updated/removed without changing the overlay folder setting. As a result, we provide visual cues in the graphical tools to proactively remind developers that they've set an overlay folder for a title.

#### Debug output
When a game is activated and an overlay folder is set for its package full name, debug output will be written to reflect that an overlay was found, and files that are loaded from the overlay folder are output as well.

## Configuring overlay folders  

### Configuring an overlay folder from the command line
As shown in the previous section of this topic, an overlay folder for a specified package full name can be retrieved, set, updated, and reset by using the [xbApp overlayfolder](xbapp.md#xbapp_overlayfolder) command.

### Configuring an overlay folder from Xbox Manager
Xbox Manager provides the ability to view, add, and delete the overlay folder path for a package full name. For more information, see [Managing Applications and Files (Xbox Manager)](../tools\tools-console\xbom/manager-tool-managing-applications.md)

### Configuring an overlay folder from Xbox Device Portal
Xbox Device Portal provides the ability to view, add, and delete the overlay folder path for a package full name. For more information, see [Managing overlay folders (Xbox Device Portal)](../tools\tools-console\wdp/windows-device-portal-on-xbox-overlay-folders.md).

### Configuring an overlay folder from Dev Home
Dev Home provides the ability to view, add, and delete the overlay folder path for a package full name. For more information, see [Managing overlay folders (Dev Home)](../tools\tools-console\devhome/devhome-overlay-folders.md).

### Configuring an overlay folder by using the Xbox Tools Framework (XTF) API
XTF provides the ability to query, add, and clear the overlay folder path for a package full name. For more information, see [Additional Xtf APIs](../reference\tools\xtf\xtfapi/atoc-xtfapi.md).  

### Configuring console-relative paths

Overlay folder paths have a console-relative view. By specifying E:\Overlay, the console will look for E:\Overlay in the System OS and fail to find it. This is due to the nature of how overlays are processed - the System OS and Title OS rather than PC tooling is responsible for processing overlays.

To properly configure your Overlay folder, please use the below guidance.

* You can share the overlay folder via SMB and then use the \\FQDN_PC_NAME\shared_overlay path:
    * Example: <code>xbapp.exe overlayfolder bo5-dev_1.0.0.0_neutral__ht1qfjb0gaftw \\FQDN_PC_NAME\shared_overlay </code>
    * NOTE: The console will need credentials for the SMB share via xbcred add FQDN_PC_NAME\shared_overlay FQDN\USER_NAME PASSWORD
    * NOTE: You'll want to use the fully qualified domain name in all ways you refer to this path to avoid name resolution issues.
* You can use Run-from-PC over XBTPLink, using xbtp:\\FQDN\Q:\overlay
    * Example: <code>xbapp.exe overlayfolder bo5-dev_1.0.0.0_neutral__ht1qfjb0gaftw Q:\overlay </code>
    * NOTE: You will need to ensure XbtpLinkSvc.exe is started and the firewall allows TCP port 4201 to connect to it.
    * NOTE: in pre-October 2021 versiosn of the GDK, it was required to use xbtp:\\FQDN_PC_NAME\ to build the xbtp path to the overlay folder, this is no longer required, simply specify the path to the network folder.  
* You can use the D:\ in the System OS, copying the file(s) via xbcp: <code>xbcp Q:\overlay\mygame.exe xd:\overlay\ </code>
    * Example: <code>xbapp.exe overlayfolder bo5-dev_1.0.0.0_neutral__ht1qfjb0gaftw xD:\overlay</code>
    * NOTE: In this case, you will use xD:\overlay for the overlay folder.

For a small number of files, the local System OS folder (option #3) is probably best.  It will allow the console to consume the overlay without being tied to your PC.  If you need to replace a larger number of files, it may be easier to use the 1st or 2nd options.

### Performance impact of overlay folders

Overlays folders will add a small cost to every file open.  The cost is much less if the overlay is configured for a System OS location (option #3 in the previous section).  This is because every Title file open against the G:\ will first process a lookup into the System OS to see if the overlay folder contains the path.  This cost is paid regardless of whether the particular file has an overlay.

If the overlay folder is located on the development PC, the performance impact should be considered comparable to running a title via Run From PC. With each file read, the overlay folder will be checked to determine if a file exists there that should be read instead and, if so, it will be pulled to the dev kit from the development PC. It is recommended to use an overlay folder in the System Scratch on the dev kit to avoid this cost when using overlay folders for folder deployments and package installs.

### Configuring overlays while title is running

Overlay folders are applied at volume mapping time, so a title restart will be required to apply a new overlay. A way to configure this ahead of time fore your title to access is to set an empty folder as the overlay for your title and add files to it later on. This empty overlay folder will still incur a small performance overhead as described in the above section.

### Using overlay folders with launch-chunk package installs

Overlay folders support overlaying files on a launch-chuck package install, where only a part of the package is installed. In this scenario, <code>xbapp install</code> should be run with the /W flag.

/W is needed for any install where the package might request additional chunks after the initial 'xbapp install' finishes. In this case, chunks after the launch chunk are going to be requested when launching the title.

### Security considerations  

#### Accessing overlay folders
When an overlay folder is configured on the developer PC, it's necessary to explicitly grant the console permission to access the folder on the developer PC. The XRFS service running on the development PC will only allow the console to retrieve files from local folders that have been added to its access list. An overlay folder is added to the XRFS access list by using a command line as follows.

```  
@REM On the development PC, add the local overlay folder to the XRFS Service's "allow list."
C:\>xrfssvc.exe /paths:add=C:\overlayfolders\MyGame1  
```  

Setting an allow list is required in any scenario where the Overlay folder is off of the dev kit.

#### Accessing overlay folders on network shares  
When accessing an overlay folder that resides on a network share, it's necessary to ensure that user credentials with permission to access the network share are registered on the devkit. This can be achieved by using the [xbCred](../tools\tools-console\commandlinetools/xbcred.md) command, or equivalent capabilities in Xbox Manager and Xbox Device Portal.

## See also

[Xbox game development: environment and tools](../_content/TOC.md)  
[Deploying your title to your Xbox dev kit](../../dev-kits/concepts/deployment.md)



