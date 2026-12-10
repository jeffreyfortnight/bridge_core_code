---
author: aablackm
title: "Diagnostics information (xbdiaginfo.exe)"
description: "Retrieves settings and other diagnostic information from a console."
ms.assetid: f9f6ccdf-7624-dadc-3e97-d0152f036d2d
kindex:
- Diagnostics information (xbdiaginfo.exe)
- xbdiaginfo.exe
ms.topic: article
edited: '09/09/2020'
ms.date: '08/01/2022'
permissioned-type: private
---

# Diagnostics information (xbdiaginfo.exe)

Use this tool to retrieve settings and other diagnostic information from a console.  

<table>
<tr><td><b>xbdiaginfo</b> [/X[<i>:address</i>] [<i>+accesskey</i>] [/title] ]</td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| /C &lt;host\|system\|title> | Initiates a crash dump on the requested VM(s). Any combination of the three can be requested at once. E.x. '/C Host Title' will perform a crash dump on both the Host OS and Title OS. |
| /S | Skip reporting diagnostic info. |
| /E &lt;filename> | Collect extended boot failure log and write it to the specified file. |
| /L | Used in conjunction with the '/C Title' command. Will cause XBDIAGINFO to only take a local title dump. The type of dump is determined by the value of the CrashDumpType setting. |
| /X[:]*address[+&lt;accesskey>]* | - Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>- If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used.<br/>- Use the *accesskey* string to provide console access only to those people who have the access key.<br/>- Set the access key by using the command **xbconfig** **accesskey=your-key**, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md).<br/>- If you append **/title** to **/X**, after the address or by itself, the partition mapping that's seen by an exclusive app that's running is used. For example, specifying **/X/title xd:** would provide access to the scratch-drive partition of the default console that's visible to the exclusive apps that are running. |
| /LC | Specify the locale code. Used to overide the default locale code |

<a id="ID4END"></a>

## See also  

[Command-line tools](../tools\tools-pc\commandlinetools/gr-commandlinetools-toc.md)  

[XTF transport errors](./xtf-transport-errors.md)  

[Connect (xbconnect.exe)](./xbconnect.md)  



