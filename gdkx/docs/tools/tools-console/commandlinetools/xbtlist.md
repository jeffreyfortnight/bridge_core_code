---
author: aablackm
title: "Process list (xbtlist.exe)"
description: "Lists the processes that are running on a remote console."
ms.assetid: c68b74b2-006c-037c-f284-15b0eff6512b
kindex:
- Process list (xbtlist.exe)
- process list, remote
- shut down, remote
- xbtlist.exe
- tools options, remote process list
ms.topic: article
edited: '09/16/2020'
ms.date: '08/01/2022'
permissioned-type: private
---

# Process list (xbtlist.exe)

Use this tool to list the processes that are running on a remote console.

<table>
<tr><td><b>xbtlist</b> [/X[:]<i>address[+&lt;accesskey>][/title]</i>]</td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| /X[:]*address[+&lt;accesskey>][/title]* | - Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>- If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used.<br/>- Use the *accesskey* string to provide console access only to those people who have the access key.<br/>-  Set the access key by using the command **xbconfig****accesskey=your-key**, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md).<br/>- To get the process list for the `exclusive` partition, specify **/X/title**. |
| /LC | Specify the locale code. Used to overide the default locale code |


<a id="ID4EWB"></a>

## See also  

[Command-line tools](../tools\tools-pc\commandlinetools/gr-commandlinetools-toc.md)  

[XTF transport errors](./xtf-transport-errors.md)  

[Connect (xbconnect.exe)](./xbconnect.md)  



