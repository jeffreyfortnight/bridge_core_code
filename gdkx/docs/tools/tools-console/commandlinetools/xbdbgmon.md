---
author: aablackm
title: "Debug string monitoring (xbdbgmon.exe)"
description: "Streams OutputDebugString function calls from one or more processes on a Development Kit."
ms.assetid: 31752a02-11c9-feda-5e5b-0ee0fe69c7dd
kindex:
- Debug string monitoring (xbdbgmon.exe)
- xbdbgmon.exe
ms.topic: article
edited: '09/09/2020'
ms.date: '08/01/2022'
permissioned-type: private
---

# Debug string monitoring (xbdbgmon.exe)

Use this tool to stream [OutputDebugString function](https://docs.microsoft.com/windows/win32/api/).aspx) calls from one or more processes on a Development Kit.  

<table>
<tr><td><b>xbdbgmon </b><i>processid [processid ...]</i> [/P] [/t] [/v] [/X[:]<i>address[+&lt;accesskey>]</i>]</td></tr>
</table>

| Option | Description |
| ------ | --------- |
| *processid [processid ...]* | One or more remote processes on the console to be monitored for `OutputDebugString` events. |
| /P | Prepends the process ID to the output string. |
| /t | Streams data from calls to `OutputDebugString` for all processes that are running in the `exclusive` partition without attaching to any of the processes. The connection is maintained across restarts of the `exclusive` partition. |
| /v | Provides verbose output if **/t** is specified. To each output string, verbose output adds information, such as the process, CPU, and thread IDs. |
| /X[:]*address[+&lt;accesskey>]* | - Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>- If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used.<br/>- Use the *accesskey* string to provide console access only to those people who have the access key.<br/>- Set the access key by using the command **xbconfig** **accesskey=your-key**, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md). |
| /LC | Specify the locale code. Used to overide the default locale code |

<a id="remarks"></a>

## Remarks  

Use Ctrl+C to terminate monitoring.  
  
<a id="ID4EFD"></a>

## See also  

 [Command-line tools](../tools\tools-pc\commandlinetools/gr-commandlinetools-toc.md)

 [XTF transport errors](./xtf-transport-errors.md)

 [Connect (xbconnect.exe)](./xbconnect.md)




