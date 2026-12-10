---
author: aablackm
title: "Application Management (xbapp.exe)"
description: "Deploys and opens applications on a remote console, and triggers process lifetime management (PLM) events for those applications."
ms.assetid: 4b2a4ee4-b4f3-1eae-254a-97b0eda1edc5
kindex:
- Application Management (xbapp.exe)
- PLM events, remote triggering
- application management, remote
- xbapp.exe
- tools options, remote application management
- command-line arguments, passing to an application with xbapp launch
- xbapp.exe, install
- xbapp.exe, uninstall
- xbapp.exe, list
- xbapp.exe, deploy
- xbapp.exe, launch
- xbapp.exe, query
- xbapp.exe, suspend
- xbapp.exe, resume
- xbapp.exe, terminate
- xbapp.exe, continueexecution
- xbapp.exe, constrain
- xbapp.exe, unconstrain
- xbapp.exe, update
- xbapp.exe, setdefaultapp
- xbapp.exe, listdlc
- xbapp.exe, register
- xbapp.exe, registerdrive
- xbapp.exe, unregister
- xbapp.exe, registernetworkshare
- xbapp.exe, overlayfolder
- xbapp.exe, installkey
- xbapp.exe, generatePFS
- xbapp.exe, save
- xbapp.exe, restore
- xbapp.exe, quickresume
- deployment, run from PC
- running an app from PC
- Xbox services, Application Management
- Xbox services, xbapp.exe
- Xbox services, Installs to the launch marker
ms.topic: article
edited: 10/09/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Application management (xbapp.exe)

Use this tool to deploy and open apps on a remote console. You can also trigger process lifetime management (PLM) events for those apps. `xbapp` provides the following subcommands and functions. To see more information about each command in the GDK command prompt, run `xbapp <command> /?`.

