---
author: aablackm
title: "Deploying your title to your Xbox Development Kit"
description: "Describes how to deploy titles to your Xbox Development Kit."
kindex:
- Deployment
- Deployment Overview
- Deployment Overview Deploy Platform Issues#Deploy-PlatformIssues
- deploy
- Xbox Transfer Device
- XTD
- 10GbE
- Ethernet
- Debug NIC
- Run from PC
- RfPC
- Priority File Set
- Push
- Folder
- registernetworkshare
- Streaming Install
- package
- XVC
- unified scratch
- drives
- registration
- launch
- network share
- xbapp
- XrfsSvc
- XbtpLinkSvc
- xbtplink
- WDP
- XTF errors
- Deployment Troubleshooting
- Overlay folders
- data caching
- Unregistered Folder
- Unregistered Install
- Unregistered Network
- Hosts
ms.author: dmcmahon
ms.topic: article
edited: 04/16/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Deploying your title to your Xbox Development Kit

> [!NOTE]
> As of the March 2022 Microsoft Game Development Kit (GDK), Run from PC has additional functionality to control the priority of files being cached with data caching (Priority File Set). This is aimed to help improve predictability and ease of use when using Run from PC with data caching to iterate on your title. [Data caching](deployment.md#RfPC-DataCache) with Run from PC is the supported path for iterating on your title if you are leveraging [Direct Storage](../gdk-dev\console-dev\overviews\file-system/storage.md). For more information on Priority File Set, see [Priority File Set control for Run from PC data caching](deployment.md#RfPC-PFSDataCache).

Deployment is a fundamental part of developing titles for Xbox consoles: every individual in a development studio uses some form of deployment to see the title running on the Xbox development consoles.  

This topic details the different deployment types, how to use the Microsoft Game Development Kit (GDK) tools to deploy your title, ways to improve your iteration speed, and additional information about changes to deployment with the Microsoft Game Development Kit (GDK).

| Section | What's covered |
|------- |------- |
| [Deployment types](#Deploy-Types) | The different types of deployment that are available in the Microsoft Game Development Kit (GDK) |
| [Tools to support deploying and launching your title](#Deploy-Tools) | How to deploy and launch your title by using Microsoft Game Development Kit (GDK) tools |
| [Improving iteration speed](#Deploy-Speed) | Recommendations on ways to improve your iteration speed |
| [Changes to deployment in the Microsoft Game Development Kit (GDK)](#Deploy-GameCore) | Changes in the Microsoft Game Development Kit (GDK) that effect deployment |  
| [Troubleshooting deployment issues](#Deploy-Trouble) | Common steps to troubleshoot deployment issues |  
| [Deployment systems overview](#Deploy-Systems) | Overview of key deployment systems that power the different deployment types |  

<a id="Deploy-Types"></a>

## Deployment types

This section describes the different deployment types that are available in the Microsoft Game Development Kit (GDK) and provides use cases that we recommend for each type.

### Deployment and identity

Microsoft Game Development Kit (GDK) titles can be deployed and launched on Xbox dev kits without the need of title identity being configured ahead of time. This allows for more flexibility iterating on your title early on in development without the need of a [MicrosoftGame.config](../features\common\game-config/MicrosoftGameConfig-Overview.md) file. Certain functionality, such as Xbox Live, that requires identity is limited in this scenario.

Terms such as *Unregistered* or *Registration-free* have been used to describe the title's state when deployed. The Game OS is still running with a stub identity, which is preregistered when titles of this type are launched.

### Description of deployment types

There are three methods of getting your title onto your dev kit with the Microsoft Game Development Kit (GDK). The following terminology describes the types of deployment options that are available to deploy your title to your dev kit.

* **Push:** Push deployment is the default method of deploying your title for testing on an Xbox dev kit. Using this method deploys the title to a folder on the title scratch drive. The title is ready to launch after it has been fully copied to the destination folder.
* **Run from PC:** Run from PC is the method of deploying your title for testing on an Xbox dev kit without having to transfer the entire contents of your game to the console. It provides dramatically better iteration times compared to Push deployment. Run from PC utilizes a network share on your development PC as a staging area for your title. File contents are streamed on demand to the console, and hosted files can be updated dynamically, even while the game is running.
* **Streaming Install**: Streaming Install is the method of installing your [packaged](../features\common\packaging\overviews/packaging.md) title (as an .xvc) onto the Xbox dev kit. Package installations of your title are the most representative of retail feature functionality and performance. For more information, see [Streaming Installation and Intelligent Delivery: an overview](../features\common\packaging\overviews/streaming_install-intelligent_delivery.md).

Many Microsoft Game Development Kit (GDK) tools display the deployment type of an existing title on the dev kit. In these scenarios, the following terminology is used to describe how a title was deployed to the dev kit.

* **Folder:** The Folder deployment type indicates that the title is a loose-file folder and was deployed to the dev kit via Push deployment.
* **Install:** The Install deployment type indicates that the title is a packaged .xvc and was installed to the dev kit via Streaming Install.
* **Network:** The Network deployment type indicates that the title is being accessed on a network share on the development PC via Run-from-PC deployment. Run from PC supports deployment with [Direct Storage][directstorage-overview.md] by using data caching. For more information, see [Run from PC Data caching](#RfPC-DataCache).
* **Unregistered Folder:** The Unregistered Folder type can indicate two states of deployed files. The first state is that another deployment of a title with the same identity has occurred. In this scenario, the previously deployed title is unregistered, but its loose files remain on the dev kit, ready to be launched again. The second state is that the title is deployed without identity and as such isn't [registered](../../overviews/title-registration-console.md).
* **Unregistered Install:** The Unregistered Install type indicates an installed .xvc package that was previously registered on the dev kit. This deployment type will be present when iterating on a folder or network deployed version of your title that shares the same identity information as a registered package. Re-launching the packaged version of your title will re-register it on launch.
* **Unregistered Network:** The Unregistered Network type can indicate two states of available files. The first state is that a network share was indicated to be preserved and another deployment of a title with the same identity has occurred. The second state is that the title present in the network share doesn't contain an identify definition.

### Using Push deployment to deploy your title

Push deployment is recommended for developers who want to have more consistent IO and CPU performance at the cost of an up-front delay when the title is copying to the dev kit. After the title is copied to the dev kit, there's no intermediary cost of streaming files from the development PC to the dev kit. This deployment method is often used as a primary method of testing performance scenarios ahead of packaging your title and for offline scenarios where a dev kit isn't connected directly to a development PC.

Push deployment checks for time stamp plus size comparison differences between the title files on the development PC and the dev kit on subsequent deployments and only deploys what's different. In addition to this, orphan files can be removed by using the `xbapp deploy /s` command-line option or the "Remove extra files from target device" option in Visual Studio. For more information about `xbapp deploy` options, see [Application Management (xbapp.exe)](../tools\tools-console\commandlinetools/xbapp.md).

Xbox titles can be deployed to a folder on the unified scratch drive, allowing multiple versions of a title to coexist on a single console. This can be accomplished by using the `xbapp deploy /F` command-line option, the "Deployment Folder" option in [Xbox Manager](../tools\tools-console\xbom/xbom.md), and the "Remote Directory" option in Visual Studio. Push deployments can target different deployment drives so you can easily test your title on an internal retail drive, internal development drive, or external drive. For more information about development drives that are available on each dev kit, see [Developer storage with the Microsoft Game Development Kit](../../overviews/file-system/storage.md).

Only a single version of the title can be [registered](../../overviews/title-registration-console.md) at a time, and this is the version that's executed when the title is launched. The registered version can be explicitly changed by directly registering a new version or implicitly by, for example, Push-deploying or launching another version of a title.  

### Using Run from PC to deploy your title

We recommend Run-from-PC deployment for developers who want to prioritize productivity as it removes the up-front delay to deploy a title from the development PC to the dev kit. Any changes to the network share on the PC are made available to the running title. Run from PC has a performance effect on IO efficiency and CPU cost because the overhead of streaming files from the development PC. This deployment method is often used as a primary method for efficient developer iteration on title code or iteration that requires a small amount of change to title binaries.

Run-from-PC deployment significantly improves productivity during title development by removing the time required to deploy a title from the development PC to the dev kit. With this feature, you register your game with the dev kit via Xbox Manager, Windows Device Portal (WDP), or the command line, and then simply launch the title on the console with no deployment or setup time required.
  
This works by the files on the development PC being presented to the Game OS as a local G:\ drive, allowing the title to run on the console immediately after registration. Additionally, changes made to files on the network share are immediately reflected on the console, allowing for dynamic update of resources if files aren't locked by the title.

Starting with the June 2020 GDK & recovery, Run from PC on the Xbox Series X Dev Kit can utilize [data caching](deployment.md#RfPC-DataCache) to optimize run-to-run performance. This feature must be enabled if using Run from PC with [DirectStorage](../gdk-dev\console-dev\overviews\file-system/storage.md). This feature is off by default but can be enabled on Xbox Series X Dev Kits.

#### Using Run from PC over XBTP deployment  

Run-from-PC deployment doesn't require an SMB network share (or credentials on the console) by default and takes advantage of the Xbox Transfer Device (XTD) to reduce TCP/IP network bandwidth usage/increase speed. An executable, *XrfsSvc.exe*, is included in the GDK tools to support this functionality. The executable launches in the context of the user who is signed in and accesses files on behalf of the console. Because *XrfsSvc.exe* launches in the user context, no SMB network share credentials are required by the console. The console accesses files that are accessible to the user via *XrfsSvc.exe*.

#### Setup for Run from PC over XBTP

Often, you don't need any setup to use this new Run-from-PC mode. Simply pass a local path on the development PC as the source in Visual Studio, Xbox Manager, or WDP Run-from-PC deployment options or via `xbapp registernetworkshare`.
The Run-from-PC tools starts the necessary .exe files ([*XbtpLinkSvc.exe*](../tools\tools-console\commandlinetools/xbtplinksvc.md) and *XrfsSvc.exe*) that are required by `XbtpLink` to serve the data, set it to start automatically on sign-in (so that you don't need
to relaunch after a PC restart or sign-in), and add the path that you pass to an allow list so that the console can request data from that location.

> [!NOTE]
> In the case of Visual Studio, a local path on the development PC isn't required. It defaults to the current project output location.  

Following is an example of passing a local path to Run from PC `registernetworkshare`.

```
C:\>xbapp registernetworkshare d:\share\run_from_games\cube
Package Full Name: Xbox.Samples.ERA_1.0.0.0_neutral__8wekyb3d8bbwe
Aumids returned:
  Xbox.Samples.ERA_8wekyb3d8bbwe!Cube.ERA.Application

The operation completed successfully.
```

`xbapp list /d` can be used to verify a Run from PC over XBTP registration. The `xbtp:` URI indicates the usage of XBTP for transfers as shown in the following example.

```
C:\>xbapp list /d

Registered Applications by Package Full Name:

   Xbox.Samples.ERA_1.0.0.0_neutral__8wekyb3d8bbwe
        Network: xbtp:\\devpc\d:\share\run_from_games\cube
        ContentId: {2374C02D-899C-AA8F-AC19-60213F75E07D}
        Xbox.Samples.ERA_8wekyb3d8bbwe!Cube.ERA.Application
```

#### Firewall setup

You may encounter firewall notifications for *XbtpLinkSvc.exe* accepting incoming connections on TCP port 4201 from consoles. Allowing *XbtpLinkSvc.exe* to accept incoming connections provides a
much better experience. If network policy restricts incoming connections to *XbtpLinkSvc.exe*, `xbconnect /data` needs to be executed often for each console to ensure that a
PC-initiated connection has been made to the console. Allowing these incoming connections enables consoles to initiate on-demand connections to the PC.

A suitable firewall rule named "Xbox Transport Link Service (inbound)" can be added to the Windows Firewall by using the following command from an elevated command prompt.
```
netsh advfirewall firewall add rule name="Xbox Transport Link Service (inbound)" dir=in action=allow protocol=tcp localport=4201
```

> [!NOTE]
> The previous firewall command is a specific example for the Windows Defender Firewall. Configuring firewall ports might require different steps with other firewall configurations.


#### Advanced Run from PC over XBTP setup

When a local folder is specified in `xbapp registernetworkshare`, it's assumed that you intend to set up the folder for Run from PC over XBTP.
However, under certain circumstances, the automatic behavior might not be ideal. If you want to target another PC (for example, in a lab scenario),
you can specify the specific target of using the `xbtp:` URI. The URI format is as follows.

```
xbtp:\\TARGETPC\PATH_ON_PC
```

The `TARGETPC` is assumed to be the local PC when specifying local paths. Following is an illustration by using the URI syntax. Notice that the allowed path list on the remote PC needed to be
updated to allow access to the files. For additional information about the access list, see the XrfsSvc settings section later in this topic.

```
C:\>xbapp registernetworkshare xbtp:\\remotepc\d:\share\run_from_games\cube
The package is invalid or contains invalid features. Check that the package is a valid Xbox package.

[Running command on remotepc]
C:\>XrfsSvc.exe /paths:add=d:\share\run_from_games

[Running command on remotepc]
C:\>XrfsSvc.exe /paths:list
Configured Paths for File Sharing:
  d:\share\run_from_games\

C:\>xbapp registernetworkshare xbtp:\\remotepc\d:\share\run_from_games\cube
Package Full Name: Xbox.Samples.ERA_1.0.0.0_neutral__8wekyb3d8bbwe
Aumids returned:
  Xbox.Samples.ERA_8wekyb3d8bbwe!Cube.ERA.Application

The operation completed successfully.

C:\>xbapp list /d

Registered Applications by Package Full Name:

   Xbox.Samples.ERA_1.0.0.0_neutral__8wekyb3d8bbwe
        Network: xbtp:\\remotepc\d:\share\run_from_games\cube
        ContentId: {2374C02D-899C-AA8F-AC19-60213F75E07D}
        Xbox.Samples.ERA_8wekyb3d8bbwe!Cube.ERA.Application

The operation completed successfully.
```

#### XrfsSvc settings 

*XrfsSvc.exe* maintains a list of allowed paths for file access control. For a file to be allowed, it must be a child of one of the allowed paths. Typical usage using `xbapp registernetworkshare [LOCAL_PATH]`
will automatically add paths to the allow list. Allow list management is maintained by using *XrfsSvc.exe*. The relevant commands from `XrfsSvc.exe /?` are as follows.

```
C:\Program Files (x86)\Microsoft GDK\bin>XrfsSvc.exe /?
XrfsSvc.exe [+|-|/ options]
  +/-option:
    cache:meta        Enable meta data caching.
    cache:data        Enable file data caching. (Not Implemented)
    cache:all         Enable all caching.
  /paths:
    paths:add=PATH    Adds the path to the allow path list.
    paths:del=PATH    Removes the path from the allow path list.
    paths:clear       Clears the entire allow path list.
    paths:list        Lists the currently allowed paths.
  /options:
    ?                 Print this help.
    log:error         Log errors and critical information (default).
    log:info          Log at information level.
    log:verbose       Log at verbose level.
    log:diagnostic    Log at diagnostic level.
    logfile=PATH      Log to this file. Spaces in file name not supported.
    options:set       Save remaining options for use on service startup.
    options:clear     Clear service startup options.
    options:print     Show service startup options.

  Examples:
    XrfsSvc.exe /log:error /logfile=D:\log.txt
    XrfsSvc.exe +cache:all -cache:data

C:\Program Files (x86)\Microsoft GDK\bin>XrfsSvc.exe /paths:list
Configured Paths for File Sharing:

C:\Program Files (x86)\Microsoft GDK\bin>XrfsSvc.exe /paths:add=d:\share\run_from_games

C:\Program Files (x86)\Microsoft GDK\bin>XrfsSvc.exe /paths:list
Configured Paths for File Sharing:
  d:\share\run_from_games\
```

> [!NOTE]
> If a path is being added with `/paths:add=PATH`, the path is first processed against the existing rules. If the existing rules allow the path, the path isn't added.
There's a limited amount of path space that's available for storing the allowed paths. The current path space limit is 32 K wide characters. This setting is stored in the registry value
`HKEY_CURRENT_USER\Software\Microsoft\Durango\XrfsSvc\AllowedPaths`. This registery setting is unique per user and any direct modification should be done with the matching user account. 
For example, if your automation machines use a service account you will need to be logged into the machine as the service account to access the correct registry entry.

#### XbtpLinkSvc settings

[XbtpLinkSvc.exe](../tools\tools-console\commandlinetools/xbtplinksvc.md) can be configured to autostart on sign-in. This setting offers the best experience when using Run from PC. If not configured, `xbconnect /data` should be run after sign-in.
[XbtpLinkSvc.exe](../tools\tools-console\commandlinetools/xbtplinksvc.md) settings can be queried by using `XbtpLinkSvc.exe /query`. Help is available by using `XbtpLinkSvc.exe /?`. Most options (shown as follows) are intended for advanced troubleshooting
and aren't required during typical use.

```
C:\Program Files (x86)\Microsoft GDK\bin>XbtpLinkSvc /?
XbtpLinkSvc.exe
  Overview
    The XbtpLinkSvc executable coordinates faster transfers of data
    between the Xbox console and PC.  This includes network and Xbox
    Transfer Device (XTD) teaming, tools traffic multiplexing, and
    allowing console services to initiate a connection back to the
    PC using the XbtpLink protocol.

  Commands:
    /register         - Updates the registry to refer to the invoked
                        executable path.  This allows tools which require
                        XbtpLink functionality to launch the appropriate
                        executable.
      /f              - Forces registration of the service, even if the
                        currently registered service is newer than this
                        version.
    /unregister       - Unregisters the current executable location.
    /query            - Displays the current registration options.
    /status           - Displays current connection information.
    /log              - Display packet logging information.
      /bin:FILE       - Saves binary logging format to FILE.
      /txt:FILE       - Saves text logging format to FILE.
      /time:N         - Logs for N seconds and then exits.
      /decode:FILE    - Decodes the binary logging data in FILE.
    /routing          - Launches the registered service for routing.
    /?                - Display this help message.

  Service Options:
    /enable:service   - Default, enables the service.
    /disable:service  - Disables the service from launching.
    /enable:UDP       - (Preview using 2023.06) enables traffic sent to 10GB debug NIC on the Xbox Series X dev kit 
    /disable:UDP      - Disables the use of the UDP transport.
    /enable:XTD       - Default, enables the use of the Xbox Transfer Device.
    /disable:XTD      - Disables the use of the Xbox Transfer Device.
    /enable:timeout   - Default, enables connection ping timeout.
    /disable:timeout  - Disables connection ping timeout.
    /enable:autorun   - Configure XbtpLinkSvc.exe to launch on user login
                        by adding an auto run entry for the current user.
                        This is the recommended setting to allow Run from PC
                        connections back to the PC to be handled without
                        first manually running XbtpLinkSvc.exe /routing.
    /disable:autorun  - Removes auto run entry for XbtpLinkSvc.exe.  Not
                        recommended.

  Examples:
    XbtpLinkSvc.exe /register /f
      - Registers the executable being run as the instance to launch for
        any processes requiring XbtpLink support.  This is also the
        executable which will be automatically launched on login.  Using
        the /f option will ignore version checks.  Typically, the latest
        version of the service should run as it must be backwards
        compatible with previously shipped versions.

    XbtpLinkSvc.exe /unregister
      - Unregisters the currently registered executable location.

    XbtpLinkSvc.exe /query
      - Prints information about the service, including changes to default
        options, the currently registered executable location, and the
        version of both the current executable and the currently registered
        executable.  Also displays the text "SuggestUpdate=TRUE" or
        "SuggestUpdate=FALSE" to help automated scripts determine if a
        new version should be registered.

    XbtpLinkSvc.exe /routing
      - Launches the registered executable to provide transport
        functionality.  This option is useful to start the process
        and configure firewall rules.

    XbtpLinkSvc.exe /status
      - Provides information about current and past sessions between
        the console and PC.

    XbtpLinkSvc.exe /disable:XTD
      - Disables Xbox Transfer Device (XTD) support.  If poor performance
        occurs using the XTD, this option can disable support without
        requiring the XTD be physically unplugged from the PC.

C:\Program Files (x86)\Microsoft GDK\bin>XbtpLinkSvc.exe /query
RegisteredPath=C:\Program Files (x86)\Microsoft GDK\bin\XbtpLinkSvc.exe
RegisteredVersion=1858.19041.0.10
CurrentPath=C:\Program Files (x86)\Microsoft GDK\bin\XbtpLinkSvc.exe
CurrentVersion=1858.19041.0.10
SuggestUpdate=FALSE
```

<a id="RfPC-DataCache"></a>

#### Run from PC data caching on the Xbox Series X Dev Kit

As of the June 2020 GDK & recovery, Run from PC now supports caching files in a dedicated cache on the console after the first time they are opened when running on Xbox Series X Dev Kits. This allows for less data needing to be streamed over the network run-to-run and reduces the CPU cost on files that are cached. Additionally, the read speed from the cache on the NVMe will be faster than over the network. This feature was built to provide optimizations to Run from PC performance to improve run-to-run efficiency on Xbox Series X Dev Kit and should result in faster load times run-to-run.

Data caching support for Run from PC must be enabled for titles leveraging the [DirectStorage](../gdk-dev\console-dev\overviews\file-system/storage.md) APIs on Xbox Series X Dev Kits. No unique configuration is needed out of the box and the cache is designed to work with DirectStorage to optimize reads for this deployment type.

Our current implementation of data caching is *Cache On Open*, where an entire file is cached as soon as the file handle is opened on it. This may increase the initial time to cache a file based on if the file is large in size. As such, **this feature is currently off by default and requires developers to opt-in** to avoid impacting titles with large multi-GB files where only a small amount of data is being read. To utilize this feature, see the below steps on enabling it.

We are working on optimizations in a future release to enable a more targeted caching based on data at read time and to only cache what is requested directly. *Cache On Open* will be supported in the future alongside this other mechanism to allow for flexibility between a more upfront cost of caching files on initial open (but with a more clear performance footprint) vs. optimizing iteration speed when caching (with a more variable performance footprint).

> [!NOTE]
> Data caching leverages the built-in NVMe drive for storage on the Xbox Series X Dev Kit to provide caching with the optimal I/O performance. As such, this feature is only supported on Xbox Series X Dev Kits and is disabled on Xbox One family devices. On Xbox Series X Dev Kits, Data caching is only supported when running in the 'Iteration Mode' console mode as it requires reserved tools memory that we remove to best simulate console types when using other console modes.

#### Enabling and managing the data cache

The Data cache for Run from PC exists in the D:\ drive on the console and is stored in a folder named .xrfscache. It can be inspected by using [xbdir](../tools\tools-console\commandlinetools/xbdir.md) to see the contents and is designed to mirror the folder structure on the development PC. We designed the Data cache to be seamless and not something we expect developers to manage directly. There are a few exceptions around this, of which we have provided commands to help in these scenarios.

* Enabling Run from PC data caching: Data caching on Xbox Series X Dev Kit is off by default. If your title does not have large multi-GB files we recommend enabling this feature as it will improve run-to-run iteration speed of your title. If your title leverages [DirectStorage](../gdk-dev\console-dev\overviews\file-system/storage.md) it must be enabled. This setting can be changed by using the [xbconfig](../tools\tools-console\commandlinetools/xbconfig.md) storage setting EnableRunFromPcDataCache or configuring it in the [Xbox Manager](../tools\tools-console\xbom/manager-tool-console-settings.md) Storage Settings section. Changing this setting will require a console reboot to properly enable data caching.
* Setting the cache size: The cache size currently defaults to 100 GB at maximum. The maximum cache size an be shrunk and expanded as needed (minimum cache size is 1 GB and maximum cache size is 800 GB). This enables flexibility of how much of the development drive storage will be taken up by the cache. Based on the size set, Data caching will remove older cached files to free up space to cache incoming files. This setting can be changed by using the [xbconfig](../tools\tools-console\commandlinetools/xbconfig.md) storage setting EnableRunFromPcDataCache or configuring it in the [Xbox Manager](../tools\tools-console\xbom/manager-tool-console-settings.md) Storage Settings section. Changing this setting will require a console reboot to properly set the cache database limit.
* Clearing the cache: In some cases, the cache may include cached files from a previous build or title that no longer need to be present and are taking up space on the development drive. Using [xbcleanup /CR](../tools\tools-console\commandlinetools/xbcleanup.md) will reset the cache.

The options for setting the cache size and enabling the cache can be found in the Xbox Manager Storage Settings section as seen below:

![Data caching settings in Xbox Manager](RfPC_DataCache.png)

> [!NOTE]
> The .xrfscache folder in D:\ can only be deleted if caching is disabled. As such, it is strongly recommended to use the xbcleanup /CR command to reset the cache instead.

<a id="RfPC-PFSDataCache"></a>

#### Priority File Set control for Run from PC data caching

As of the March 2022 Microsoft Game Development Kit (GDK), Priority File Set for Run from PC allows for improved control of what files are pre-cached when using data caching. Run from PC deployment data caching pulls files across the network as they are needed and writes them to local disk to support DirectStorage IO. Since network IO is slower than Xbox Series X NVMe IO speeds, Run-from-PC deployment can cause performance degradation at runtime where file transfers from PC to console causes additional CPU, disk, and network load. 

Run from PC Priority File Set allows you to use rules to specify a subset of games files to cache locally before game launch. Priority File Set is essentially push deployment for a subset of files, but RfPC streams in the rest of the files from PC as needed during runtime. You can use it to pre-cache files that a game is sure to use that would otherwise cause hitches while the game waits for the file to be transferred to the console. Core content and libraries could benefit from pre-caching. Priority File could be beneficial in using Run-from-PC deployment in console lab scenarios where you could precache heavily accessed files beforehand so multiple consoles using RfPC don't saturate a single PC's hard drive where the game files are stored. Priority File Set is only supported on Xbox Series consoles devkits. 

##### Verify Data Caching is enabled for Run from PC to use Priority File Set

Priority File Set requires data caching to work properly. Before using Priority File Set for Run from PC, ensure that data caching is enabled on your console.

* Verify you can connect to your default console by running `xbconnect` in the Microsoft Game Development Kit (GDK) Command Prompt. 
* Run `xbconfig EnableRunFromPcDataCache` in the Microsoft Game Development Kit (GDK) Command Prompt to see if caching is enabled.
* If it is not enblaed, enable it by running `xbconfig EnableRunFromPcDataCache=true`. This change will require the console to be rebooted. 

##### How to use Priority File Set with Run from PC

Create a file named `xbox_pfs0.*.json` alongside your executable in your game root. This should be including in your loose build files you are attempting to stream with Run from PC deployment. The wildcard "*" in the expression can be replaced by zero or greater number of characters of any kind. 

Multiple JSON rule files can be evaluated as long as they have `xbox_pfs<number>.` prefix. The `<number>` is a number than determines the rule ordering, and when rules conflict, then only the earlier rule is evaluated. You can specify the order the rule files are evaluate by using the prefixes `xbox_pfs0.*.json`, `xbox_pfs1.*.json`, `xbox_pfs2.*.json`, and so on. Using multiple rule files has effectively the same outcome as combining all the rules in one big rule file.  

> [!NOTE]
> You don't have to have consecutive numbers for the `<number>` part of `xbox_pfs<number>.` prefix. Any JSON file with that prefix in the package directory will be evaluated as a rule file.

Create JSON rules that select what directories or filenames you want included. All filepaths should be relative to package root. See PFS Rule File Schema section below to see how to structure a rule file. Here's an example rule file. 

```json
{ 
"RuleList" : [  
     {"Include" :  ".\\Textures\\MegaTexture1.png"}  
     {"Include" :  ".\\Data\\WeaponStats", "IncludeFile" : "*.csv"}, 
     {"Include " :  ".\\3DAssets", "IncludeFile" : "*.fbx|*stl |*.exr", "ExcludeFile" : "test_art.*"}, 
     {"Exclude" :  ".\\Textures\\RarelyUsedTextures"} 
], 
"Version" : "1.0"} 
```
 
##### Using Priority File Set from the Command Line

* Launch a Microsoft Game Development Kit (GDK) Command Prompt on your local PC.
* Run `xbapp registernetworkshare <path to game root>`.
* Upon successfully reading the JSON file, you will see message saying rules are evaluated.

##### Using Priority File Set from Visual Studio 

As long as your .json files are in the loose output directory, the rules in your `xbox_pfs.*.json` files will automatically be evaluated and the appropriate files will be precached before the game launches.

To see pre-caching progress messages, open the Game Diagnostic Log feed within the Xbox System Monitor extension (Extensions-> Xbox-> Xbox System Monitor in Visual Studio).

##### Disabling Priority File Set pre-caching 

To disable Priority File set, move your JSON rule files outside of the game package directory. Alternatively, you could rename all rule filenames so they no longer match the expression `xbox_pfs<number>.*.json`. 

##### Priority File Set Rules Schema

Use the Priority File Set rule file to specify which files you want precache on the console. The rule file is JSON format and contains a list of rule definition objects. These rules determine which files will be added to the cache list. Below is an example mapping file.

```json
{ 
"RuleList" : [  
    {"Include" :  ".\\Fonts" , "ExcludeFile" : "*.txt", "IncludeFile" : "*.ttf"}, 
    {"Include" :  ".\\Audio\\SFX"}, 
    {"Include " :  ".\\Assets", "IncludeFile" : "*.jpg|*mp3|*.wav|*.mod", "ExcludeFile" : "dev_art.*"}, 
    {"Exclude" :  ".\\Assets\\UnusedLargeTexture.png"} 
], 
"Version" : "1.0"} 
```

The topmost element must be an object with a list named "RuleList" and a string named "Version". Each rule must have an "Include" string or "Exclude" string at minimum. "IncludeFile" and "ExcludeFile" are name filter rules that can only be added to rules that use "Include". Here's a description of each rule field name:  

| Field Name | Value Type |
| ---------- | ---------- |
| Include  | A game-directory-based relative path to a file or directory. If the path is to a file, it will be included in the cache list. If the path is to a directory, every file and directory under that directory will be recursively added to cache list, unless "Exclude", "IncludeFile", or "ExcludeFile" filter out files. |
| Exclude | A game-directory-based relative path to a file or directory. "Exclude" prevents files from being added to cache list by "Include". If the path is to a directory, every file and directory under that directory will be recursively removed from cache list. Use "Exclude" to if you don't want certain subdirectories precached when a "Include" rule applies to the parent directory. |
| IncludeFile | A regex expression string. Any filename that doesn't match the regex expression will be excluded. This does not filter directories by name, only files. Multiple expression can be used by using the `|` delimiter. A file is filtered if its filename doesn't match any of the regex expressions. |
| ExcludeFile | A regex expression string. Any filename that matches the regex expression will be include. This does not filter directories by name, only files. Multiple expression can be used by using the `|` delimiter. A file is filtered if its filename matches any of the regex expressions. |

Rule object requirements are as follows:

* Rule object must contain a string named either "Include" or "Exclude".  
* The "Include" or "Exclude" string must be a relative filepath based on the game's root directory.
* The "Include" or "Exclude" filepath string must point to a file that exists.
* To have valid format JSON, the "Include" or "Exclude" filepath string must use proper JSON string escaping when necessary, such as with backslash(`\`).

There are some edge cases to the rule set. They are:

* Both "Include" and "Exclude" rules exists for the same path. The result is "Exclude" wins out. The file path will not be pre-cached.
* A file name matches both a rule's "IncludeFile" and "ExcludeFile" regex. The result is the same as only "IncludeFile" is specified, except any path matching both "IncludeFile" and "ExcludeFile" will be excluded. In other words, "IncludeFile" is evaluated first, and "ExcludeFile" is evaluated only on filenames that matched the "IncludeFile".
* Two "Include" rules for the same directory but with different "ExcludeFile" attributes.  Only the first "Include" rule take effect for a directory. All subsequent "Include" rules won't be evaluated.
* "Include" rule for parent directory and "Include" rule for child of parent directory. Each rules have different "ExcludeFile" attributes.
  - If rule for parent directory is listed first and the rule for the child directory is listed second, the "ExcludeFile" expression will filter files in child directory because "Include" and "Exclude" rules are applied recursively to children. All descendants of parent directory will not have any other "Include" rules applied, so the second rule specifically for the child directory will not be evaluated.
  - If rule for child directory is listed first and rule for parent directory is listed second, the first rule will be evaluated normally and the child directory will be excluded from any other rules. The second rule for the parent directory will apply to all its descendants except the child directory that the first rule effected.

##### Auto-generation of Priority File Set Rules  

As an alternative to hand editing the rule file, you can [generate a Priority File Set rule](xbapp.md#xbapp_generatePFS) file based on which files your game accesses on launch. A studio could use this to easily create a default PFS file that aligns to a common gameplay scenario, such as launch to the main menu, then share that with all other developers. Generating a Priority File Set file is done first by launching your Run-from-PC deployed game with ["FT"](../tools\tools-console\commandlinetools/xbapp.md) to trigger logging every file your game accesses. You can then automatically generate a rule file that when used will pre-cache all the files recorded whenever you register your game again with Run-from-PC. You can generate a Priority File Set file automatically by doing the following:

* Register your game for Run-from-PC using `xbapp registernetworkshare <PathToFolder>`.
* Launch your game with /FT flag `xbapp launch /FT <GameAUMID>`. This will start logging every file your game accesses while it is running. 
* Terminate your game with `xbapp terminate` once you believe your game has accessed every file you would like to have pre-cached. 
  - A CSV file of all the filepaths your game accessed will be saved in the System OS at `xD:/FileOpenTrack.csv`. You won't need to touch this file normally.
  - Launching another game with "/FT" flag will overwrite any existing access data in "xD:/FileOpenTrack.csv".
* Run `xbapp generatePFS <GamePackagePath>`.
  -  The Game Folder must be the same game folder most recently launched with `xbapp launch /FT <GameAUMID>`.
* The command will place generated a JSON rule file named `xbox_pfs0.generated.json` and save it to your game root directory on your PC.
  - If you already have a PFS JSON rule file with `xbox_pfs0` prefix, you may want to rename your generated rule files to `xbox_pfs1.generated.json` or some other `xbox_pfs<number>.` prefix in order to use multiple rule files the next time you run `xbapp registernetworkshare`. 

##### Network Hardware and Usage Consideration for Priority File Set

When using Run-from-PC deployment and Priority File Set, it is important to note that file reads can be negatively affected by the quality of the network hardware (such as routers, switches, NIC, and cabling), and also by network latency, traffic, and hops. For best results, you should Run-from-PC deployment with your dev PC and dev kit on the same gigabit Ethernet switch, preferably using Category 6 cables. You should also avoid performing large-scale network copies (such as using a multithreaded robocopy.exe) and heavy compiles on the dev PC during game testing. 

#### Data caching performance

As with Run from PC deployment in general, this deployment method is primarily recommended for titles prioritizing iteration speed over consistent performance. Our *Cache On Open* model will allow for predictable performance on subsequent runs where no files have been changed as the files will be read directly from the cache on the NVMe vs. streamed over the network. Caching performance cost in this model is relative to the size of files being cached so the upfront cost of caching a larger file might have a more noticeable impact on the first launch load times.

Data caching, and it's performance characteristics, should be the same between Run from PC using local network shares & Run from PC over SMB.

> [!NOTE]
> Optimizations have been made to Run from PC deployment when using data caching on Xbox Series X Dev Kits. Using a scatter/gather IO pattern to limit the number of NVMe writes for large files and using unbuffered IO to reduce CPU overhead associated with the cache has improved caching performance to be within 5% of xbcp performance. These optimizations will reduce the cost of the initial file open when using data caching, where subsequent file opens will have similar performance overhead to push deployment.

#### Using legacy (SMB share-based) Run from PC

We are continuing to support the "legacy" Run from PC via SMB share, for backward compatibility for your tools/scripts and for use against shares hosted on machines that don't have the GDK installed (for example, build shares and network SAN). To use it, simply pass a network path instead of a local path to the tools or command line. They will automatically fall back to the pre-1804, credential-based Run from PC implementation. 

For reference, we've included the documentation for legacy Run from PC.
   
   1. Choose an account to be used to ACL the network share by creating a low-privilege, non-interactive local account on the PC that you intend to host the title share (that is, your development PC). Alternatively, you can use an existing low-privilege shared service account that might be appropriate for this purpose. You can create a user from the command line by using the following steps.<br/>  
      1. Create the user with the `net user` command.   
         ```
         net user xbuser * /ADD /ACTIVE:YES /COMMENT:"Xbox One deployment share account" /EXPIRES:NEVER /PASSWORDCHG:NO /LOGONPASSWORDCHG:NO  
         ```
         A prompt appears to enter the password. After entering the password, the user *&lt;MachineName>\xbuser* will be created.<br/>For example:<br/>  
         ```
         C:\Windows\system32>net user xbuser * /ADD /ACTIVE:YES /COMMENT:"Xbox One deployment share account" /EXPIRES:NEVER /PASSWORDCHG:NO /LOGONPASSWORDCHG:NO
         Type a password for the user.
         Retype the password to confirm it.
         The command was completed successfully.  
         ```
           
      1. Optionally, remove the created user from any password expiration policy.   
         1. Run `net user xbuser` to show the information for the newly created user. If your organization enforces password expiration, it's likely that you'll see a password expiration date on the output.  
         1. Run `lusrmgr.msc` from the same command prompt.  
         1. In the window that appears, right-click **Users** > **xbuser**. 
         1. Select **Properties**.  
         1. Select the **Password never expires** check box.  
         
           
      
      You can create a share by running the following command from the administrator command prompt.<br/>  
      ```
      net share XB1RunFromPC=<SharePath> /GRANT:xbuser,READ /UNLIMITED /REMARK:"Xbox One Run from PC share"  
      ```
      For example:<br/>  
      ```
      C:\xb1share>net share XB1RunFromPC=c:\xb1share /GRANT:xbuser,READ /UNLIMITED /REMARK:"Xbox One Run from PC share"
      XB1RunFromPC was shared successfully.  
      ```
      This creates the share *\\&lt;MachineName>\XB1RunFromPC*. This share is only accessible to *&lt;MachineName>\xbuser*. <br/>To grant additional users permission, the `/GRANT` switch can be specified multiple times when creating the share. For example:<br/>  
      ```
      net share XB1RunFromPC=c:\xb1share /GRANT:xbuser,READ /GRANT:domain\username,READ /UNLIMITED /REMARK:"Xbox One Run from PC share"  
      ```
        
   1. Add network credentials by using the following steps.   
      1. Start the Developer Home on the console (Dev Home) application.  
      1. Select **Menu**.  
      1. Select **Manage network credentials**.  
      1. Enter the network path to your share, the username, and the password to access the share.   
      
        
   1. Register a network share by using one of the following methods.   
      *  From **Quick actions** in Dev Home, select **Register a game from a shared network location** and follow the prompts to register the title. For more information, see [Developer Home on the Console (Dev Home)](../tools\tools-console\devhome/devhome.md).<br/>
      * From the **Home** tab, network credentials can be managed in [Xbox Device Portal (Windows Device Portal on Xbox)](../tools\tools-console\wdp/wdp.md), shown as follows.<br/>
      ![Screenshot of Edit network credentials](pcdeployment_edit_network_credentials.png)
      <br/>
      ![Screenshot of Manage network credentials on the Home tab](pcdeployment_manage_network_credentials.png)
      <br/>  
      *  From the GDK command prompt on your development PC, use the following command:   
         ```
         Xbapp registernetworkshare <sharename>  
         ```
         For example:<br/>  
         ```
         C:\Program Files (x86)\Microsoft GDK\bin>xbapp registernetworkshare \\DESKTOP-4I85IL3\XB1RunFromPC xbuser XXXXXXXX  
         ```
           
      
        
      > [!NOTE] 
      > When registering a game, you're providing the path to the folder that contains the *MicrosoftGame.config* file that's associated with the game you want to register. The *MicrosoftGame.config* file can be in a subfolder of the share you created in step 1. This allows you to register multiple games (or multiple versions of the same game) in multiple subfolders of that share by repeating this step and specifying a path to a different *MicrosoftGame.config* each time.  

      > [!NOTE] 
      > If you're using `xbStress` to simulate a broken network connection while using Run-from-PC deployment, you must use the IP address of your development PC instead of the host name when registering your network share and your username. For example, *\\\192.168.1.100\GameShare* and *\\\192.168.1.100\xboxshareuser*.  
   1. You should then see a tile for the app appear on the console as usual, and the title is listed in the Xbox Manager "installed applications" list. You can launch the title immediately.  
   
  
Because of the ability to connect multiple consoles to the same share, among other reasons, we enforce the G:\ drive presented to the title as read-only to prevent write collisions and other unpredictable behavior. This means that your title should behave in the same way as retail, and any logs should be written to the console scratch drives. If there are scenarios that are blocked by this behavior, provide feedback via your developer account manager (DAM) as usual.  
   
  
If you're using Visual Studio to make your changes, set the **Deploy method** property to **Run from PC (Register network share)** on the **Xbox Deploy** property page of your Xbox project. Provide the network share path, optional values for network share username, and password as appropriate in the **Xbox Deploy** property page, shown as follows.  

 ![Screenshot of the property page for Deploy](property_page_deploy_rfpc.png)  


#### Support for symbolic links
   
  
To allow use of remote resources and other files by titles deployed via Run-from-PC deployment, we've added the ability for it to traverse symbolic links.   
   
  
Creating the appropriate link type to allow remote traversal by the console is essential. For content that is locally available on the same PC as the link, a junction from the title folder to the content folder that you want to include should be created as follows.  
   
```
mklink /J mydata_junction c:\gamedata\data  
```
   
  
This allows mapping of different local folders.
   
  
For content that's stored on a different server than the game share (for example, a remote file server, build PC, or resource server), a symbolic link should be used, shown as follows.  
   
```
mklink /D remote_data \\resourceserver\remoteresourcecache  
```

To enable this traversal, you must add additional credentials to the console, via the ability of the [Developer Home on the Console (Dev Home)](../tools\tools-console\devhome/devhome.md) application to edit credentials on the console as previously described, for each additional network location. For more information, see [Developer Home on the Console (Dev Home)](../tools\tools-console\devhome/devhome.md).

### Using Streaming Install to install your title

We recommend Streaming Install for developers who want to accurately test performance and the full Xbox feature set of their title that's running on an Xbox dev kit. This method is used when a developer starts to generate their title's package (.xvc) when finalizing their Xbox product. 

Starting with the October 2022 GDK, you can now install multiple packaged builds that share an identity by using the /PackageAlias flag on xbapp install. This is useful when you want to have the same packlage installed with different instrumentation levels or you want to compare a previous build of the game without deleting the existing installed package.

For more information about creating and testing your title's package, see [Overview of packaging](../features\common\packaging\overviews/packaging.md).

> [!NOTE]
> As of the August 2020 GDK, support has been added to iterate on a packaged build alongside a loose-file build of the same identity without data loss. The package build will now unreigster and be listed as an 'Unregisterd Install' if a loose-file build is deployed and registered. Simply re-launch the 'Unregistered Install' to re-register and launch the packaged build of your title.

<a id="Deploy-Tools"></a>

[Return to the top of this topic.](../tools\tools-console\visualstudio/deployment-errors.md)

## Tools to support deploying and launching your title

This section describes how to deploy and launch your title by using the various GDK tools.

### Deploying and launching your title with Xbox Manager

[Xbox Manager](../tools\tools-console\xbom/xbom.md) is a GUI tool that provides functionality to manage your dev kit and title&mdash;including deploying and launching your title.

Xbox Manager provides several ways to deploy to your dev kit. They are described in the following section.

#### Deploying with Xbox Manager: Default Deploy

The Default Deploy option is intended to allow for providing a path and selecting Enter to quickly execute a deploy. The tool allows you to set your preferred deployment method and supports browsing for a file (such as an .exe directly or a package .xvc) or a folder (such as a loose-file folder to push deploy). After setting your preferred deployment method and providing the path, simply select Enter in the field to deploy your title. The preferences and path provided are saved, even when the tool is closed and reopened, to help reduce the complexity of deploying your title.

The Default Deploy field is present at the top of the Games & Apps list in the Home tab in Xbox Manager, shown as follows.

![Screenshot of Default Deploy field](MyGame_InstantDeploy_Select.png)

To configure your preferred deployment method, select the gear icon in the Default Deploy area. It opens the following settings to choose between deployment types and destination deployment drives, shown as follows.

![Screenshot of Default Deploy Options](MyGame_InstantDeploy_Options.png)

When configuration has been completed, simply select Enter in the Default Deploy field. The title will start to deploy to your dev kit, shown as follows.

![Screenshot of Default Deploy Installation](MyGame_InstantDeploy_Install.png)


#### Deploying with Xbox Manager: Deploy/Install Application wizard

The Deploy/Install Application wizard allows for more control over the deployment actions taken than the Default Deploy option. It opens a new dialogue box and allows for more options to be configured per deployment type. This is also the primary method to access advanced Streaming Install options within Xbox Manager.

The Deploy/Install Application wizard is at the top of Xbox Manager in the quick actions list, shown as follows.

![Screenshot of Deploy/Install wizard selection](MyGame_Wizard_Open.png)

The Deploy/Install Application wizard can also be accessed by right-clicking a console in the console list and selecting Deploy or Install Application, shown as follows.

![Screenshot of Deploy/Install wizard select from the console list](MyGame_Wizard_Open_2.png)

After providing the path to your title's executable, folder, or package, we will recommend a deployment option. You're able to, with loose file builds, override that option and choose between Push or Run-from-PC deployment.

An example of the Deploy/Install Application wizard selecting Push deployment with a loose file build provided is shown as follows. The destination deployment drive and deployment folder can be configured ahead of deployment.

![Screenshot of Deploy/Install wizard Push deployment](MyGame_Wizard_Push.png)

An example of the Deploy/Install Application wizard selecting Run-from-PC deployment with an executable provided from the PC is shown as follows.

![Screenshot of Deploy/Install wizard Run From PC](MyGame_Wizard_RfPC.png)

An example of the Deploy/Install Application Wizard selecting Streaming Install with a packaged title (.xvc) is shown as follows.

![Screenshot of Deploy/Install wizard Streaming Install](MyGame_Wizard_Install.png)

Streaming Install has a larger set of advanced options that can be configured in the Advanced options menu, shown as follows.

![Screenshot of Deploy/Install wizard Streaming Install options](MyGame_Wizard_Install_Options.png)


#### Deploying with Xbox Manager: drag deploy

In addition to the Default Deploy and Deploy/Install Application wizard, Xbox Manager also allows you to drag a loose-file build or packaged title (.xvc) onto any console in the consoles list in Xbox Manager to do a deploy. This doesn't provide any options and will do a default Push deployment and default Streaming Install, based on the files provided.

An example of where to drag your title to install via this method is shown as follows.

![Screenshot of drag deploy](MyGame_DragAndDrop.png)


#### Deploying with Xbox Manager: Folder Explorer

The last method of deploying files to your dev kit from Xbox Manager is through the file explorer directly (as a Push deployment). This can be accessed by right-clicking  a console in the console list and selecting **Browse Console Files**.

![Screenshot of Browse Console Files](MyGame_FileBrowse.png)

When browsing the console files, navigate to the *SystemScratch\Drives* folder, which lists all the available drive options. For more information about development drives, see [Developer storage with the Microsoft Game Development Kit](../../overviews/file-system/storage.md).

An example of a title copied to the internal retail drive of an Xbox One&nbsp;X is shown as follows.

![Screenshot of an example of a title copied to the internal retail drive of an Xbox One&nbsp;X](MyGame_FileBrowse_Copy.png)

An example of a title copied to the internal development drive of an Xbox One&nbsp;X is shown as follows.

![Screenshot of a title copied to the internal development drive of an Xbox One&nbsp;X](MyGame_FileBrowse_Copy_Dev.png)

After the files are copied to the dev kit, they appear as an Unregistered Folder type until the title is [registered](../../overviews/title-registration-console.md) or launched.


#### Launching with Xbox Manager

To launch your title with Xbox Manager, navigate to the **Home** tab and browse the **Games & Apps** list for your title. There's a button to select in the **Actions** column that enumerates a list of actions. Select the **Launch** action to launch your title.

![Screenshot of launching your title](MyGame_Launch.png)

In addition to launching your title, the Game pane also includes options to Launch as a URI, capture debug output, and provide launch parameters.


#### Deployment types in the Games & Apps list

In the Games & Apps list, your title is listed so that you can inspect it and run actions against it (such as launch or uninstall). There are icons and Deployment Type fields that differentiate if your title is deployed from a Push deployment, Run from PC, or Streaming Install.

As noted in the previous Deployment types section, the terminology used for describing how the title was deployed is different from the deployment methods. The deployment types that are presented in Xbox Manager are Folder, Install, Network, Unregistered Folder, and Unregistered Network.

Following is an example of a Folder Deployment Type. Observe the unique deployment icon under the title name and the Deployment Type being set to Folder. The network path points to a drive on the dev kit where the files have been deployed.

![Screenshot of a Folder Deployment Type](MyGame_Folder.png)

Following is an example of an Install Deployment Type. Observe the unique deployment icon under the title name and the Deployment Type being set to Install. The network path isn't present and is instead replaced by a Deployment Drive, indicating which drive the package was installed on.

![Screenshot of an Install Deployment Type](MyGame_Install.png)

Following is an example of a Network Deployment Type. Observe the unique deployment icon under the title name and the Deployment Type being set to Network. The network path is now pointing to a network share on the development PC where the files are streaming from.

![Screenshot of a Network Deployment Type, deployment type set to Network](MyGame_Network.png)

Following is an example of an Unregistered Folder Deployment Type. Observe the unique deployment icon under the title name and the Deployment Type being set to Unregistered Folder. The network path points to a drive on the dev kit where the files have been deployed. With Unregistered Folder, the title shows a default icon that shows the lack of identity.

![Screenshot of Unregistered Folder Deployment Type, deployment type set to Unregistered Folder](MyGame_Folder_Unregistered.png)

Following is an example of an Unregistered Network Deployment Type. Observe the unique deployment icon under the title name and the Deployment Type being set to Unregistered Network. The network path is now pointing to a network share on the development PC where the files are streaming from. With Unregistered Network, the title notes No Identity Available under the title name.

![Screenshot of another Unregistered Folder Deployment Type, deployment type set to Unregistered Network](MyGame_Network_Unregistered.png)


### Deploying and launching your title with the command prompt

Using the GDK command prompt allows for access to command-line tools that can aid in deploying and launching your title. Following are the mechanisms for deploying your title via command-line tools.

* `xbapp deploy`: Used to deploy a loose-file build to a folder on the dev kit.
* `xbapp registernetworkshare`: Used to establish a network share on the development PC or UNC path, which is used to stream the title to your dev kit via Run-from-PC deployment.
* `xbapp launch`: Used to directly launch a title. It can target an executable on your development PC to launch a Run-from-PC deployment or it can target an executable/Application User Model ID (AUMID) on your dev kit to launch a previously deployed folder or package build.
* `xbapp install`: Used to install packages on your dev kit via Streaming Install. Starting with the October 2022 GDK, you can install multiple packages that share an identity using the /PackageAlias flag.
* `xbcp`: Can be used to copy files directly to your development drive. After the files have been copied, they need to be launched or registered to establish identity.
* `xbCopy`: Can be used to differentially (support for regular expressions etc) copy files directly to your development drive. After the files have been copied, they need to be launched or registered to establish identity.


For more information about `xbapp` commands, see [Application Management (xbapp.exe)](../tools\tools-console\commandlinetools/xbapp.md). For more information about `xbcp`, see [File copy (xbcp.exe)](../tools\tools-console\commandlinetools/xbcp.md). For more information about `xbCopy`, see [xbCopy (xbCopy.exe)](../tools\tools-console\commandlinetools/xbcopy.md). 


#### Example deployment and launch scenarios by using xbapp

When using [xbapp deploy](xbapp.md#xbapp_deploy), [xbapp launch](xbapp.md#xbapp_launch) and [xbapp install](xbapp.md#xbapp_install) to iterate on your title via the command prompt, there are many ways to provide inputs based on your title. The following section has examples of each scenario.

**Examples for xbapp deploy**

* `xbapp deploy E:\Games\MyGame` deploys the contents of the *MyGame* folder on the development PC as a folder deploy to the Xbox dev kit in a folder named *MyDeploy_zjr0dfhgjwvde* (the content after the underscore is the publisher hash information) by using the default location of *xD:\Titles* on the dev kit.
* `xbapp deploy /F:MyGame2 E:\Games\MyGame` deploys the contents of the *MyGame* folder on the development PC as a folder deploy to the Xbox dev kit, in a folder named *MyDeploy2* (specified by the `/F` flag) in the *xD:\Titles* location on the dev kit. When overriding a folder name, it doesn't append a publisher hash.
* `xbapp deploy /Drive:Retail E:\Games\MyGame` deploys the contents of the MyGame folder on the development PC as a folder deploy to the Xbox dev kit on the Retail drive (*SystemScratch\Drives\Retail*).

**Examples for xbapp launch**

* `xbapp launch xD:\Titles\MyGame_zjr0dfhgjwvde\MyGame.exe` launches the previous folder-deployed title in the default deployment directory.
* `xbapp launch xD:\Titles\MyGame2\MyGame.exe` launches the previous folder-deployed title that used the folder override flag on deployment (`/F`).
* `xbapp launch E:\Games\MyGame\MyGame.exe` registers a network share for *E:\Games\MyGame* and launches *MyGame.exe* as a Run-from-PC deployment. Specifying a folder fails as `xbapp` launch requires an executable directly when launching a title on the development PC.
* `xbapp launch MyGame!Game` uses a title AUMID to launch the title (`PackageFamilyName!appId`). A title can have multiple AUMDIs, depending on if it has multiple executables. To see a full list of AUMIDs for your deployed title, run `xbapp list`.

**Examples for xbapp registernetworkshare**

* `xbapp registernetworkshare E:\Games\MyGame` registers a network share of the provided folder and executables within the network share to be launched.
* `xbapp registernetworkshare \\Network\MyGame` registers a network share from the provided network share. This share might require credentials to access. For more information, see the Using Run from PC to deploy your title section eariler in this topic.
* `xbapp registernetworkshare xbtp:\\remotepc.domain.com\E:\Games\MyGame` registers a network share from the provided fully qualified domain name of the remote PC.

**Examples for xbapp install**

* `xbapp install E:\Games\MyGame_Pkg\MyGame_1.0.0.0_neutral__zjr0dfhgjwvde_x.xvc` installs the full .xvc package of your title to the dev kit.
* `xbapp install /l E:\Games\MyGame_Pkg\MyGame_1.0.0.0_neutral__zjr0dfhgjwvde_x.xvc` installs the launch chunk only of the .xvc package of your title to the dev kit.
* `xbapp install /PackageAlias:myalias E:\Games\MyGame_Pkg\MyGame_1.0.0.0_neutral__zjr0dfhgjwvde_x.xvc` installs the game using "myalias" as a identifier. This is useful when you want to install multiple versions of the package that share an identity (e.g. yesterday's build)

For more details about `xbapp` commands, see [Application Management (xbapp.exe)](../tools\tools-console\commandlinetools/xbapp.md). To see a list of examples for other `xbapp` commands, run `xbapp help examples` from the command prompt.

#### Launching a title with execution deferred

Using [xbapp launch](xbapp.md#xbapp_launch), specifying `/deferExecution`, launches the title with execution deferred.  When a title is launched in this way, the process is created but the main thread is created in a suspended state. Launching a title with deferred execution is used to profile a title's startup and initialization code by using [PIX](../tools\tools-console\pix/pix-capture-from-launch.md) or [xbPerf](../tools\tools-console\commandlinetools/xbperf.md), or to debug functions that are run early in the startup phase, such as `WinMain`. Use the [xbapp continueexecution](../tools\tools-console\commandlinetools/xbapp.md) verb to continue the execution of a title that has been launched with `/deferExecution`.

### Deploying and launching your title with Visual Studio

The GDK is integrated with Visual Studio to allow for compilation, deployment, launching, and debugging of your title. The Xbox Deploy options in your project properties allow you to configure if your project is going to deploy via Push, Run from PC, or External (deployed by using a method external to Visual Studio). In addition to Deployment type configuration, you can configure your Run from PC network credentials, Remote Directory, and whether to keep orphan files when doing a Push deployment. The decisions made in the Project Properties section defines what the default behavior of F5 is when iterating on your title in Visual Studio.

For more information, see the Deploy section in [Visual Studio properties for Xbox development](../tools\tools-console\visualstudio/durango-property-pages.md).


### Launching your title with Xbox Gaming Explorer

The [Xbox Gaming Explorer](../tools\tools-console\visualstudio/xbox-gaming-explorer.md) is a GUI extension that can be accessed within Visual Studio. It allows you to launch your title and launch under a debugger to help aid with investigating title launch issues.

In Xbox Gaming Explorer, right-click the title in the Games list. Select **Launch** to direclty launch the title or select **Debug** to launch the title with the debugger attached.

![Screenshot of Xbox Gaming Explorer](MyGame_NVSE.png)

For more information about how to use the Xbox Gaming Explorer, see [Xbox Gaming Explorer](../tools\tools-console\visualstudio/xbox-gaming-explorer.md).


### Launching your title with Dev Home

[Developer Home on the Console (Dev Home)](../tools\tools-console\devhome/devhome.md) allows you to launch your deployed title directly from your Xbox dev kit. The Games & Apps list on the Home tab functions similarly to the Games & Apps list in Xbox Manager.

When launching your title, you're presented with different options, based on the deployment type.

An example of a Folder deployment is as follows. Observe that it allows for launch and launch with parameters. The path to the title is the dev kit's internal development drive path where the loose-file build was deployed to.

![Screenshot of a folder title in Dev Home](MyGame_DevHome_Folder.png)

An example of a Network deployment is as follows. Observe that it allows for launch and launch with parameters. The path to the title is the network path on the development PC the loose-file build is streaming from.

![Screenshot of network title in Dev Home](MyGame_DevHome_Network.png)

An example of an Install deployment is as follows. Observe that it allows for launch and launch with parameters. The title information details the package AUMID.

![Screenshot of install title in Dev Home](MyGame_DevHome_Install.png)

An example of an Unregistered deployment is as follows. Observe that the only options are to launch or remove the title.

![Screenshot of unregistered title in Dev Home](MyGame_DevHome_Folder_Unregistered.png)


### Using overlay folders to augment your title's contents

[Overlay folders](../../debug/overviews/debugging-with-overlay-folders.md) can be configured with an existing deployed build to allow for overriding files from the deployed build with those in the overlay folder on the dev kit. This is most commonly used to update files in an installed package.

<a id="Deploy-Speed"></a>

[Return to the top of this topic.](../tools\tools-console\visualstudio/deployment-errors.md)

## Improving iteration speed

This section describes our recommendations for improving development iteration with the Microsoft Game Development Kit (GDK), including use of the XTD and Debug NIC for faster deployment bandwidth.

### Deploying your title with the Debug NIC

With the Xbox Series X Dev Kit, the Debug NIC now has multi-gigabit support (1 Gbps, 2.5 Gbps, 5 Gbps, and 10 Gbps), including support for 10 gigabit Ethernet (GbE). This section describes how to configure your workspace environment and validate your throughput efficiency when using the Debug NIC.

#### Prerequisites to benefit from faster Debug NIC speeds

To understand the hardware required to properly take advantage of faster deployment speeds, see the [hardware requirements](../../../get-started/overviews/set-up-dev-pc.md) for console development.

A modern CPU, a large pool of memory, and an NVMe SSD *with a heatsink* greatly help the efficiency of deployment over the Debug NIC.


#### Configuring your 10 GbE network adapter on your development PC

After installing your 10 GbE network adapter hardware into your development PC, we recommend that you enable Receive Side Scaling in the Network Adapter properties. This helps balance out the receive load across multiple CPU cores on the development PC.

To configure this, navigate to **Network Connections** and right-click **10GbE Network Adapter**. Select **Properties**, and then select the **Configure** button to update the **Network Adapter** advanced property settings.

An example of where to find the Receive Side Scaling property for an Aquantia AQtion Network Adapter we've validated internally is shown as follows.

![Screenshot of the 10 GbE Network Adapter properties](10Gbe_NetworkAdapter.png)

#### Configuring your workspace for faster deployment

After you've properly configured your 10 GbE network adapter on your development PC, you'll want to ensure that your workspace networking is properly configured to take advantage of it. Ensure the following has been done as shown in the following diagram.

* Your development computer and console are connected to the same 10 GbE switch that's on the same subnet.
* The cabling between your computer, console, and the local area network are all Category 6A Ethernet cables.

![Diagram of an example workspace configuration with 10 GbE](10Gbe_WorkspaceConfig.png)

To ensure that the 10 GbE link has been established, consult your hardware documentation to properly verify that it has been negotiated between the development PC and the switch. This should also be verified to ensure that 10 GbE link speed has been negotiated between the development console and the switch. For more information about the development console connection information, see the following table.  

![Xbox Series X&#124;S LED ports](Dante_LED_Port.png)

If you encounter issues with link speed, confirm that the cabling is Category 6A between the console, the development PC, and the switch.

The Xbox Series X Dev Kit Debug NIC supports more than just 1 Gbps and 10 Gbps network speeds. Depending on the cabling quality and length, the NIC automatically negotiates between 10 Mbps, 100 Mbps, 1 Gbps, 2.5 Gbps, 5 Gbps, and 10 Gbps. Not all network cabling environments have the cable quality and lengths that are required to support 10 Gbps. If a multi-gigabit switch is used to connect to a Xbox Series X Dev Kit console, it's likely that the console can support a connection speed greater than 1 Gbps when 10 Gbps can't be supported.

#### Testing your deployment throughput

To ensure 10 GbE throughput is working with the GDK, use `xbconnect /data` to test the tooling transfer rate between your development PC and development console (send and receive), shown as follows.

![Screenshot of testing tooling transfer rate with xbconnect /data](10Gbe_xbconnectdata.png)

The speeds seen when running `xbconnect /data` are typically faster than what you see with deployment. This is because of disc overhead when transferring files.

#### Current throughput performance

The current throughput of the 10 GbE NIC on the development console is approximately 300 MB/s when using packaged builds. As of the June 2023 GDK, enabling the new UDP protocol (XbtpLinSvc /enable:UDP) achieves similar speeds using loose file builds. Optimizations to improve throughput are planned for a future releases of the GDK.

#### Ideal transfer scenarios

When validating 10 GbE internally, we've identified that titles having a smaller number of larger files have improved throughput efficiency. This is because of the file system overhead of creating files in the file system.

<a id="Deploy-XTD"></a>

### Deploying your title with the XTD

The *Xbox Transfer Device (XTD)* is a small black box with USB 3.0 ports on either side. It's provided to help improve bandwidth between your development PC and Xbox dev kit. It dramatically increases the bandwidth that's available for Push deployment in addition to PIX analysis and capture.

#### Dev kits that support the XTD

Currently, the following dev kits support the use of the XTD to improve bandwidth during deployment:
* **Xbox One&nbsp;X dev kit:** The XTD is shipped with Xbox One&nbsp;X dev kits.
* **Xbox Series X Dev Kit:** The XTD is compatible with Xbox Series X Dev Kits. The XTD isn't bundled with the dev kit and requires a separate purchase.

An XTD can be used on either Xbox One X or Xbox Series X Dev Kits. There's no hardware difference between the XTD provided with the Xbox One&nbsp;X dev kits and what can be purchased alongside the Xbox Series X Dev Kits.

> [!NOTE]
> The XTD is also supported on Xbox One and Xbox One&nbsp;S dev kits. The performance improvements for developer iteration are less because these dev kits don't have an SSD. However, the XTD still benefits other operations, such as transferring PIX captures.

#### Setting up your XTD

To set up your XTD, use the following steps.

 1. Connect the XTD to your Xbox dev kit by using the two included USB cables.
 1. Connect both the USB "Type B" ends of the included USB cables to each side of your XTD.
 1. Connect one USB "Type A" side to your Xbox dev kit.
 1. Connect the other USB "Type A" side to your development PC.

Lights appear on your XTD to indicate the current power state.

To best take advantage of the XTD, we recommend that you have the following environment.

* Two white LEDs appear lit on your XTD. If either LED is orange or unlit, the cable on that end of the device isn't functioning correctly.
* The XTD is at least 4 inches (10 cm) from the console at all times to avoid any wireless interference.
* You have a good quality USB controller in your development PC.
* You have a fast SSD drive in your development PC.
* The Ethernet cable is plugged in to your dev kit. The XTD can't be used without an Ethernet connection.
* The XTD is plugged in to the rear USB 3.0 ports on your dev kit.
* The XTD is plugged in to a USB 3.0 port on your development PC.
* For Xbox One&nbsp;X, the development drive (NVMe SSD) is the default drive when using your XTD. This can be configured from Dev Home in the **Settings** section titled as **Developer Storage** (in addition to `xbconfig DefaultStorageDevice` and in the **Settings** section in Xbox Manager and Xbox Device Portal).

For a visual representation of setting up the XTD, see the following diagram.

![Diagram of an XTD setup](XTD_Hardware.png)

#### Troubleshooting your XTD

Check the connection speed between your development PC and your dev kit by using `xbconnect /data`, shown as follows. Run this command twice (the first time you run it, it typically reports lower speeds). XTD speed is reported as `XBTPLink`.

```code
xbconnect /data 
       
Connections at 10.124.220.17, client build 10.0.16176.1000:
  HOST: 10.0.16171.1004 (Durango Host OS) @100.134.19.176
    TCP Send Speed: 94.710   MB/s (512 KB x 512)
    TCP Recv Speed: 109.966  MB/s (512 KB x 512)
    XBTPLink Send Speed: 496.124  MB/s (512 KB x 512)
    XBTPLink Recv Speed: 182.077  MB/s (512 KB x 512)
  SYSTEM: 10.0.16171.1004 (Durango System OS) @100.134.22.119
    TCP Send Speed: 108.521  MB/s (512 KB x 512)
    TCP Recv Speed: 108.475  MB/s (512 KB x 512)
    XBTPLink Send Speed: 468.007  MB/s (512 KB x 512)
    XBTPLink Recv Speed: 212.801  MB/s (512 KB x 512)
  TITLE: Not running.
```

If you see lower than expected speeds over XBTPLink, do the following:

* Ensure that you've followed the guidance in the Setting up your XTD section earlier in this topic.
* Reset the XTD by disconnecting both cables from the XTD and plugging them back in again.
* If the problem persists, restart your Xbox dev kit and your development PC.
If the XTD is functioning correctly, both lights on the device are white, not orange or unlit.

After you've tested the speed of the USB connection and are seeing good results with `xbconnect /data`, you can test your storage speed. To do this, copy a single large file (8 GB or more) to the SSD on the development PC. To copy that file to the Xbox dev kit, use the `xbcp` command. For example, `xbcp c:\games\testfile.dat xd:`. A single large data file like this is a "best case" for XTD transfer and should provide a "high-water mark" for transfer speed. If this file transfers significantly more slowly than the `xbconnect /data` transfer rate, you should examine the storage subsystem in the development PC.

#### Using XTD to improve speed of PIX captures and analysis
You can use an XTD to significantly reduce the time it takes to capture and analyze GPU data.

If you have an XTD plugged in, PIX uses it by default. You can turn this feature on and off by using the `xbconfig PixFastTransportMode` setting, shown as follows.

```code
xbconfig PixFastTransportMode=off  
```

> [!NOTE]
> Before using an XTD, please read the Setting up your XTD section earlier in this topic.

#### Teaming the XTD with the Debug NIC

The XTD can be used in conjunction with the Debug NIC to get an additional throughput speed boost when deploying your title. If you have enabled an XTD, PIX and the deployment tools automatically share the available bandwidth of the XTD and the Ethernet port corresponding to the tools IP to provide the fastest possible iteration times.

With the Xbox Series X Dev Kit Debug NIC and the XTD plugged in, we've seen throughput maximums to the development console of 650 MB/s.

<a id="Deploy-GameCore"></a>

[Return to the top of this topic.](../tools\tools-console\visualstudio/deployment-errors.md)

## Changes to deployment with the Microsoft Game Development Kit (GDK)  
The following section describes changes to deployment with the Microsoft Game Development Kit (GDK).

### Support for Side by Side packaged builds 

Starting with the October 2022 GDK, you can now install packaged builds of the same name side by side by using the PakageAlias flag. This is useful when you want to have a debug, profile or other instrumented build on the same console and your release build or for when you want to compare a previous build to your latest build. 


### Deploying Xbox One ERA titles

ERA title deployment is still supported with the Microsoft Game Development Kit (GDK). Deploying an ERA title via Push deployment still works. It's written to a default folder name, and the content is registered.

### Changes to AUMIDs

With the Microsoft Game Development Kit (GDK), we are intentionally shifting the emphasis away from AUMIDs and toward executables. This should align with more common developer workflows. All AUMID functionality still functions (for example, launch by and query by) in addition to new functionality to work directly with executables. AUMIDs can still be specified as part of *MicrosoftGame.config* (`Id` attribute in `Executable` element), but it's now optional.

### Updates to unified scratch

For titles that are stored on Microsoft Game Development Kit (GDK) consoles, all loose content is now normalized and is stored in the unified scratch partition by default. To learn how the new unified scratch drive gives you easy access to all internal and external drives, see [Developer storage with the Microsoft Game Development Kit](../../overviews/file-system/storage.md).  

### Changes to Push deployment

In ERA, deployment had a distinction between Push deployment and Folder-based deployment. Push deployment meant that a backing virtual disk (virtual hard disk (VHD)) was created and the files were deployed into it. This limited the number of copies of a title on the dev kit. Folder-based deployment existed but wasn't fully supported in the tools. With Microsoft Game Development Kit (GDK), Push deployment is now the same thing as Folder-based deployment, allowing for more flexibility of how titles are deployed, including full support in the tools.

### Deprecation of xbdeploy and Pull deployment

Pull deployment is fully deprecated and has been removed from Microsoft Game Development Kit (GDK) tools and APIs. Because of investments in Run from PC, the deployment stack was consolidated to support Run from PC as the future mechanism of streaming files off a development PC to the dev kit. With the removal of Pull deployment, `xbdeploy` had no remaining unique functionality over `xbapp` and was also removed.

### Packaging vs. Loose File Runtime Detection

The [XPackageIsPackagedProcess](../reference\system\xpackage\functions/xpackageispackagedprocess.md) function within the XPackage API allows for runtime detection of if a title is an installed package or a loose-file deployment (True for if it has an install identity and False for if it doesn't).

<a id="Deploy-Trouble"></a>

[Return to the top of this topic.](../tools\tools-console\visualstudio/deployment-errors.md)

## Troubleshooting deployment issues

This section provides additional information about common troubleshooting tips when encountering issues with deployment.


### Troubleshooting fully qualified domain name issues

We've experienced issues where Run-from-PC deployment would fail with an `ERROR_FILE_NOT_FOUND` when setting up the network share via `xbapp registernetworkshare`. In some cases, this was caused by subnet differences that would cause the machine name to not resolve properly.

When working with machines and devices across subnets, we recommend that you use the fully qualified domain name to properly connect to the device.

An example of this would be hitting an error when attempting to set up a network share via the following:

`xbapp.exe registernetworkshare "xbtp:\\MyTestDevelopmentComp01\E:\Games\MyGame`

When providing the fully qualified domain name, it would then properly establish the network share on the development PC, shown as follows.

`xbapp.exe registernetworkshare "xbtp:\\MyTestDevelopmentComp01.microsoft.com\E:\Games\MyGame"`

### Troubleshooting host name resolution issues

If issues are seen when launching a title using Run from PC with an exit code of `0x8D160184 - E_XTFAPP_NETWORK_SHARE_NOT_FOUND - The specified folder was not found for registration.`, verify your path is valid and that your host name and fully qualified domain name usage in the path of the network share is correct.

Issues have been hit with Run-from-PC deployment when trying to resolve the domain name provided. These have become more common with the complexity of remote work. We have provided a tool called [XbUpdateHosts](../tools\tools-console\commandlinetools/xbupdatehosts.md) that will allow you to override a host/domain name with a specific IP address to work around name resolution issues.

### Troubleshooting deployment service issues

*XbtpLinkSvc.exe* is required to be running and correctly installed to ensure Run-from-PC deployment works properly. If you encounter issues with it, you should ensure that *XbtpLinkSvc.exe* is running and, if it isn't, do the following:

* `XbtpLinkSvc.exe /register /f`
* `XbtpLinkSvc.exe /routing`

The `/register` command configures the service for use. The `/routing` command launches the service.

### Troubleshooting firewall port issues

To properly use the GDK tools, it's required that a set of firewall ports be opened. If this isn't done, it causes deployment failures when attempting to use Run-from-PC deployment.

For more information about what must be configured on your development PC, see [Configuring your development network access for developing Microsoft Game Development Kit titles](../settings/configure-dev-network.md).

### Troubleshooting network share access with Run from PC

If issues are seen when the title tries to load specific files, using [xbapp verifynetworkshare](xbapp.md#xbapp_verifynetworkshare) ensures that all files that are used by the title are accessible to the console. It does link traversal to ensure symbolic links are set up with appropriate permissions for the console to access the files.

### Troubleshooting issues with remote host route disconnections when using Xbox Transfer Device

If issues are seen where a deployment or launch of a title will fail with an exit code of `0x8C110517 - E_XBTPLINK_ROUTE_DISCONNECT - Remote host route disconnected.`, verify that the [Xbox Transfer Device (XTD)](deployment.md#Deploy-XTD) is working properly by unplugging it from both the development PC and Xbox devkit. This will allow it to clear any driver state that might be causing issues.

Additionally, disabling the usage of XTD with deployment can be done by using the [Transfer Protocol Service (XbtpLinkSvc.exe)](../tools\tools-console\commandlinetools/xbtplinksvc.md) as a mitigation if access to physical hardware is not possible.

### Troubleshooting xbapp deploy issues

When using [xbapp deploy](xbapp.md#xbapp_deploy) to deploy your title to your Xbox dev kit, using the `/VM` flag runs additional validation of the manifest before deploying. This doesn't block deployment, but it displays any validation warnings in the output window. This is useful when encountering issues that aren't readily apparent when running `xbapp deploy` without additional validation enabled.

### Troubleshooting deployment issues with Visual Studio

Issues are sometimes seen when attempting to deploy a title in Visual Studio. For information about troubleshooting them, see [Visual Studio deployment errors](../tools\tools-console\visualstudio/deployment-errors.md).

### Troubleshooting deployment throughput issues

As noted in the Improved iteration speed section earlier in this topic, deployment throughput issues can be tested by using the `xbconnect /data` command to determine the throughput speed. If speeds aren't as expected, ensure that the conditions in the previous sections about hardware and networking configuration are met. Damaged Ethernet cables and faulty network switches can cause throughput issues to resonate in the depoyment workflows. We recommend that the hardware meets the requirements and is functional as part of troubleshooting issues with deployment speeds.

<a id="Deploy-PlatformIssues"></a>

### Troubleshooting deployment platform issues

Xbox Series X&#124;S builds don't work when run against an Xbox One family device. To avoid this, we've provided a set of checks to validate this scenario. When deploying via `xbapp deploy` and in Xbox Manager, you'll see a warning if the build being deployed is detected to be linked against the incorrect platform library.

We detect what Direct3D library you're linking against (*d3d12_xs.dll* for Xbox Series X&#124;S and *d3d12_x.dll* for Xbox One) and provide a warning if it's the incorrect one. The reason that this is a warning is because we're unable to know for sure if a library is being dynamically linked in versus what is just statically linked.

If you have a potentially incorrect platform linked into your title, the following warning appears.

![Screenshot of an incorrect platform warning message. Warning: It appears you are trying to deploy a Xbox Series X&#124;S build to a non-Xbox Series X&#124;S device. To avoid launch failures, make sure you have chosen the right build for this console. ](MyGame_BadPlatform.png)

For more information about supported launch scenarios between console generations, see [MicrosoftGame.config Overview](../features\common\game-config/MicrosoftGameConfig-Overview.md).

### Troubleshooting title launch issues

When investigating issues with launching your title on an Xbox, we recommend that you run [xbWatson](../tools\tools-console\xbWatson/xbwatson.md) alongside the launch of your title to get additional diagnostic information. `xbWatson` captures additional logging, including specific messaging about missing components, warnings, and error codes returned from the console during title launch. The following screenshot shows xbWatson enumerating each phase that's happening as a title launches.

![Screenshot of a launch in xbWatson](MyGame_XbWatson_1.png)

For example, a sample title has incorrect *MicrosoftGame.config* information for two elements that have fallbacks. `xbWatson` captures `ConsoleEtw` logging that provides additional output, indicating that their values (in this case, file names) can't be found upon launching the title, shown in the following screenshot.

![Screenshot of output in xbWatson](MyGame_XbWatson_2.png)

### Troubleshooting title DLL loading issues

When launching your title, you may encounter a launch failure indicating that DLLs were not found (0x87e50026 - The game launch failed due to a missing DLL. Try enabling Log Module Loading in the debugger for more details.). Enabling Log Module Loading will allow for more diagnostic information to identify what DLL references are missing. This can be done in [Xbox Gaming Explorer](../tools\tools-console\visualstudio/xbox-gaming-explorer.md) by navigating to the Settings tab and selecting the *Log Module Loading* checkbox.

### Understanding XTF transport errors

Errors hit in our XTF transport layer have been documented in the [XTF transport errors](../tools\tools-console\commandlinetools/xtf-transport-errors.md) topic. These error messages include additional details about ways to investigate potential configuration issues. If an error is hit that isn't detailed there, use [xberror](../tools\tools-console\commandlinetools/xberror.md) to look up the `HRESULT`.

### Reporting problems hit during developer iteration

If an issue is hit during developer iteration that isn't resolved in the previous troubleshooting tips, please use the [Report a problem in Xbox Manager](xbom.md#ID4EHCAC), [Report a problem in DevHome](../tools\tools-console\devhome/devhome-report-a-problem.md), and [Report a problem in Xbox Gaming Explorer](../tools\tools-console\visualstudio/xbox-gaming-explorer.md) features to provide additional details, logs, and information so that the platform team can help directly investigate the issue.

We appreciate any feedback about our deployment workflows, how we're handling errors, or any other aspect of our GDK tools through these reporting features.

<a id="Deploy-Systems"></a>

[Return to the top of this topic.](../tools\tools-console\visualstudio/deployment-errors.md)

## Deployment systems overview

This section describes `XrfsSvc` and `XbtpLinkSvc` in addition to some common questions about how they work.

### XrfsSvc

*XrfsSvc.exe* functions as a file server for credential-free Run from PC. A protocol is implemented on top of the *XbtpLinkSvc.exe* transport to allow remote file system access. Executing *XrfsSvc.exe* as the signed-in user allows the process to access files with the same access as the signed-in user. If your user account can open and read from these files, your Run-from-PC deployment also has those capabilities. Given the composable nature of resources where some folders may be symbolic links to network shares and others could be implemented by using customer-maintained file system drivers and/or content management systems, being able to access files the same way the signed in user can allows these enhancements to function for Run from PC.

### XbtpLinkSvc

*XbtpLinkSvc.exe* functions as a transport provider for various Xbox tool traffic. *XbtpLinkSvc.exe* was created to facilitate having multiple processes utilize the XTD.  All *XbtpLinkSvc.exe* connections begin as network connections against TCP port 4201.  After the network connection is negotiated, *XbtpLinkSvc.exe* attempts to pair an XTD with the network connection to increase the aggregate bandwidth between the console and PC. *XbtpLinkSvc.exe* initiates connections to the console on port 4201 but also accepts connections on port 4201 from consoles. Being able to accept connections from consoles is critical when using the credential-free Run-from-PC. This method relies on the transport provided by *XbtpLinkSvc.exe* and if the PC has been restarted, any consoles configured with this deployment method needs to establish connections back to the PC to retrieve data. If *XbtpLinkSvc.exe* detects incoming Run-from-PC traffic but doesn't have a connected *XrfsSvc.exe* instance, it launches an instance to process the traffic.

When a process such as *XrfsSvc.exe*, PIX, Visual Studio, or *xbapp.exe* requires *XbtpLinkSvc.exe* functionality, the in-process `XbtpLink` API startup code checks that *XbtpLinkSvc.exe* is running and launches the process when required. *XbtpLinkSvc.exe* and *XrfsSvc.exe* are designed to function as a singleton on the PC. Multiple instances of these processes aren't supported.

### Deployment systems questions and answers

* Where do they store their configuration? How can I make absolutely sure that nothing is saved outside the directories that are chosen by our test automation system? We don't make system installations of the GDK on lab machines. Nothing, including the test automation system itself, is allowed to open system paths for writing.

  *XrfsSvc.exe* stores a list of allowed file paths and other options such as logging in the registry key `HKEY_CURRENT_USER\Software\Microsoft\Durango\XrfsSvc`. *XrfsSvc.exe* checks this list of paths before permitting files or data to be provided over the custom protocol. If the registry key isn't found, no files are accessible over this protocol.

  `XrfsSvc.exe /?` displays command-line options. `XrfsSvc.exe /paths:list` can be used to view the currently configured paths. Other `XrfsSvc.exe` commands include `/paths:add=PATH`, `/paths:del=PATH`, and `/paths:clear`.

* What does the lifecycles of these .exe files look like? There seems to be daemonization behavior going on. It's worrisome that *XrfsSvc.exe* starts *XbtpLinkSvc.exe* instead of logging an error that a required helper service isn't running. Is it possible to make the behavior more strict?

  For the most part, these processes are intended to be long running. As previously outlined, *XbtpLinkSvc.exe* should ideally be run at startup to accept incoming protocol connections. If *XbtpLinkSvc.exe* is running, it starts *XrfsSvc.exe* in response to incoming requests. If *XrfsSvc.exe* starts by itself, because of the nature of the in-process configuration of `XbtpLink` API startup code, *XrfsSvc.exe* triggers *XbtpLinkSvc.exe* to start. Requiring manual startup of *XbtpLinkSvc.exe* negatively effects the user experience of many tools.

* How do I run multiple instances in parallel with different configurations? This is needed to write the test automation system's own self-tests against valid and invalid configurations. For example, a unit level self-test launches `XrfsSvc` with an intentionally broken .config file while the host is also running a global instance to serve tests that exercise titles deployed to other Xbox machines.

  Running multiple instances of *XbtpLinkSvc.exe* isn't currently supported. A single *XbtpLinkSvc.exe* instance must have exclusive access to listen against TCP port 4201 and interface with XTDs.

  Running multiple instances of *XrfsSvc.exe* with different settings is also not currently supported. However, there are a few use cases that might benefit from the functionality. Because of the current singleton nature of *XrfsSvc.exe*, only one user session can execute the process at a time. This is troublesome because it restricts accessing files on a PC to a single user context, which can interfere with installations where multiple concurrent user accounts are favorable, such as terminal server use. 

  These services are intended to maintain backward compatibility, so there isn't really an "invalid" configuration, just reduced functionality on older versions. If you wanted to test failure modes, you could add/remove allowed paths from the previously mentioned registry key.

* What files are needed on a host without a system installation of the GDK to be able to run the service?

  You can copy the *bin* directory of an GDK installation (typically *C:\Program Files (x86)\Microsoft GDK\bin*), and then copy that entire folder to the development PC. We test our releases against the whole set of files. We recommend that the entire folder and subfolders be copied. After copying the folder, you can register the *XbtpLinkSvc.exe* location with the `XbtpLinkSvc.exe /register` command. This command creates the registry keys `HKEY_CURRENT_USER\Software\Microsoft\Durango\XbtpLinkSvcPath` and `HKEY_CURRENT_USER\Software\Microsoft\Durango\XbtpLinkSvcOptions` to control the behavior of the service. We also recommend that you use `XbtpLinkSvc.exe /enable:autorun` to start *XbtpLinkSvc.exe* when you sign in to your development PC. This option creates an autorun entry in `HKEY_CURRENT_USER\SOFTWARE\Microsoft\Windows\CurrentVersion\Run`.

<a id="Deploy-SeeAlso"></a>

[Return to the top of this topic.](../tools\tools-console\visualstudio/deployment-errors.md)

## Reference API documentation

- [XPackage (API contents)](../reference\system\xpackage/xpackage_members.md)
  - Functions
    - [XPackageIsPackagedProcess](../reference\system\xpackage\functions/xpackageispackagedprocess.md)
## See also
[Xbox game development: environment and tools](../_content/TOC.md)  
[Developer storage with the Microsoft Game Development Kit](../../overviews/file-system/storage.md)  
[Debugging with Overlay Folders](../../debug/overviews/debugging-with-overlay-folders.md)  
[Overview of packaging](../features\common\packaging\overviews/packaging.md)  
[MicrosoftGame.config Overview](../features\common\game-config/MicrosoftGameConfig-Overview.md)  
[Application Management (xbapp.exe)](../tools\tools-console\commandlinetools/xbapp.md)  
[Xbox Gaming Explorer](../tools\tools-console\visualstudio/xbox-gaming-explorer.md)  
[Xbox Manager](../tools\tools-console\xbom/xbom.md)  
[Developer Home (Dev Home)](../tools\tools-console\devhome/devhome.md)  
[Visual Studio properties for Xbox development](../tools\tools-console\visualstudio/durango-property-pages.md)  
[Xbox console game registration](../../overviews/title-registration-console.md)  
[Deployment errors in Visual Studio](../tools\tools-console\visualstudio/deployment-errors.md)  
[XbtpLinkSvc.exe](../tools\tools-console\commandlinetools/xbtplinksvc.md)  
[XTF transport errors](../tools\tools-console\commandlinetools/xtf-transport-errors.md)



