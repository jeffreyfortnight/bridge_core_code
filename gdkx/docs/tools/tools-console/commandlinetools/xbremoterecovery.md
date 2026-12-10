---
author: aablackm
title: "Remote recovery (xbremoterecovery.exe)"
description: "Initiates an update on a console."
ms.assetid: 9b6dce16-7e1a-8dab-0c88-c3396d5585d2
kindex:
- Remote recovery (xbremoterecovery.exe)
- xbremoterecovery.exe
- remote recovery
- recovery, remote
- Xbox services, Remote recovery (xbremoterecovery.exe)
- Xbox services, remote recovery
- Xbox services, recovery
ms.topic: article
edited: '09/14/2020'
ms.date: '08/01/2022'
permissioned-type: private
---

# Remote recovery (xbremoterecovery.exe)  

Use this tool to initiate a system update on Xbox One family consoles and Xbox Series consoles. This tool allows for acquiring system updates from a local PC destination, Xbox services or a custom CDN. This tool provides the following subcommands and functions.  

<table> 
<tr> <th>Command</th> <th>Description</th> </tr>
<tr> <td> <a href="#xbremoterecovery_install">xbremoterecovery install</a> </td> <td> Installs a Live system update by downloading data from the PC. Xbox services must authorize the console to install the update. </td> </tr>
<tr> <td> <a href="#xbremoterecovery_live">xbremoterecovery live</a> </td> <td> Installs a Live system update by downloading data from the cloud. Requires that Xbox services authorizes the console to install the update. </td> </tr>
<tr> <td> <a href="#xbremoterecovery_getversion">xbremoterecovery getversion</a> </td> <td> Retrieves the version number that's associated with the system software that's currently running on the console. </td> </tr>
<tr> <td> <a href="#xbremoterecovery_getversionid">xbremoterecovery getversionid</a> </td> <td> Retrieves the version ID that's associated with the system software that's currently running on the console. </td> </tr>
<tr> <td> <a href="#xbremoterecovery_resetresume">xbremoterecovery resetresume</a> </td> <td> Clears in-progress updates so that the next attempt starts a new update. </td> </tr>
</table>
 
<a id="ID4EUC"></a>

<a id="xbremoterecovery_install"></a>

## xbremoterecovery install  
  
Installs a Live system update by downloading data from the PC. Xbox services must authorize the console to install the update.  
 
<table>
<tr><td><b>xbremoterecovery install </b><i>update_path</i> [/factoryreset[:VALUE] ] [/log] [/noidletimeout] [/xblsandbox:VALUE] [/provision:&lt;path to xbProvision manifest>] [/savehostname] [/sethostname:NAME] [/X[:]<i>address[+&lt;accesskey>]</i>]</td></tr>
</table>
 
| Option | Description |
| ------ | ----------- |
| *update_path* | The path to a directory that contains the data files for the system update. <br>For example, system.xvd, host.xvd, updater.xvd, and update.ini. |
| /factoryreset[:VALUE] | Force a reset of all settings and internal storage.<br/>**No value** - Performs a full reset of all settings and content to their default state.<br/>**savesettings** - Preserves settings during the factory reset. |
| /log | Generates content that's suitable for a log file. |
| /noidletimeout | Disables the idle shutdown timer. This is useful for testing a scenario where the user would never want the console to turn itself off due to inactivity. |
| /xblsandbox:VALUE | Overrides the default sandbox. This is especially useful the first time that a console is set up because every console starts in the RETAIL sandbox, which isn't practical for Development Kits. This switch must be used the first time that a dev kit is recovered to ensure that it goes to the correct sandbox. |
| /savehostname | Use this option when downgrading a build and you want to preserve the hostname of the console. Using this option with /factoryreset will preserve the hostname. |
| /sethostname:NAME | Similar to /savehostname, but will overwrite the hostname with the provide NAME. |
| /X[:]*address[+&lt;accesskey>]* | - Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>- If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used. <br/>- Use the *accesskey* string to provide console access only to those people who have the access key. <br/>- Set the access key by using the command **xbconfig** **accesskey=your-key**, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md). |

[Return to the top of this topic.](./xbremoterecovery.md)  

<a id="xbremoterecovery_live"></a>

## xbremoterecovery live  

Installs a Live system update by downloading data from the cloud. Requires that Xbox services authorizes the console to install the update.  

<table>
<tr><td><b>xbremoterecovery live [VERSIONID] [/cdnoverride:VALUE]</b></td></tr>
</table>


<table>
<tr><th>Option</th><th>Description</th></tr>

<tr><td>VERSIONID</td><td> Exact version ID to install, in the form x.x.xxxx.x.xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx. <br>If a developer console is configured for manual updates, then VERSIONID is a required parameter. Otherwise, omitting this parameter will update to the most recent version available for its System Update Group. <br>The VERSIONID value can be determined in one of the following ways: <br>1. Inspect the update.ini file in a recovery .zip that you have downloaded from <a href="https://aka.ms/gdkdl">https://aka.ms/gdkdl</a>. For example, this is the version ID for the March 2021 QFE 1 recovery update: <br><code>VersionId=10.0.19041.6737.31cedb80-46ab-407b-b277-1c67bd056f4c</code> <br>2. Running <code>xbremoterecovery.exe</code> with the <code>getversionid</code> command line switch.</td></tr>

<tr>

<td>/cdnoverride:VALUE</td>

<td>Override the CDN value returned by Xbox services, with a custom CDN endpoint.<br>
Supplying the VERSIONID parameter is encouraged when using this option.<br>
The full path to all update files will need to be as follows:<br>
<code>|----- CDN override value ----|-------------- Version ID of the build -------------| Flat directory of update files |</code><br>
<code><!-- TODO: Replace placeholder URL: http://example.com/xboxupdates/10.0.19041.6288.afaf9289-dc86-45ab-9515-02554081a1e8/*</code> -->
</td>

</tr>

</table>

 [Return to the top of this topic.](./xbremoterecovery.md)   

<a id="xbremoterecovery_getversion"></a>

## xbremoterecovery getversion  

Retrieves the version number that's associated with the system software that's currently running on the console.  

<table>
<tr><td><b>xbremoterecovery getversion </b></td></tr>
</table>

[Return to the top of this topic.](./xbremoterecovery.md)  
  
<a id="xbremoterecovery_getversionid"></a>

## xbremoterecovery getversionid  

Retrieves the version ID that's associated with the system software that's currently running on the console. This ID can be used as the VERSIONID value when running the <a href="#xbremoterecovery_live">xbremoterecovery live</a> command.  

<table>
<tr><td><b>xbremoterecovery getversionid </b></td></tr>
</table>

[Return to the top of this topic.](./xbremoterecovery.md)  
  
<a id="xbremoterecovery_resetresume"></a>

## xbremoterecovery resetresume  

Clears in-progress updates so that the next attempt starts a new update.  
  
<table>
<tr><td><b>xbremoterecovery resetresume </b></td></tr>
</table>

In some cases, recovery fails but leaves this flag set to indicate that an update is in progress. This switch clears this flag so that subsequent updates are allowed to proceed. Optionally, restart the console to clear this flag.  

[Return to the top of this topic.](./xbremoterecovery.md)  
  
<a id="ID4ENBAC"></a>

## See also  

[Command-line tools](../tools\tools-pc\commandlinetools/gr-commandlinetools-toc.md)  

[XTF transport errors](./xtf-transport-errors.md)  

[Connect (xbconnect.exe)](./xbconnect.md)




