---
author: aablackm
title: "Manage packages (wdapp.exe)"
description: "Registers new locations, changes process lifetime management (PLM) states, removes, and manipulates settings for packages on Universal Windows Platform (UWP) devices."
kindex: wdapp.exe
ms.topic: article
edited: 05/27/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Manage packages (wdapp.exe)  

Use this tool to register new locations, change process lifetime management (PLM) states, remove, and manipulate settings for packages on Universal Windows Platform (UWP) devices.  

| Command | Description |
| --- | --- |
| [registernetworkshare](#wdapp_registernetworkshare) | Registers an app that's in a network-shared folder |
| [verifynetworkshare](#wdapp_verifynetworkshare) | Verifies read access to a network share |
| [registerscratch](#wdapp_registerscratch) | Registers a package from the scratch drive |
| [registertitlescratch](#wdapp_registertitlescratch) | Registers a package from the title scratch drive |
| [launch](#wdapp_launch) | Launches an app |
| [query](#wdapp_query) | Queries the execution state of an installed package or app |
| [terminate](#wdapp_terminate) | Terminates all the apps in a specified package |
| [suspend](#wdapp_suspend) | Simulates suspending an app |
| [register](#wdapp_register) | Registers an app |
| [unregister](#wdapp_unregister) | Unregisters an app |
| [registerdrive](#wdapp_registerdrive) | Registers all the apps on a drive |
| [list](#wdapp_list) | Lists the apps |
| [move](#wdapp_move) | Moves an app |
| [copy](#wdapp_copy) | Copies an app |
| [movedrive](#wdapp_movedrive) | Moves all the apps on a drive |
| [copydrive](#wdapp_copydrive) | Copies all the apps on a drive |
| [install](#wdapp_install) | Installs a packaged build |
| [uninstall](#wdapp_uninstall) | Uninstalls an app |
| [applyconfig](#wdapp_applyconfig) | Launches a Game OS with specified settings |
| [queryconfig](#wdapp_queryconfig) | Prints the four-part version number of the running Game OS |
| [collectxip](#wdapp_collectxip) | Collects the XIP trace |
| [queryversioninfo](#wdapp_queryversioninfo) | Queries the Game OS version for a specified package |
| [overlayfolder](#wdapp_overlayfolder) | Handles overlay folder operations |

<a id="wdapp_registernetworkshare"></a>

## wdapp registernetworkshare  

Registers an app that's in a network-shared folder.

``` wdapp registernetworkshare <Network Path> [Username] [Password] ```  

| Option | Description |   
| --- | --- |  
| `Network Path` | The path to the network share. |  
| `Username` | The username to access the network share. |
| `Password` | The password to access the network share. |  
| `Verify` | Verifies files in the network location to be opened to verify they can all be read. |  

<a id="wdapp_verifynetworkshare"></a>

## wdapp verifynetworkshare  

Verifies read access to a network-shared folder.  

``` wdapp verifynetworkshare <Network Path> ```  

| Option | Description |   
| --- | --- |  
| `Network Path` | The path to the network share. |  

<a id="wdapp_registerscratch"></a>

## wdapp registerscratch  

Registers an app that's on the scratch drive.  

``` wdapp registerscratch <Relative folder path> ```

| Option | Description |   
| --- | --- |  
| `Relative folder path` | The relative path to the app. |  

<a id="wdapp_registertitlescratch"></a>

## wdapp registertitlescratch

Registers an app that's on the title scratch drive.

``` wdapp registertitlescratch <Relative folder path> ```

| Option | Description |   
| --- | --- |  
| `Relative folder path` | The relative path to the app. |  

<a id="wdapp_launch"></a>

## wdapp launch  

Launches the given application. If a path to an executable is provided, the application will be registered if necessary before launching.

``` wdapp launch [/WaitToExit [:timeoutInSeconds]] <AppUserModelId/AUMID | exe | uri | unregv2> ```

| Option | Description |   
| --- | --- |  
| `AUMID` | The Application User Model ID (AUMID) for the app to launch. |  
| `exe` | The title executable. | 
| `uri` | A URI for a registered custom protocol or the title-based protocol that specifies the title to be launched and any arguments to be passed to the title. For example, if your title ID is <i>12345abcd</i>, your product could be launched by using the title-based protocol with the URI <b>ms-xbl-12345abcd://default</b>. |
| `unregv2:\{InstanceId}\{PackageAlias}\{AUMID}` | unregv2 enables launching of an unregistered package that is installed side by side with other packages that share a ContentID. Use wdapp list /d /u to get the instanceID and PackageAlias values|
| WaitToExit [:timeoutInSeconds]| Launches the application and blocks until the title exits.  When the title exits, xbapp will then exit returning the title's exit code. The optional timeoutInSeconds argument can be used to force an exit . If the timeout is met before the title exits, "The user specified /WaitToExit timeout was exceeded before the game exited." is returned. |
<a id="wdapp_query"></a>

## wdapp query

Queries the execution state of an installed package or app.  

``` wdapp query <pfn> ```  

| Option | Description |   
| --- | --- |  
| `pfn` | The package full name for the package. |

<a id="wdapp_terminate"></a>

## wdapp terminate

Terminates all the apps that are in a specified package.  

``` wdapp terminate ```  

``` wdapp terminate <pfn> ```

| Option | Description |   
| --- | --- |  
| `pfn` | (Optional) The package full name for the package. |

<a id="wdapp_suspend"></a>

## wdapp suspend

Simulates suspending all the apps that are in a specified package.  

``` wdapp suspend ```  

``` wdapp suspend <pfn> ```

| Option | Description |   
| --- | --- |  
| `pfn` | (Optional) The package full name for the package. |

<a id="wdapp_register"></a>

## wdapp register

Registers the specified app that's on the specified drive.  

``` wdapp register <pfn> <drive> ```

| Option | Description |   
| --- | --- |  
| `pfn` | The package full name for the package. |
| `drive` | The drive to register the package on. |
| `PackageAlias` | The alias for the package you are installing. Needed when you are installing multiple packages with the same ContentID. |

<a id="wdapp_unregister"></a>

## wdapp unregister

Unregisters the specified app.  

``` wdapp unregister <pfn> ```

| Option | Description |   
| --- | --- |  
| `pfn` | The package full name for the package. |

<a id="wdapp_registerdrive"></a>

## wdapp registerdrive

Registers all currently unregistered apps that are on the specified drive.  

``` wdapp registerdrive <drive> ```

| Option | Description |   
| --- | --- |  
| `drive` | The drive to register packages on. |

<a id="wdapp_list"></a>

## wdapp list

Lists all the apps or specifies various flags to control which apps are enumerated.

``` wdapp list [/unregistered] [/system] [/detail] [/drive=<drive>] [/JSON] ```

| Option | Description |   
| --- | --- |  
| `unregistered` | Enumerate unregistered apps. |
| `system` | Enumerate system apps. |
| `detail` | |
| `drive` | The drive to enumerate apps on. |
| `JSON` | Prints only the JSON blob containing the package information |

<a id="wdapp_move"></a>

## wdapp move

Moves an app to a different drive.  

``` wdapp move <pfn> <destination drive> [new folder name] ```

| Option | Description |   
| --- | --- |  
| `pfn` | The package full name for the package. |
| `destination drive` | The drive to move the app to. | 
| `new folder name` | The folder to move the app to. |

<a id="wdapp_copy"></a>

## wdapp copy

Copies an app to a different drive.  

``` wdapp copy <pfn> <destination drive> [new folder name] ```

| Option | Description |   
| --- | --- |  
| `pfn` | The package full name for the package. |
| `destination drive` | The drive to copy the app to. | 
| `new folder name` | The folder to copy the app to. |

<a id="wdapp_movedrive"></a>

## wdapp movedrive

Moves all the apps from one drive to a different drive.  

``` wdapp movedrive <source drive> <destination drive> ```

| Option | Description |   
| --- | --- |  
| `source drive` | The drive to move the apps from. | 
| `destination drive` | The drive to move the apps to. | 

<a id="wdapp_copydrive"></a>

## wdapp copydrive

Copies all the apps from one drive to a different drive.  

``` wdapp copydrive <source drive> <destination drive> ```

| Option | Description |   
| --- | --- |  
| `source drive` | The drive to copy the apps from. | 
| `destination drive` | The drive to copy the apps to. | 

<a id="wdapp_install"></a>

## wdapp install

Streams a packaged build to the console from a web server, network share, or local system file path.

``` wdapp install <package filepath> [/oddsim] [/drive=<drive>] [/<languages|devices|contenttypes|tags>=<semi-colon delimited specifier list>] [/PackageAlias:<alias>] ```

| Option | Description |   
| --- | --- |  
| `package filepath` | |
| `oddsim` | |
| `drive` | |
| `tags` | |
| `PackageAlias` | Use the PackageAlias to enable side by side installation of packages with the same ContentID. The alias is the physical package location. This alias value should be globally unique to just this one instance of this package.|

<a id="wdapp_uninstall"></a>

## wdapp uninstall

Uninstalls the specified app.  Use the optional PackageAlias and InstanceID (use wdapp list /d) to uninstall an installed package that is not currently registered. 

``` wdapp uninstall <pfn> ```  

| Option | Description |   
| --- | --- |  
| `pfn` | The package full name for the app. By default this will uninstall the currently registered title |

<a id="wdapp_applyconfig"></a>

## wdapp applyconfig

Launches a specified Game OS, launches the Game OS that was specified by a game.config file, or launches the most recently used Game OS with default settings.

``` wdapp applyconfig [game.config | gameos.xvd] ```

| Option | Description |   
| --- | --- |  
| `game.config` | A game.config file that's used to specify the Game OS to launch. |
| `gameos.xvd` | The Game OS to launch. |

<a id="wdapp_installkey"></a>

## wdapp installkey

Installs the specified console EKB (CEKB) to the console from a network share or local system filepath.

``` wdapp installkey [ekb filepath] ```

| Option | Description |   
| --- | --- |  
| `ekb filepath` | EKB file generated when makepkg.exe was run on the title. |

<a id="wdapp_queryconfig"></a>

## wdapp queryconfig

Prints the four-part version number of the running Game OS. If no Game OS is running, an error is returned.  

``` wdapp queryconfig ```

<a id="wdapp_collectxip"></a>

## wdapp collectxip

If an Xbox One ERA is running, collects the XIP trace and makes the current trace available on the developer files share as &lt;output name&gt; or &lt;guid&gt;.pfm.

``` wdapp collectxip ["Output file name"] ```

| Option | Description |   
| --- | --- |  
| `output name` | The output name for the XIP trace. |  

<a id="wdapp_queryversioninfo"></a>

## wdapp queryversioninfo

Queries the version for the Game OS that's associated with the specified package. Also attempts to see if the OS matches any stamped information in the game executable. Specify `/b` to print only the Game OS version with no other output. You can only query a registered package, if you have multiple packages installed with the same ContentID you will need to register the package prior to querying its version info.

``` wdapp queryversioninfo <pfn> [/b] ```

| Option | Description |   
| --- | --- |  
| `pfn` | The package full name to query. |
| `/b` | Print only the Game OS version with no other output. |  

<a id="wdapp_overlayfolder"></a>

## wdapp overlayfolder

Sets or clears an overlay folder for a specified package full name, or use /R to clear all overlay folders.

``` wdapp overlayfolder [/R | <pfn> [/r | <overlay folder path>]] ```

| Option | Description |   
| --- | --- |  
| `/R` | Clear all the overlay folders. |
| `pfn` | The package full name to set or clear the overlay folder for. |
| `/r` | Clear the specified overlay folder. |
| `path` | The path to the overlay folder to set. |


<a id="xbapp_lastgamedetails"></a>

### xbapp lastgamedetails

Retrieves some details about the last game that ran, including the name, OS version, and exit code

<table>
<tr><td><b>xbapp lastgamedetails</b> [/X[:]<i>address[+&lt;accesskey>]</i>]</td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| `/X[:]*address[<accesskey>]` | -  Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>-  If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](../commandlinetools/xbconnect.md)) is used. <br/> - Use the *accesskey* string to provide console access only to those people who have the access key. <br/>- Set the access key by using the command **xbconfig accesskey=your-key**, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](../commandlinetools/xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [Configuration (xbconfig.exe)](../commandlinetools/xbconfig.md). |



## See also  
 [Console Command-line tools](./consolecommandlinetools.md)  

 [XTF transport errors](../commandlinetools/xtf-transport-errors.md)  


