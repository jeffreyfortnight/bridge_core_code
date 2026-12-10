---
author: aablackm
title: "Provision (xbprovision.exe)"
description: "Manages provisioned Game OS files on a console. This tool can also do custom console provisioning."
ms.assetid: a64fbd55-f6d2-ebe8-d7b0-e0bd080228d3
kindex:
- Provision (xbprovision.exe)
- xbprovision.exe
- provisioning, xbprovision.exe
ms.topic: article
edited: '09/10/2020'
ms.date: '08/01/2022'
permissioned-type: private
---

# Provision (xbprovision.exe)

Use this tool to manage provisioned Game OS files on a console and perform custom provisioning on a console.

<table>
<tr><td><b>xbprovision </b><i>command</i> [/X[:]<i>address[+&lt;accesskey>]</i>]</td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| *command* | Specifies the provisioning command to be executed. This option supports the commands that are shown in the following table.<br/>**add [filepath] /fallback** - Adds a Game OS that's specified by [filepath] to the cache on the console<br/>**remove [four_part_version] [/f]** - Removes the Game OS that's specified by [four_part_version], such as 10.0.18230.1003, from the cache on the console<br/>**list** - Lists any currently cached Game OS versions on the console by four-part version |
| /F | An optional flag to force a remove operation. If a cache file is in use, this might terminate the running title. |
| /fallback | An optional flag to add or replace the fallback Game OS instead of adding the Game OS to the regular cache. This automatically restarts the console to take effect. |
| /X[:]*address[+&lt;accesskey>][/title]* | - Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>- If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used.<br/>- Use the *accesskey* string to provide console access only to those people who have the access key.<br/> Set the access key by using the command **xbconfig** **accesskey=your-key**, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md). |
| /LC | Specify the locale code. Used to overide the default locale code |


## See also  

[Command-line tools](../tools\tools-pc\commandlinetools/gr-commandlinetools-toc.md)  

[XTF transport errors](./xtf-transport-errors.md)  

[Connect (xbconnect.exe)](./xbconnect.md)  