| Command | Description |
| --- | --- |
| ***Querying:*** |
| [`xbapp list`](#xbapp_list) | Lists the full package names and Application User Model IDs (AUMIDs) for all registered apps |
| [`xbapp listdlc`](#xbapp_listdlc) | Lists all installed and deployed downloadable-content packages |
| [`xbapp query`](#xbapp_query) | Queries the current execution state of an installed package or app |
| [`xbapp queryversioninfo`](#xbapp_queryversioninfo) | Queries for the Game OS version being used by a registered app |
| [`xbapp verifynetworkshare`](#xbapp_verifynetworkshare) | Verifies the read access to a network share |
| ***Deployment:*** |
| [`xbapp copy`](#xbapp_copy) | Copies a registered app from its currently registered location to a different drive |
| [`xbapp copydrive`](#xbapp_copydrive) | Copies all app packages, registered as well as unregistered, from one drive to another |
| [`xbapp deploy`](#xbapp_deploy) | Deploys an app by copying the contents of a project's loose folder to the console |
| [`xbapp generatePFS`](#xbapp_generatePFS) | Generates a Priority File Set JSON rule file |
| [`xbapp install`](#xbapp_install) | Deploys an app by starting the streaming installation of an app package that was created with [makepkg](../../../features/common/packaging/deployment/makepkg.md) |
| [`xbapp installkey`](#xbapp_installkey) | Installs a console EKB (CEKB) to be used to decrypt an /LK encrypted package |
| [`xbapp move`](#xbapp_move) | Moves a registered app from its currently registered location to a different drive |
| [`xbapp movedrive`](#xbapp_movedrive) | Moves all app packages, registered as well as unregistered, from one drive to another |
| [`xbapp register`](#xbapp_register) | Registers the app in the specified folder |
| [`xbapp registerdrive`](#xbapp_registerdrive) | Registers all packages on the specified drive |
| [`xbapp registernetworkshare`](#xbapp_registernetworkshare) | Registers an app that's in a folder on the development PC |
| [`xbapp uninstall`](#xbapp_uninstall) | Terminates and unregisters all processes in the package |
| [`xbapp unregister`](#xbapp_unregister) | Unregisters an app |
| [`xbapp update`](#xbapp_update) | On a console, updates a specified package with the package that's on the local development PC |
| ***Process lifetime management:*** |
| [`xbapp constrain`](#xbapp_constrain) | Puts a title into constrained mode |
| [`xbapp continueexecution`](#xbapp_continueexecution) | Continues the execution of a title that's opened with the `/deferExecution` option to `xbapp launch` |
| [`xbapp launch`](#xbapp_launch) | Opens a previously deployed app |
| [`xbapp quickresume`](#xbapp_quickresume) | Manages named Quick Resume states. |
| [`xbapp restore`](#xbapp_restore) | Restores a Quick Resume state previously saved with `xbapp save`. |
| [`xbapp resume`](#xbapp_resume) | Resumes all processes in a package |
| [`xbapp save`](#xbapp_save) | Saves the state of a running title as part of a Quick Resume. |
| [`xbapp suspend`](#xbapp_suspend) | Forces an immediate suspension of a package; usually, this is deferred in retail |
| [`xbapp terminate`](#xbapp_terminate) | Terminates all processes in a package |
| [`xbapp unconstrain`](#xbapp_unconstrain) | Returns a constrained title to the regular running state |
| [`xbapp lastgamedetails`](#xbapp_lastgamedetails) | Retrieves some details about the last game that ran, including the name, OS version, and exit code. |
| ***Game OS management:*** |
| [`xbapp applyconfig`](#xbapp_applyconfig) | Manages starting and restarting the Game OS |
| [`xbapp queryconfig`](#xbapp_queryconfig) | Prints the four part version number of the running Game OS |
| [`xbapp querygameos`](#xbapp_querygameos) | Checks the execution status of the Game OS |
| ***Other app-management functionality:*** |
| [`xbapp getekbid`](#xbapp_getekbid) | Retrieves the EKBID for an app; used in testing trials |
| [`xbapp overlayfolder`](#xbapp_overlayfolder) | Configures the overlay folder for a specified package |
| [`xbapp setdefaultapp`](#xbapp_setdefaultapp) | Sets the ID of the app to be launched when an activation request is received for a specific title ID |
| [`xbapp setekbid`](#xbapp_setekbid) | Sets the EKBID for an app; used in testing trials |

<a id="ID4E6EAC"></a>
  
## Listing and querying apps  

<a id="xbapp_list"></a>
  
### xbapp list  
  
Lists the full package names and AUMIDs for all registered apps.

<table>
<tr><td><b>xbapp list</b> [/d] [/includesystem] [/unregistered] [/drive=&lt;retail&#124;development&#124;Ext1-Ext7>] [/sortbydrive] [/X[:]<i>address[+&lt;accesskey>][/json]</i></td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| /d | Provides detailed listing, including the deployment type and path, drive, package size, Content ID, Property ID, and EKBID. |
| /includesystem | Includes system apps in the list of installed apps. |
| /unregistered | Enumerates unregistered apps rather than registered ones. |
| /drive=&lt;retail&#124;development&#124;Ext1-Ext7> | Enumerates only apps on the specified drive. |
| /sortbydrive | Prints the apps sorted by the drive that they're on. |
| /X[:]*address[+&lt;accesskey>]* | - Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>- If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used. <br/>- Use the *accesskey* string to provide console access only to those people who have the access key. <br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>If an access key is provided when the default console is set by [`xbconnect`](./xbconnect.md), the access key is stored as part of the default console's address.<br/>For more information about access keys, see [`xbconfig accesskey`](./xbconfig.md). |
| /LC | Specify the locale code. Used to override the default locale code |
| /json | Format response in JSON |

  
[Return to the top of this article.](./xbapp.md)  
  
<a id="xbapp_listdlc"></a>
  
### xbapp listdlc  
  
Lists all installed and deployed downloadable-content packages.

<table>
<tr><td><b>xbapp listdlc</b> [/X[:]<i>address[+&lt;accesskey>][/json]</i>]</td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| /X[:]*address[+&lt;accesskey>]* | - Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>- If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used. <br/>- Use the *accesskey* string to provide console access only to those people who have the access key. <br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md). |
| /LC | Specify the locale code. Used to override the default locale code |
| /json | Format response in JSON |
  
[Return to the top of this article.](./xbapp.md)  

<a id="xbapp_query"></a>
  
### xbapp query  
  
Queries the current execution state of an installed package or app.

<table>
<tr><td><b>xbapp query</b> [/X[:]<i>address[+&lt;accesskey>]</i>] <i>[package_full_name]</i></td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| /X[:]*address[+&lt;accesskey>]* | - Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>-  If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used. <br/> -  Use the *accesskey* string to provide console access only to those people who have the access key. <br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md).<br/> |
| *package_full_name* | The app's full package name, such as **mygame_1.0.0.0_neutral__r9wapr0zzdgy**. If this parameter isn't provided, the active title is queried. The full package name is displayed when a package is deployed by using Visual Studio or the command `xbapp deploy`. A complete list of full package names and AUMIDs for the registered apps on a devkit can be obtained by using the command `xbapp list`. |
| /LC | Specify the locale code. Used to override the default locale code |

[Return to the top of this article.](./xbapp.md)

<a id="xbapp_queryversioninfo"></a>
  
### xbapp queryversioninfo  
  
Queries for the Game OS version used by a package, and attempts to check the main executable and to determine whether any embedded Game OS information matches this version. This information is stamped into the .exe file only by certain toolchains, so this check is best effort.

If the Game OS that's used by this app is currently in use (either by this app or by one sharing the same Game OS), it's terminated to query the Game OS information.

<table>
<tr><td><b>xbapp queryversioninfo</b> [/X[:]<i>address[+&lt;accesskey>]</i>] <i>package_full_name</i></td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| /X[:]*address[+&lt;accesskey>]* | -  Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md)  <br/>-  If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used. <br/>- Use the *accesskey* string to provide console access only to those people who have the access key. <br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md).<br/>| 
| *package_full_name* | The app's full package name, such as **mygame_1.0.0.0_neutral__r9wapr0zzdgy**. The full package name is displayed when a package is deployed by using Visual Studio or the command `xbapp deploy`. A complete list of full package names and AUMIDs for the registered apps on a devkit can be obtained by using the command `xbapp list`. |
| /LC | Specify the locale code. Used to override the default locale code |


 [Return to the top of this article.](./xbapp.md)  

<a id="xbapp_verifynetworkshare"></a>

### xbapp verifynetworkshare  

Verifies the read access to a network-shared folder.  

<table>
<tr><td><b>xbapp verifynetworkshare </b><i>local or network_path</i> [<i>username</i>] [<i>password</i>] [/X[:]<i>address[+&lt;accesskey>]</i>]</td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| *local or network_path* | A network path to the share to which the read access will be verified, such as **xbapp verifynetworkshare \\mynetworkshare\somegame**. |
| *username* | Optional. If using a network path, provide a username for accessing the network share. The username must include either the machine name or domain name explicitly, in the form of **machine name\username** or **domain\username**. Not required for a local path or if credentials are already added on the console. |
| *password* | Optional. If using a network path, provide a password for accessing the network share. Not required for a local path or if credentials are already added on the console. When passed over the network to the console, the password isn't encrypted. |
| /X[:]*address[+&lt;accesskey>]* | -  Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>
| | -  If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used. <br/> - Use the *accesskey* string to provide console access only to people who have the access key. <br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md).<br/> |
| /LC | Specify the locale code. Used to override the default locale code |

[Return to the top of this article.](./xbapp.md)  

<a id="ID4EFMAC"></a>

## Deploying, installing, and removing apps  

<a id="xbapp_copy"></a>

### xbapp copy  

Copies a registered app from its current drive to a different drive. The app on the new drive won't be registered, but the original app remains registered.  

<table>
<tr><td><b>xbapp copy</b> <i>PackageFullName</i> <i>DestinationDrive</i> [/X[:]<i>address[+&lt;accesskey>]</i>]</td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| *PackageFullName* | The full name of the package. |
| *DestinationDrive* | - The drive to which the app is to be copied. The drive's value should be retail, development, or Ext1-Ext7.<br/>- On an Xbox Development Kit, the development drive is the internal NVMe drive. On other consoles, the first external drive is considered the development drive.<br/>- You can also refer to these drives as numbers 0 to 8; 0 would denote the internal retail drive, 1 the development drive, and 2&ndash;8 the external drives. |
| /X[:]*address[+&lt;accesskey>]* | - Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>- If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used.<br/>- Use the *accesskey* string to provide console access only to those people who have the access key.<br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md). |
| /LC | Specify the locale code. Used to override the default locale code |

[Return to the top of this article.](./xbapp.md)  

<a id="xbapp_copydrive"></a>

### xbapp copydrive  

Copies all apps, registered and unregistered, from one drive to another. None of the copies are registered in their new location. Use the **registerdrive** command to quickly register all packages on the drive after moving content to it.  

<table>
<tr><td> <b>xbapp copydrive</b> <i>SourceDrive</i> <i>DestinationDrive</i> [/X[:]<i>address[+&lt;accesskey>]</i>]</td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| *SourceDrive* | - The drive from which all apps are to be copied. The drive's value should be retail, development, or Ext1-Ext7.<br/>- On an Xbox Dev Kit, the development drive is the internal NVMe drive. On other consoles, the first external drive is considered the development drive.<br/>- You can also refer to these drives as numbers 0 to 8; 0 would denote the internal retail drive, 1 the development drive, and 2&ndash;8 the external drives. |
| *DestinationDrive* | - The drive to which all apps are to be copied. The drive's value should be retail, development, or Ext1-Ext7.<br/>- On an Xbox Dev Kit the development drive is the internal NVMe drive. On other consoles, the first external drive is considered the development drive.<br/>- You can also refer to these drives as numbers 0 to 8; 0 would denote the internal retail drive, 1 the development drive, and 2&ndash;8 the external drives. |
| /X[:]*address[+&lt;accesskey>]* | - Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>- If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used.<br/>- Use the *accesskey* string to provide console access only to those people who have the access key.<br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md). |
| /LC | Specify the locale code. Used to override the default locale code |

[Return to the top of this article.](./xbapp.md)  

<a id="xbapp_deploy"></a>

### xbapp deploy

Deploys the specified app to the console by copying the contents of a project's loose folder to the console.  

If the package is already installed, it's uninstalled first unless the folder deployment option, **/F**, has been used. If any apps within the package are running at the time of this operation, they are terminated before the flow proceeds.  

The **deploy** command is used for development purposes and simply copies files to a console. The command doesn't reflect how an app is deployed by using streaming installation on a retail console. To deploy an app by using streaming installation of an app package, use the [`xbapp install`](#xbapp_install) command.  

You can't modify the layout in the loose folder. Instead, change the layout in Solution Explorer in Visual Studio, as part of the build process. If you do otherwise, when you create an XVC installation package by using [makepkg](../../../features/common/packaging/deployment/makepkg.md) based on the loose folder, the package probably won't work.  

The **__debugbreak** compiler intrinsic prevents all deployment after it's called. This includes `xbapp`, Visual Studio deployment, and streaming installation. If **__debugbreak** is called in your title, you must restart the console to restore the deployment functionality.  

<table>
  <tr><td><b>xbapp deploy</b> <i>DeployPath</i> [-Drive [Optional] ] [-S] [-VM] [/f:&lt;folder_path>] [/X[:]<i>address[+&lt;accesskey>]</i>]</td></tr>
</table>


| Option | Description |
| ------ | ----------- |
| *DeployPath* | The path to the build folder that contains the MicrosoftGame.config file: usually, the ...\Layout\Image\Loose folder location. This is also used as the source folder in the creation of an XVC installation package for making a submission to certification by using makepkg.exe. |
| /Drive [Optional] | The target drive to which the app will be deployed instead of being installed on the default drive. This option isn't compatible with the **/f** option, because that would deploy the app to a folder on TitleScratch. It should have a value from the &lt;retail&#124;development&#124;Ext1-Ext7> set. On an Xbox Dev Kit, the development drive is the internal NVMe drive. On other consoles, the first external drive is considered the development drive.<br/><br/>You can also refer to these drives as numbers 0 to 8; 0 would denote the internal retail drive, 1 the development drive, and 2&ndash;8 the external drives. |
| /S | Synchronizes the target package exactly, removing the extra files that are on the targeted console but not in the source path. |
| /VM | Performs additional validation of the manifest before deployment. Doesn't block deployment but displays validation warnings, if any. |
| /F:&lt;folder_path> | A folder path relative to the title's scratch drive's root on the console to which the title is deployed. For details, see [Deployment](../../../gdk-dev/console-dev/dev-kits/concepts/deployment.md). |
| /I | Enables display of file index and total count. When used without the /v option, this option uses unprintable control characters for in-place display to the console window and isn't recommended when redirecting output to a file. |
| /P | Enables display of rolling percentage counter. This option uses unprintable control characters for in-place display to the console window and isn't recommended when redirecting output to a file. |
| /TM | Print transfer and incremental summary metrics. |
| /NoReg | As an optimization, the deployment can query the console to see if the current registration information for the title is up-to-date, and skip the registration if it is. |
| /X[:]*address[+&lt;accesskey>]* | - Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>- If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used.<br/>- Use the *accesskey* string to provide console access only to those people who have the access key.<br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md).<br/> |
| /LC | Specify the locale code. Used to override the default locale code |

[Return to the top of this article.](./xbapp.md)  

<a id="xbapp_generatePFS"></a>

### xbapp generatePFS

Generates Priority File Set JSON rule file based on the recorded file accesses of the last Run-from-PC game launched with the '/FT' flag. This command creates and places a JSON rule file named "xbox_pfs0.generated.json" in &lt;Local Path>. Run `xbapp launch /FT <AUMID>` on target game before running xbapp generatePFS.

<table>
<tr><td><b>xbapp generatePFS</b> [/X[:]<i>address[+&lt;accesskey>]</i>] &lt;Local Path></i></td></tr>
</table>


| Option | Description |
| ------ | ----------- |
| /X[:]*address[+&lt;accesskey>]* | -  Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>-  If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used. <br/> -  Use the *accesskey* string to provide console access only to those people who have the access key. <br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md).<br/> |
| *&lt;Local Path>* | The local path on the developer PC containing the MicrosoftGame.config file, and this local path must be the registration path of the last game launched with the '/FT' flag.**. <br/> |
| /LC | Specify the locale code. Used to override the default locale code |

[Return to the top of this article.](./xbapp.md)   

<a id="xbapp_install"></a>

### xbapp install  

Deploys an app by starting the streaming installation of an app package that was created with [makepkg](../../../features/common/packaging/deployment/makepkg.md).  

The **install** command reflects the streaming installation process that's used when an app is installed on a retail console. For development purposes, you can use the **xbapp deploy** command to deploy an app without using streaming installation. For more information about testing streaming installation packages, see [Title packaging, content updates, and streaming-installation testing](../../../features/common/packaging/title-packaging-streaming-install-testing.md).  

The **__debugbreak** compiler intrinsic prevents all deployment after it's called. This includes **xbapp**, Visual Studio deployment, and streaming installation. If **__debugbreak** is called in your title, you must restart the console to restore the deployment functionality.  

The **install** command now supports side by side installation of packages that share a ContentID by using the new /PackageAlias flag. This is useful when you want to install packaged builds with varying levels of instrumentation or if you want to compare a previous build of the game to the current build.  

<table>
<tr><td><b>xbapp install</b> [/ContentTypes=[semicolon-delimited list of specifiers] ] [/Languages=[semicolon-delimited list of specifiers] ] [/Devices=[semicolon-delimited list of specifiers] ] [/Tags=[semicolon-delimited list of specifiers] ] [/Drive [Optional] ] [/tm] [/i] [/l] [/v] [/w] [/oddsim] [/X[:]<i>address[+&lt;accesskey>]</i>] <i>{ packagepath &#124; packageURI }</i> [PackageAlias &#124; alias] [/ApplyEKBID &#124; EKBID]</td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| /i | Invoke the interactive shell UI for picking which package Features should be installed. Can't be used in combination with any options other than **/w**. |
| /Features=[semicolon-delimited list of Features] | Indicates which Features are to be installed by default. Can't be used with **/Tags**. |
| /Recipes=[semicolon-delimited list of Recipes.] | Indicates which Recipes are to be installed by default. Can't be used with **/Tags**. |
| /Languages=[semicolon-delimited list of specifiers] | Indicates which language specifiers are to be installed by default. |
| /Devices=[semicolon-delimited list of specifiers] | Indicates which devices specifiers are to be installed by default. |
| /Tags=[semicolon-delimited list of specifiers] | Indicates which tag specifiers are to be installed by default. Use '/Tags=' to clear all tags. |
| /Drive | The target drive the app is installed to instead of being installed to the default drive. It should have a value from the &lt;retail&#124;development&#124;Ext1-Ext7> set. <br/><br/>On an Xbox Dev Kit, the development drive is the internal NVMe drive. On other consoles, the first external drive is considered as the development drive.<br/><br/>You can also refer to these drives as numbers 0 to 8; 0 would denote the internal retail drive, 1 the development drive, and 2&ndash;8 the external drives. |
| /plan=[path to streaming plan] | Specify the path to the streaming plan to be used by the install. |
| /oddsim | Enables ODD simulation for streaming install. |
| /tm | Prints a summary of the transfer-performance metrics after all files are transferred. |
| /l | Specifies that installation is to stop after the launch chunk has been received. |
| /v | Displays verbose messages. |
| /w | Keeps the pipe open so that additional data can be transferred. The title can request additional chunks or specifiers and resume installation from the console. **Note:** When the pipe is kept open, the package file on the development PC remains locked by the installation process. Attempting to rebuild or repackage the title while the pipe is open will result in a sharing violation error from `makepkg`. To resolve this, close the open pipe connection before rebuilding. See [Packaging failures caused by open data connections](title-packaging-streaming-install-testing.md#open-data-connections) for more information. |
| /X[:]*address[+&lt;accesskey>]* | -  Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>-  If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used. <br/> - Use the *accesskey* string to provide console access only to those people who have the access key. <br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md). |
| *{ packagepath &#124; packageURI }* | The location of the app package, specified by providing either *packagepath*, which is a path on the development PC, or *packageURI*, which is a URI. To install from a burned optical disc (DVD or Blu-Ray Disc), the xo:\ drive prefix, followed by the file name, can be provided to `xbapp install`. <pre>xbapp install /w xo:\packagepath</pre> |
| *{ PackageAlias &#124; alias }* | Use the PackageAlias to enable side by side installation of packages with the same ContentID. The alias is the physical package location. This alias value should be globally unique to just this one instance of this package e.g. release/debug/profile |
| /ApplyEKBID | Specify that after registration, the EKBID and ContentId override values specified in the MicrosoftGame.config file should be applied. |
| /LC | Specify the locale code. Used to override the default locale code |

[Return to the top of this article.](./xbapp.md)

<a id="xbapp_installkey"></a>

### xbapp installkey  

Installs a console EKB (CEKB) to be used to decrypt an /LK encrypted package created by [makepkg](../../../features/common/packaging/deployment/makepkg.md).  

In most scenarios this command isn't necessary. `xbapp install` will automatically detect and install the CEKB
when installing from the folder output of makepkg. This command is intended for use in advanced scenarios such
as installing from an HTTP source or test game disc, or using external storage or console-to-console package
transfers where the CEKB won't be automatically installed with the package.  

Once the CEKB is installed, it remains resident on the console until the console is factory reset.  

<table>
<tr><td><b>xbapp installkey</b> cekbpath</td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| /X[:]*address[+&lt;accesskey>]* | -  Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>-  If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used. <br/> - Use the *accesskey* string to provide console access only to those people who have the access key. <br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md).<br/> |
| cekbpath | The location on the PC of the CEKB file. |
| /LC | Specify the locale code. Used to override the default locale code |

[Return to the top of this article.](./xbapp.md)

<a id="xbapp_move"></a>

### xbapp move  

Moves a registered app from its current drive to a different drive. The app is registered in the new location.  

<table>
  <tr><td><b>xbapp move</b> <i>PackageFullName</i> <i>DestinationDrive</i> [/X[:]<i>address[+&lt;accesskey>]</i>]</td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| *PackageFullName* | The full name of the package. |
| *DestinationDrive* | - The drive to which the app will be moved. The drive's value should be retail, development, or Ext1-Ext7.<br/>- On an Xbox Dev Kit, the development drive is the internal NVMe drive. On other consoles, the first external drive is considered the development drive.<br/>- You can also refer to these drives as numbers 0 to 8; 0 would denote the internal retail drive, 1 the development drive, and 2&ndash;8 the external drives.<br/> |
| /X[:]*address[+&lt;accesskey>]* | - Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>- If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used.<br/>- Use the *accesskey* string to provide console access console only to those people who have the access key.<br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md).<br/> |
| /LC | Specify the locale code. Used to override the default locale code |

[Return to the top of this article.](./xbapp.md)   

<a id="xbapp_movedrive"></a>

### xbapp movedrive  

Moves all apps, registered and unregistered, from one drive to another. Registered apps are registered in their new location.  

<table>
  <tr><td><b>xbapp movedrive</b> <i>SourceDrive</i> <i>DestinationDrive</i> [/X[:]<i>address[+&lt;accesskey>]</i>]</td>    </tr>
</table>

| Option | Description |
| ------ | ----------- |
| *SourceDrive* | - The drive from which all apps are to be moved. The drive's value should be retail, development, or Ext1-Ext7.<br/>- On an Xbox Dev Kit, the development drive is the internal NVMe drive. On other consoles, the first external drive is considered the development drive.<br/>- You can also refer to these drives as numbers 0 to 8; 0 would denote the internal retail drive, 1 the development drive, and 2&ndash;8 the external drives.<br/> |
| *DestinationDrive* | - The drive to which all apps are to be moved. The drive's value should be retail, development, or Ext1-Ext7.<br/>- On an Xbox Dev Kit, the development drive is the internal NVMe drive. On other consoles, the first external drive is considered the development drive.<br/>- You can also refer to these drives as numbers 0 to 8; 0 would denote the internal retail drive, 1 the development drive, and 2&ndash;8 the external drives.<br/> |
| /X[:]*address[+&lt;accesskey>]* | - Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>-  If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used.<br/>- Use the *accesskey* string to provide console access only to those people who have the access key.<br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md).<br/> |
| /LC | Specify the locale code. Used to override the default locale code |

[Return to the top of this article.](./xbapp.md)  

<a id="xbapp_register"></a>

### xbapp register  

Registers the app in the specified folder. By default, this subcommand registers apps on the title's scratch drive.  

<table>
  <tr><td><b>xbapp register</b> <i>folder_path</i> <i>&lt;retail &#124; development &#124; Ext1 - Ext7></i> [/X[:]<i>address[+&lt;accesskey>]</i>] [/PackageAlias:alias]</td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| *folder_path* | A folder path relative to the title's scratch drive's root on the console that contains the MicrosoftGame.config file from which the title is to be registered.  |
| *&lt;retail &#124; development &#124; Ext1 - Ext7>* | Optional parameter that specifies the drive where the package resides. If this parameter is specified, the first parameter must be a Package Full Name, not TitleScratchRelativePath. |
| /X[:]*address[+&lt;accesskey>]* | -  Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>-  If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used.<br/>- Use the *accesskey* string to provide console access console only to those people who have the access key.<br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md).<br/> |
| *PackageAlias* | Optional parameter that specifies the alias for the package you're installing. Needed when you're installing multiple packages with the same ContentID. |
| /LC | Specify the locale code. Used to override the default locale code |


[Return to the top of this article.](./xbapp.md)  

<a id="xbapp_registerdrive"></a>

### xbapp registerdrive  

Registers all packages on the specified drive.  

<table>
  <tr><td><b>xbapp registerdrive</b> <i>&lt;retail&#124;development&#124;Ext1-Ext7></i> [/X[:]<i>address[+&lt;accesskey>]</i>]</td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| *&lt;retail&#124;development&#124;Ext1-Ext7>* | The drive that's to have all packages registered. On an Xbox Dev Kit, the development drive is the internal NVMe drive. On other consoles, the first external drive is considered the development drive.<br/><br/>You can also refer to these drives as numbers 0 to 8; 0 would denote the internal retail drive, 1 the development drive, and 2&ndash;8 the external drives. |
| /X[:]*address[+&lt;accesskey>]* | - Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>-  If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used.<br/>- Use the *accesskey* string to provide console access only to those people who have the access key.<br/> - Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md).<br/> |
| /LC | Specify the locale code. Used to override the default locale code |

[Return to the top of this article.](./xbapp.md)  

<a id="xbapp_registernetworkshare"></a>

### xbapp registernetworkshare  

Registers an app that's in a folder on the development PC.

<table>
<tr><td><b>xbapp registernetworkshare</b> <i>local or network_path</i> [<i>username</i>] [<i>password</i>] [/X[:]<i>address[+&lt;accesskey>]</i>] [/verify]</td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| *local or network_path* | A path that contains the MicrosoftGame.config file from which the title is to be registered. An example is as follows. <pre>xbapp registernetworkshare d:\data\mygamedir</pre> |
| *username* | Optional. If using a network path, provide a username for accessing the network share. The username must include either the machine name or domain name explicitly, in the form of **machine name\username** or **domain\username**. Not required for a local path or if credentials are already added on the console. |
| *preserve* | An optional flag that indicates this network share should be preserved after this package is unregistered. A game can appear as an unregistered network game after another game is deployed or registered with the same PackageFullName value. This flag can also be used with local/network paths that don't contain a MicrosoftGame.config file to cause them to appear as an available unregistered network game. |
| *password* | Optional. If using a network path, provide a password for accessing the network share. Not required for a local path or if credentials are already added on the console.<br/>The password isn't encrypted when passed to the console over the network.<br/>Priority File Set pre-caching will be attempted if &lt;Local Path> or &lt;Network Path> contain a rule file that matches the following expression: `xbox_pfs0.*.json`. Only supported on Scarlett Devkits. Multiple rule files can be used at once if game root directory also contains filename that matches `xbox_pfs1.*.json`, `xbox_pfs2.*.json`, and so on, to any number of rule files. See Microsoft Game Development Kit (GDK) documentation for rule file JSON format. |
| /X[:]*address[+&lt;accesskey>]* | -  Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/> - If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used. <br/> - Use the *accesskey* string to provide console access only to those people who have the access key. <br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md).<br/> |
| *verify* | An optional flag that verifies files in the network location to be opened to verify they can all be read. Can detect invalid symbolic links or other access problems. Will slow down the registernetworkshare so isn't recommended for all usage, but rather just when problems need to be identified. |
| /LC | Specify the locale code. Used to override the default locale code |

After this command is called, a tile for the app appears on the console, and the app gets listed in the **Installed Apps** list of the Xbox Manager. You can launch the app immediately.

[Return to the top of this article.](./xbapp.md)

<a id="xbapp_uninstall"></a>

### xbapp uninstall  

Terminates and unregisters all processes in the package, and removes the backing files from the console.

<table>
<tr><td><b>xbapp uninstall</b> [/X[:]<i>address[+&lt;accesskey>]</i>] <i>package_full_name</i> | <i>deploy_path</i> | <i>Instanceid</i> [/PackageAlias=&lt;PackageAlias>] [/Languages | /Devices | /Tags | /Features] &lt;semi-colon delimited specifier list>] </td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| /X[:]*address[+&lt;accesskey>]* | -  Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>-  If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used. <br/> -  Use the *accesskey* string to provide console access only to those people who have the access key. <br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md).<br/> |
| *package_full_name* |  The full package name of the app, such as **mygame_1.0.0.0_neutral__r9wapr0zzdgy**. <br/> The full package name is displayed when a package is deployed by using Visual Studio or the command `xbapp deploy`. A complete list of full package names and AUMIDs for the registered apps on a devkit can be obtained by using the command `xbapp list`. The Deploy Path for the package can also be used to remove unregistered files or network share tracking information. |
| /LC | Specify the locale code. Used to override the default locale code |

[Return to the top of this article.](./xbapp.md)  

<a id="xbapp_unregister"></a>

### xbapp unregister  

Terminates and unregisters a package.  

<table>
<tr><td><b>xbapp unregister</b> <i>package_full_name</i> [/X[:]<i>address[+&lt;accesskey>]</i>]</td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| *package_full_name* | The full package name of the app, such as **mygame_1.0.0.0_neutral__r9wapr0zzdgy**.<br/>The full package name is displayed when a package is deployed by using Visual Studio or the command `xbapp deploy`. A complete list of full package names and AUMIDs for the registered apps on a devkit can be obtained by using the command `xbapp list`. |
| /X[:]*address[+&lt;accesskey>]* | -  Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>-  If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used. <br/> - Use the *accesskey* string to provide console access only to those people who have the access key. <br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md).<br/> |
| /LC | Specify the locale code. Used to override the default locale code |

[Return to the top of this article.](./xbapp.md)  

<a id="xbapp_update"></a>

### xbapp update  

On a console, updates a specified package with the package that's on the local development PC.  

<table>
<tr><td><b>xbapp update</b> [/l] [/a] [/m] <i>&lt;PackagePath &#124; uri></i> [/p &lt;PackagePath>] [/tm] [/X[:]<i>address[+&lt;accesskey>]</i>] [/ApplyEKBID &#124; EKBID]</td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| /l | Installs to the launch marker. |
| /a | Advertises the update at the XVC path or URI provided as *available* to the console, simulating its availability via Xbox services. The command runs actively at the command prompt until canceled (for example, via **Ctrl+c**) or the console streams the update to completion. |
| /m | Advertises the update at the XVC path or URI provided as *mandatory* to the console, simulating its availability via Xbox services. The command runs actively at the command prompt until canceled (for example, via **Ctrl+c**) or the console streams the update to completion. The presence of a mandatory content update prevents a user from using an app or a title until the content update has been accepted. The user is automatically prompted to take this update when the app or title is launched. |
| /ApplyEKBID | Specify that after registration, the EKBID, and ContentId override values specified in the MicrosoftGame.config file should be applied. |
| *&lt;PackagePath &#124; uri>* | *PackagePath* is the local file or the optical disk drive path to the package. *uri* is the HTTP URI to the package. |
| /p &lt;PackagePath> | The local file or the optical disk drive path to the cache package used to simulate a day-one update. |
| /tm | Prints a summary of the transfer-performance metrics after all files are transferred. |
|/X[:]*address[+&lt;accesskey>]* | -  Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>-  If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used. <br/> - Use the *accesskey* string to provide console access only to those people who have the access key. <br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md).<br/> |
| /LC | Specify the locale code. Used to override the default locale code |

* The **update** command will overwrite the package data.  

  Examples:  

  ```cmd
    xbapp update c:\\mypackage.1.1.xvc

    xbapp update http:\\\\server\\mypackage.1.1.xvc /p:c:\\mypackage.1.0.xvc  
  ```

* For the update command to work, the original package and the *update* package must both have been built by using the `/lt` [makepkg.exe](../../../features/common/packaging/deployment/makepkg.md) switch, and the same content ID must have been specified in the `/contentid` [makepkg.exe](../../../features/common/packaging/deployment/makepkg.md) switch. For details, see [Title packaging, content updates, and streaming-installation testing](../../../features/common/packaging/title-packaging-streaming-install-testing.md).   

* Creating a package and a package update by using different versions of the Microsoft Game Development Kit (GDK) tools might result in an error. The following error message is displayed if **xbapp update** is used, "The package being updated doesn't exist or there's a contentid or encryption mismatch."

  To avoid this issue, use the same version of the Microsoft Game Development Kit (GDK) tools as the version that was used to create the original package and to provision the console and deploy the update (recovery can be the latest version). This issue occurs only on the development side and has no effect on retail.

[Return to the top of this article.](./xbapp.md)

<a id="ID4EN4AE"></a>




<a id="ID4ENCAG"></a>

## Starting, stopping, and suspending apps  

<a id="xbapp_launch"></a>

### xbapp launch  

Launches the specified app if it has been deployed before.  

<table>
  <tr>
    <td><b>xbapp launch</b> [/GameRoot:&lt;GameRoot | Auto>] [/Log:prefix] [/O] [/DeferExecution] [/LogModuleLoads] [/BreakOnSuspendTimeout] [/WaitToExit [:timeoutInSeconds]] &lt;AUMID [launch args] | Unregistered AUMID [launch args] | uri | exe  [launch args]></td>
  </tr>
</table>

| Option | Description |
| ------ | ----------- |
| AUMID | App User Model Id of the application to launch. See "xbapp ids /?" for more information. |
| Unregistered AUMID | A special protocol identifying an unregistered package. This Id is constructed using the following format: unregv2:\\{InstanceId}\\{PackageAlias}\\{AUMID}. Use 'xbapp list /u' to see the available applications which can be launched in this way. |
| URI | - A URI for a registered custom protocol or the title-based protocol that specifies the title to be launched and any arguments to be passed to the title. For example, if your title ID is *12345abcd*, your product could be launched by using the title-based protocol with the URI **ms-xbl-12345abcd://default**. <br/>- Using the URI option mimics launching from a PIN on the dashboard. Developers should use this option to test against test case XR003-20. |
| exe | An executable to run in the game OS. This can be either a remote path on the console or a local path on the development PC. |
| GameRoot | If the executable is not located in the root game folder (the folder containing the MicrosoftGame.config file), then this parameter must be specified to indicate where the root of the game is. 'Auto' may be supplied for local executables to indicate the tools should attempt to traverse the filepath and find the game's root folder automatically. |
| DeferExecution | Launches a title with execution deferred. When a title is launched in this way, the process is created, but the main thread is created in a suspended state. Launching a title with deferred execution is used to profile a title's startup and initialization code by using either [PIX](../pix/pix-capture-from-launch.md) or [xbPerf](./xbperf.md), or to debug functions that are run early in the startup phase such as WinMain. Use the `xbapp continueExecution` verb to continue the execution of a title that has been launched with `DeferExecution`. |
| LogModuleLoads | LogModuleLoads causes module loading to be serialized and printed to any attached debugger to help diagnose missing DLL issues. This will greatly slow down launch times so shouldn't be used for regular iteration. |
| BreakOnSuspendTimeout | Allows the application to break into the debugger if the suspend handler exceeds the allowed timeout value. Without this flag, the suspend timeout is ignored when a debugger is attached. |
| Log | Redirect `stdout` and `stdin` to files on the title scratch. If no prefix is specified, files will be named latest_stdout.txt and latest_stderr.txt. The prefix will be truncated if longer than 32 characters. |
| O | Redirect output to the local console. Any text output to `stdout` or `stderr` from the remote console game process will be redirected to the corresponding local console's `stdout` and `stderr`. /O implies /WaitToExit. |
|WaitToExit [:timeoutInSeconds] | Launches the application and blocks until the title exits.  When the title exits, xbapp will then exit returning the title's exit code. The optional `timeoutInSeconds` argument can be used to force an exit. If the timeout is met before the title exits, "The user specified /WaitToExit timeout was exceeded before the game exited." is returned. |
| FT | Triggers logging of all filepaths accessed. Only for Run-from-PC deployed games. End logging by terminating the game. Launching with '/FT' again will overwrite data gathered from the last '/FT' launch. |
| show [all \| launchResult \| terminateResult \| targetTerminateReason \| exitCode] | - all - will show all results.<br/>- launchResult - the reason the game failed to launch. If this is S_OK the game was launched successfully.<br/>- terminateResult - the reason terminated state was reached. If this is S_OK, termination was reached gracefully via proper PLM flow.<br/>- targetTerminateReason - if available, why termination was targeted, otherwise `S_FALSE`.<br/>- exitCode - exit code that was returned by the game on process exit. Determines what is shown when the game exits when using WaitToExit argument.<br/> |
| launch args | Valid for launch activation only. These args are passed to the app in the activation event. They apply only when the AUMID or EXE is used to specify the title to be launched. When a URI is used, additional parameters are appended to the URI. |
| /X[:]*address[+&lt;accesskey>]* | -  Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>- If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used.<br/>- Use the *accesskey* string to give console access only to those people who have the access key.<br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md).<br/> |
| /LC | Specify the locale code. Used to override the default locale code |

[Return to the top of this article.](./xbapp.md)  

<a id="xbapp_suspend"></a>

### xbapp suspend  

Forces an immediate suspension of a package. This is usually deferred in retail. This command blocks until the package has reached the suspended state.  

<table>
  <tr><td><b>xbapp suspend</b> [/X[:]<i>address[+&lt;accesskey>]</i>] <i>[package_full_name]</i></td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| /X[:]*address[+&lt;accesskey>]* | - Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>- If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used.<br/>- Use the *accesskey* string to provide console access only to those people who have the access key.<br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md). |
| *package_full_name* | The app's full package name, such as **mygame_1.0.0.0_neutral__r9wapr0zzdgy**. If this parameter isn't provided, the active title is suspended. The full package name is displayed when a package is deployed by using Visual Studio or the command `xbapp deploy`. A complete list of full package names and AUMIDs for the registered apps on a devkit can be obtained by using the command `xbapp list`. |
| /LC | Specify the locale code. Used to override the default locale code |

* Using **xbapp.exe suspend {PackageFullName}** on a running title activates the default Home app, causing the title to be constrained and not visible. The title will then be suspended.

* Additional key points for using the **xbapp suspend** command:  

  *  If a title is suspended by using **xbapp.exe suspend**, it can be resumed by using **xbapp.exe resume**, by selecting the title's tile from **Home**, or by using voice commands and saying "Xbox go to".

  *  If the title hasn't rendered its first frame, calling **xbapp.exe suspend** will fail with an error indicating the title can't be suspended yet. Ensure the title has rendered to properly use **xbapp.exe suspend**.

  *  When you launch a title from Visual Studio with the debugger attached (F5), the package is automatically marked for debugging. When debugging ends, the package is marked as `nodebug`.

 [Return to the top of this article.](./xbapp.md)   

<a id="xbapp_resume"></a>

### xbapp resume  

Resumes all processes in the specified package.  

<table>
<tr><td><b>xbapp resume</b> [/X[:]<i>address[+&lt;accesskey>]</i>] [/N] <i>[package_full_name]</i></td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| /X[:]*address[+&lt;accesskey>]* | -  Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>-  If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used. <br/> - Use the *accesskey* string to provide console access only to those people who have the access key. <br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md). |
| *package_full_name* | The app's full package name, such as **mygame_1.0.0.0_neutral__r9wapr0zzdgy**. If this parameter isn't provided, the active title is resumed. The full package name is displayed when a package is deployed by using Visual Studio or the command `xbapp deploy`. A complete list of full package names and AUMIDs for the registered apps on a devkit can be obtained by using the command `xbapp list`. |
| /LC | Specify the locale code. Used to override the default locale code |

[Return to the top of this article.](./xbapp.md)   

<a id="xbapp_terminate"></a>

### xbapp terminate  

Terminates all processes in the specified package. To simulate the proper termination sequence that a console performs, always suspend the package for at least one second before terminating it. Immediate termination is a non-standard flow that shouldn't be used for test scenarios.   

<table>
<tr><td><b>xbapp terminate</b> [/full] [/X[:]<i>address[+&lt;accesskey>]</i>] <i>[package_full_name]</i></td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| /full | This parameter causes the Title OS to be shut down. When FastIterationMode is on, the Title OS doesn't shut down when your game is terminated. Use **/full** to shut down both your game and the Title OS. |
| /X[:]*address[+&lt;accesskey>]* | -  Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>-  If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used. <br/> - Use the *accesskey* string to give console access only to those people who have the access key. <br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md). |
| *package_full_name* | The app's full package name, such as **mygame_1.0.0.0_neutral__r9wapr0zzdgy**. If this parameter isn't provided, the active title is queried. The full package name is displayed when a package is deployed by using Visual Studio or the command `xbapp deploy`. A complete list of full package names and AUMIDs for the registered apps on a devkit can be obtained by using the command `xbapp list`. |
| /LC | Specify the locale code. Used to override the default locale code |

[Return to the top of this article.](./xbapp.md)   

<a id="xbapp_constrain"></a>

### xbapp constrain  

Activates the default Home app, putting the specified title into constrained mode, for testing.     

<table>
<tr><td><b>xbapp constrain</b> [/X[:]<i>address[+&lt;accesskey>]</i>] <i>[package_full_name]</i></td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| /X[:]*address[+&lt;accesskey>]* | -  Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>-  If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used. <br/> - Use the *accesskey* string to provide console access only to those people who have the access key. <br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md).<br/> |
| *package_full_name* | The app's full package name, such as **mygame_1.0.0.0_neutral__r9wapr0zzdgy**. If this parameter isn't provided, the active title is constrained. The full package name is displayed when a package is deployed by using Visual Studio or the command `xbapp deploy`. A complete list of full package names and AUMIDs for the registered apps on a devkit can be obtained by using the command `xbapp list`. |
| /LC | Specify the locale code. Used to override the default locale code |

[Return to the top of this article.](./xbapp.md)   

<a id="xbapp_unconstrain"></a>

### xbapp unconstrain  

Returns the specified title to the running state with full access to resources.    

<table>
<tr><td><b>xbapp unconstrain</b> [/X[:]<i>address[+&lt;accesskey>]</i>] <i>[package_full_name]</i></td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| /X[:]*address[+&lt;accesskey>]* | -  Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>-  If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used. <br/> - Use the *accesskey* string to provide console access only to those people who have the access key. <br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md). |
| *package_full_name* |  The app's full package name, such as **mygame_1.0.0.0_neutral__r9wapr0zzdgy**. If this parameter isn't provided, the active title is unconstrained. The full package name is displayed when a package is deployed by using Visual Studio or the command `xbapp deploy`. A complete list of full package names and AUMIDs for the registered apps on a devkit can be obtained by using the command `xbapp list`. |
| /LC | Specify the locale code. Used to override the default locale code |

[Return to the top of this article.](./xbapp.md)     

<a id="xbapp_lastgamedetails"></a>

### xbapp lastgamedetails

Retrieves some details about the last game that ran, including the name, OS version, and exit code

<table>
<tr><td><b>xbapp lastgamedetails</b> [/X[:]<i>address[+&lt;accesskey>]</i>]</td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| /X[:]*address[+&lt;accesskey>]* | -  Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>-  If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used. <br/> - Use the *accesskey* string to provide console access only to those people who have the access key. <br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md). |
| /LC | Specify the locale code. Used to override the default locale code |

[Return to the top of this article.](./xbapp.md)     


<a id="xbapp_continueexecution"></a>

### xbapp continueexecution  

Continues the execution of a title that's launched with the **/deferExecution** option to **xbapp** launch.

<table>
<tr><td><b>xbapp continueexecution</b> [/X[:]<i>address[+&lt;accesskey>]</i>]</td></tr>
</table>


| Option | Description |
| ------ | ----------- |
| /X[:]*address[+&lt;accesskey>]* | -  Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>-  If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used. <br/> - Use the *accesskey* string to provide console access only to those people who have the access key. <br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md).<br/> |
| /LC | Specify the locale code. Used to override the default locale code |

[Return to the top of this article.](./xbapp.md)     

<a id="xbapp_save"></a>

### xbapp save  

Saves the state of a running title as part of a [Quick Resume](../../../gdk-dev/overviews/quick-resume-guidance-for-developers.md). Saved Quick Resume states can be restored using [xbapp restore](#xbapp_restore). States created using the **/State** parameter can be restored multiple times and can be moved between consoles. These states can be managed using [xbapp quickresume](#xbapp_quickresume). States created without using the **/State** parameter can only be restored once, and are deleted from the console after being restored. This behavior matches that of Quick Resume on a retail console.

<table>
  <tr><td><b>xbapp save</b> [/X[:]<i>address[+&lt;accesskey>]</i>] [AUMID] [/State:&lt;state_name>] </td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| /X[:]*address[+&lt;accesskey>]* | - Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>- If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used.<br/>- Use the *accesskey* string to provide console access only to those people who have the access key.<br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md). |
| AUMID | App User Model ID of the application to save. See `xbapp ids /?` for more information.  If no AUMID is supplied, the state for the currently running title is saved. |
| /State:&lt;state_name> | Creates a named Quick Resume state that can be moved between consoles and restored multiple times. Use 'xbapp quickresume' to move a named state between consoles. Use 'xbapp restore' to restore the named state. |
| /LC | Specify the locale code. Used to override the default locale code |

## Examples for xbapp save  

Saves a Quick Resume state for the VehicleGame title.

```
xbapp save VehicleGame_a78hwt03br9rj!AppVehicleGameDevelopment
```

Saves a Quick Resume state for the VehicleGame title and assigns it a name.

```
xbapp save VehicleGame_a78hwt03br9rj!AppVehicleGameDevelopment /State:Dec09_Build
```

[Return to the top of this article.](./xbapp.md) 

<a id="xbapp_restore"></a>

### xbapp restore  

Restores a Quick Resume state previously saved with [xbapp save](#xbapp_save).  

Several aspects of the console environment into which a title is restored must match the environment from which the title was saved. Specifically:

* Console type (Xbox Series X or Xbox Series S). Restoring a state on an Xbox Series X that was created on an Xbox Series S isn't supported, for example.
* Packaging method (loose file or packaged). Saving a loose file build and then attempting to restore it on a console that has a packaged build of the same title (or vice versa) isn't supported.
* Title build. Both the 'save' and 'restore' consoles must have the same build of the title installed. For packaged builds, the system checks the package's information as reported by [packageutil's info command](../../../features/common/packaging/deployment/packageutil.md) during restore. If the information doesn't match that in the saved state, the restore fails. For a loose file build, the system ensures that no files have changed, by default. If a file has changed, the restore fails. Diagnostic information describing which files changed between the two builds is displayed in both [xbWatson](../xbWatson/xbwatson.md) and [Visual Studio's system monitor](../visualstudio/xbox-system-monitor.md). For loose file builds, the consistency checks can be relaxed using the **/Validate** option. Relaxing the consistency checks might result in unexpected errors if title binaries or content has changed.
* Files on title scratch. For both loose and packaged builds, the system ensures that no files have changed, by default. This check can be relaxed using the **/Validate** option.
* The [Profiling Mode](../../../features/console/memory/system-memory-tooling.md) setting must match.
* The 'save' and 'restore' consoles must be in the same [Console Mode](../archive/console-modes-toc.md).
* The version of the recovery must be the same on the 'save' and 'restore' consoles.

States created using the **/State** parameter to [xbapp save](#xbapp_save) can be saved on one console and restored on a different console, if desired.  

<table>
  <tr><td><b>xbapp restore</b> [/X[:]<i>address[+&lt;accesskey>]</i>] AUMID [/State:&lt;state_name>] [/Validate:&lt;none | readonly | full>] [/CreateMissing] </td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| /X[:]*address[+&lt;accesskey>]* | - Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>- If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used.<br/>- Use the *accesskey* string to provide console access only to those people who have the access key.<br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md). |
| AUMID | App User Model ID of the application to launch. See `xbapp ids /?` for more information. |
| /State:&lt;state_name> | The name of the Quick Resume state to be restored.  These states are created by using the '/State' parameter to 'xbapp save' |
| /Validate:&lt;none \| readonly \| full> | Specifies the validation level for loose files on restore. Each open file is checked to make sure the CreateTime, LastWriteTime, FileSize, and Attributes match.<br/>- none. No files are checked for consistency, but the files must still exist. Using this option might cause unexpected errors if content has changed.<br/>- readonly. All files opened read-only are checked for consistency. This is the default for named Quick Resume states created using the `/State` parameter to `xbapp save`.<br/>- full. All open files are checked for consistency. This is the default for Quick Resume states that haven't been assigned a name using the '/State' parameter to 'xbapp save. |
| /CreateMissing | Creates an empty file on title scratch for every scratch file that was open at the time of the save, but isn't present at the time of the restore. This flag enables a restore to succeed if the title expects a log file to exist on the scratch drive, for example. Only files at the top level of the directory structure are recreated. Files in subdirectories do no get recreated. |
| /LC | Specify the locale code. Used to override the default locale code |

## Examples for xbapp restore

Restores a Quick Resume state for the VehicleGame title.

```
xbapp restore VehicleGame_a78hwt03br9rj!AppVehicleGameDevelopment
```

Restores a named Quick Resume state for the VehicleGame title.

```
xbapp restore VehicleGame_a78hwt03br9rj!AppVehicleGameDevelopment /State:Dec09_Build
```

Restores a named Quick Resume state for the VehicleGame title. Only readonly files are checked for consistency and any missing files on the title scratch drive are recreated.

```
xbapp restore VehicleGame_a78hwt03br9rj!AppVehicleGameDevelopment /State:Dec09_Build /Validate:readonly /CreateMissing
```

[Return to the top of this article.](./xbapp.md) 

<a id="xbapp_quickresume"></a>

### xbapp quickresume  

Manages named Quick Resume states. Named states are created using the `/State` parameter to [`xbapp save`](#xbapp_save). Use `xbapp quickresume` to copy named states between consoles, query the states for detailed information, and to rename or and delete states.

Only one of `/Deploy`, `/Retrieve`, `/Query`, `/Delete`, `/List`, or `/Rename` can be specified on a single command line.

<table>
  <tr><td><b>xbapp quickresume</b> [/X[:]<i>address[+&lt;accesskey>]</i>] [/Deploy &lt;local_file state_name>] | [/Retrieve &lt;state_name local_file>] |  [/Query &lt;local_file>] | [/Delete &lt;state_name>] | [/List &lt;[state_name]> /v] | [/Rename &lt;state_name new_statename>]</td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| /X[:]*address[+&lt;accesskey>]* | - Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>- If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used.<br/>- Use the *accesskey* string to provide console access only to those people who have the access key.<br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md). |
| /Deploy:&lt;local_file_name state_name> | Deploys the specified local Quick Resume file to the console and assigns it the supplied state name. |
| /Retrieve:&lt;state_name local_file_name> | Retrieves the specified named Quick Resume state from the console and saves it to the supplied local file. |
| /Query:&lt;local_file_name> | Lists verbose information about a local named Quick Resume file. |
| /Delete:&lt;state_name> | Deletes the specified Quick Resume state from the console. |
| /List:&lt;[state_name>] | Lists all named Quick Resume states on the devkit. Add /v or specify a state name to list verbose information. |
| /Rename:&lt;state_name new state_name> | Renames the specified state |
| /LC | Specify the locale code. Used to override the default locale code |

## Examples for xbapp quickresume

Copies a Quick Resume state from the console to the development PC.

```
xbapp quickresume /Retrieve Dec09_Build Dec09_Build.qrstate
```

Deploys a locally saved Quick Resume state from a development PC to a console.

```
xbapp quickresume /x:10.159.14.89 /Deploy Dec09_Build.qrstate Dec09_Build
```

Display verbose data about a saved Quick Resume state on a console.

```
xbapp quickresume /List:Dec09_Build

output:

State: Dec09_Build
    PackageFullName: VehicleGame_1.0.0.0_neutral__a78hwt03br9rj
    Description: (null)
    PackageBuildId: {EB06360B-A74D-4A88-8B03-E43DCFB09D17}
    RecoveryVersion: 10.0.22621.3241
    SystemType: Dante
    ConsoleMode: AnacondaProfiling
    ProfilingMode: Off
    Deploy Type: NonPackaged
    Deploy Drive: Development
UserNames:
    2 Dev 685354025
```

[Return to the top of this article.](./xbapp.md) 

<a id="xbapp_applyconfig"></a>

### xbapp applyconfig  

Starts or restarts a Game OS with the settings that were specified by *osIdentifier*.

<table>
    <tr><td><b>xbapp applyconfig</b> [/X[:]<i>address[+&lt;accesskey>]</i>] <i>osIdentifier</i></td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| *osIdentifier* | The OS settings to be used and the OS to be started. This identifier can be one of the following: <br/>-  A path to a MicrosoftGame.config file that contains the four-part number of the OS version to be started<br/>- A path to a GameOs.xvd<br/>- A path to a directory that contains one or both of these files<br/>- The four-part version number of the OS to be started<br/>If this parameter isn't provided, the most recently used Game OS is started. Examples of valid identifiers:<br/>- D:\MyGame<br/>- \\MyDevPC\share\MyGame\microsoftgame.config<br/>- xd:\Titles\MyGamePFN\GameOs.xvd<br/>- 10.0.18236.1002 |
| /X[:]*address[+&lt;accesskey>]* | -  Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>-  If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used. <br/> - Use the *accesskey* string to provide console access only to those people who have the access key. <br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md). |
| /LC | Specify the locale code. Used to override the default locale code |

[Return to the top of this article.](./xbapp.md)     

<a id="xbapp_queryconfig"></a>   

### xbapp queryconfig  

Prints the four-part version number of the running Game OS. If no Game OS is running, it prints an error.

<table>
    <tr><td><b>xbapp queryconfig</b> [/X[:]<i>address[+&lt;accesskey>]</i>]</td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| /X[:]*address[+&lt;accesskey>]* | -  Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>-  If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used. <br/> - Use the *accesskey* string to provide console access only to those people who have the access key. <br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md). |
| /LC | Specify the locale code. Used to override the default locale code |

[Return to the top of this article.](./xbapp.md)     

<a id="xbapp_querygameos"></a>   

### xbapp querygameos 

Checks the execution status of the Game OS.

<table>
    <tr><td><b>xbapp querygameos</b> [/X[:]<i>address[+&lt;accesskey>]</i>]</td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| /X[:]*address[+&lt;accesskey>]* | -  Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>-  If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used. <br/> - Use the *accesskey* string to provide console access only to those people who have the access key. <br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md).<br/> |
| /LC | Specify the locale code. Used to override the default locale code |

[Return to the top of this article.](./xbapp.md)     

<a id="ID4E22AG"></a>

<a id="xbapp_setdefaultapp"></a>

### xbapp setdefaultapp  

Sets the AUMID of the app to be launched when an activation request is received for a specific title ID. When a game is launched from the shell or by another app, the default AUMID is used. However, when a title calls [XLaunchNewGame](../../../reference/system/xgame/functions/xlaunchnewgame.md), this default value is temporarily overridden with the AUMID of the currently running version of the title to ensure that the same version is launched on restart.   

<table>
<tr><td><b>xbapp setdefaultapp</b> <i>&lt;titleid></i> <i>&lt;AUMID></i> [/X[:]<i>address[+&lt;accesskey>]</i>]</td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| *&lt;titleid>* | The title ID scheme whose defaults are to be changed. |
| *&lt;AUMID>* | The Application User Model ID of the app to be launched when an activation request is received for the specified title ID. If the AUMID isn't specified at the time an activation request is received, the system notifies the currently running app that matches the title ID. If no running app has that title ID, the first app found for that title ID is launched. |
| /X[:]*address[+&lt;accesskey>]* | -  Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>-  If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used. <br/> - Use the *accesskey* string to provide console access only to those people who have the access key. <br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md). |
| /LC | Specify the locale code. Used to override the default locale code |

Examples:  

```
xbapp setdefaultapp A1A2A3A4 MyApplication_8wekyb3d8bbwe!App_Debug
xbapp setdefaultapp A1A2A3A4  
```

[Return to the top of this article.](./xbapp.md)   

## Configuring overlay folders  

<a id="xbapp_overlayfolder"></a>

### xbapp overlayfolder  

Adds an overlay folder for a game that's already registered on the devkit.  

<table>
<tr><td><b>xbapp overlayfolder</b> [/R | <i>PackageFullName</i> [/r] [/l]]   <i>[Destination_Path]</i> [/X[:]<i>address[+&lt;accesskey>]</i>]</td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| *PackageFullName* | The full package name of the app that's installed on the console, such as **mygame_1.0.0.0_neutral__r9wapr0zzdgy**. |
| */r* | Resets the current overlay folder for the specified PFN. This creates the appearance that no overlay folder has ever been set for that PFN. |
| */R* | Resets the current overlay folder for all PFNs on the devkit. This creates the appearance that no overlay folder has ever been set for any of the PFNs. |
| */l* | Lists the current overlay folder for the specified PFN. |
| *Destination_Path* | The location of the overlay folder. Examples of valid destination paths:<br>Example 1: <code> xD:\overlay </code>   The path to overlay folder on the scratch drive of the devkit. <br> Example 2: <code> \\\MyDevPC\share\MyGame\ </code>   The UNC network path where overlay files are stored. <br> Example 3: <code> c:\MyGame\ </code>   The local file system's path where overlay files are stored. <br> If you're adding a Destination_Path that's either a UNC network path or an XBTP path, you must perform the associated steps for configuring security. For more information, see the Security considerations section of [Debugging with overlay folders](../../../gdk-dev/console-dev/debug/overviews/debugging-with-overlay-folders.md). |
| /X[:]*address[+&lt;accesskey>]* | -  Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>-  If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used. <br/> - Use the *accesskey* string to provide console access only to those people who have the access key. <br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md). |
| /LC | Specify the locale code. Used to override the default locale code |

[Return to the top of this article.](./xbapp.md)  

<a id="xbapp_setekbid"></a>

### xbapp setekbid  

Sets the EKBID for a package.

<table>
<tr><td><b>xbapp setekbid</b> <i>PackageFullName or AUMID</i> <i>EKBID</i> [/X[:]<i>address[+&lt;accesskey>]</i>]</td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| *PackageFullName* | The full package name of the app that's installed on the console, such as **mygame_1.0.0.0_neutral__r9wapr0zzdgy**. |
| *EKBID* | The EKBID to be set for the specified package. |
| /X[:]*address[+&lt;accesskey>]* | -  Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>-  If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used. <br/> - Use the *accesskey* string to provide console access only to those people who have the access key. <br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md).<br/> |
| /LC | Specify the locale code. Used to override the default locale code |

[Return to the top of this article.](./xbapp.md)  

<a id="xbapp_getekbid"></a>

### xbapp getekbid  

Gets the EKBID for a package.  

<table>
<tr><td><b>xbapp getekbid</b> <i>PackageFullName or AUMID</i> [/X[:]<i>address[+&lt;accesskey>]</i>]</td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| *PackageFullName* | The full package name of the app that's installed on the console, such as **mygame_1.0.0.0_neutral__r9wapr0zzdgy**. |
| /X[:]*address[+&lt;accesskey>]* | -  Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>-  If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used. <br/> - Use the *accesskey* string to provide console access only to those people who have the access key. <br/>- Set the access key by using the command `xbconfig accesskey=your-key`, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md).<br/> |
| /LC | Specify the locale code. Used to override the default locale code |

[Return to the top of this article.](./xbapp.md)   

<a id="remarks"></a>

## Remarks  

Use **xbapp** to launch and deploy apps on a remote console and to trigger PLM events for those apps.   

<a id="ID4EW5AG"></a>

## See also  

[Command-line tools](../tools\tools-pc\commandlinetools/gr-commandlinetools-toc.md)

[XTF transport errors](./xtf-transport-errors.md)

[Connect (xbconnect.exe)](./xbconnect.md)

[Execute (xbrun.exe)](./xbrun.md) 



