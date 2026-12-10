---
author: aablackm
title: "Trace (xbtrace.exe)"
description: "Starts and stops detailed tracing on a console."
ms.assetid: acd7fa28-8d9e-4394-d857-198cc35ae1f3
kindex:
- Trace (xbtrace.exe)
- network trace
- network capture
- xbtrace.exe
- netcap
ms.topic: article
edited: '09/18/2020'
ms.date: '08/01/2022'
permissioned-type: private
---

# Trace (xbtrace.exe)

Use this tool to start and stop detailed tracing on a console.  

> [!NOTE]
> The xbtrace.exe command-line tool no longer supports capturing Xbox Services API (XSAPI) traffic. For Microsoft Game Development Kit (GDK) titles, use Fiddler to capture Xbox Live network calls. Then use the Xbox Live Trace Analyzer to analyze the Fiddler trace. For more information, see [Trace Analyzer for reviewing service calls](/gaming/xbox-live/test-release/tools/live-trace-analyzer).  

This tool provides the following subcommands and functions.  

<table> 
<tr> <th>Command</th> <th>Description</th> </tr>
<tr> <td> <a href="#xbtrace_start_netcap">xbtrace start netcap</a> </td> <td>Starts a network trace capture</td> </tr>
<tr> <td> <a href="#xbtrace_stop">xbtrace stop</a> </td> <td>Stops and saves a trace</td> </tr>
<tr> <td> <a href="#xbtrace_log">xbtrace log</a> </td> <td>Collects a log during an event tracing session on the remote console</td> </tr>
</table>

 
<a id="xbtrace_start_netcap"></a>

## Starting a network trace capture  
 
<table>
<tr><td><b>xbtrace </b><i>start</i> <i>tracetype</i> [/X[:]<i>address[+&lt;accesskey>]</i>]</td></tr>
</table>
 
| Option | Description |
| ------ | ----------- |
| *start* | Starts a network trace capture. If a trace is already in progress, <b>xbtrace</b> displays a message to that effect and continues to capture the trace data. |
| *tracetype* | The type of a trace to be started. The following types of traces are available.<br/><br/>**advancedmp** - Advanced multiplayer capture.<br/> Use this type of trace to take advanced multiplayer traces that contain the information that's needed to debug issues in multiplayer sessions. Advanced multiplayer trace sessions automatically collect a network state log when **start** and **stop** are executed. When **stop** is called, all trace files and network state logs are copied to the development PC in a trace session directory. Additional network state logs can be collected during advanced multiplayer trace sessions by using the **log netstate** command. To capture the current state of a multiplayer session, use the following steps. <br/>&nbsp;&nbsp;1. Use **xbTrace start advancedmp** to start a trace.<br/>&nbsp;&nbsp;2. Use **log netstate** to take a snap of the current session at various points of interest.<br/>&nbsp;&nbsp;3. Use **xbtrace stop** to stop the trace.<br/><br/>**netcap** - Network packet capture. |
| /X[:]<i>address[+&lt;accesskey>]</i> | - Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>- If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used.<br/>- Use the *accesskey* string to provide console access only to those people who have the access key.<br/>- Set the access key by using the command **xbconfig** **accesskey=your-key**, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md). |

<a id="xbtrace_stop"></a>

## Stop and save a network trace capture  

<table>
<tr><td><b>xbtrace</b> [<i>stop</i> [etlfile] ] [/X[:]<i>address[+&lt;accesskey>]</i>]</td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| *stop* [etlfile] | Stops and saves the currently running network trace. **etlfile** is an optional file name (with an optional path) for the saved trace data. If you don't specify a file name, the captured data is saved in a file named xbtrace.etl in the current directory. If you specify a file name without a path, the file is saved under the specified name in the current directory. If the file you specify already exists, **xbtrace** displays a message to that effect and continues to capture the trace data. At this time, there's no option to force the file to be overwritten. |
| /X[:]<i>address[+&lt;accesskey>]</i> | - Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>- If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used.<br/>- Use the *accesskey* string to provide console access only to those people who have the access key.<br/>- Set the access key by using the command **xbconfig** **accesskey=your-key**, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md). |

<a id="xbtrace_log"></a>  

## Collect a log during an event tracing session on the remote console  

<table>
<tr><td><b>xbtrace </b><i>log</i><i>logtype</i> [/X[:]<i>address[+&lt;accesskey>]</i>]
</td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| *log* | Collects a log during an event tracing session on the remote console. |
| *logtype* | The log type to be collected. The following log type is available.<br/><br/>**netstate** - Network state<br/><br/>The resulting trace files are placed on the development PC in a directory whose name includes "xbtrace" and a time stamp. |
| /X[:]<i>address[+&lt;accesskey>]</i> | - Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>- If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used.<br/>- Use the *accesskey* string to provide console access only to those people who have the access key.<br/>- Set the access key by using the command **xbconfig** **accesskey=your-key**, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md). |

<a id="remarks"></a>



  

## Example

```
xbtrace start netcap
xbtrace start advancedmp
xbtrace stop
xbtrace stop c:\netcaptemp\netcap.etl
xbtrace stop c:\advancedmptemp
xbtrace log netstate  
```

<a id="ID4E3BAC"></a>

## See also  

[Command-line tools](../tools\tools-pc\commandlinetools/gr-commandlinetools-toc.md)  

[XTF transport errors](./xtf-transport-errors.md)  

[Connect (xbconnect.exe)](./xbconnect.md)  



