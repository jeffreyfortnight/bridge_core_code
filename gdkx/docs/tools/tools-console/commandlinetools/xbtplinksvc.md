---
author: aablackm
title: "Transfer Protocol Service (XbtpLinkSvc.exe)"
description: "Coordinates faster transfers of data between the Xbox console and the development PC."
ms.assetid: 0ec205a2-6169-67f2-3e64-d2b695e525c1
kindex:
- XbtpLinkSvc.exe
- XbtpLinkSvc
ms.topic: article
edited: '09/16/2020'
ms.date: '08/01/2022'
permissioned-type: private
---

# Transfer Protocol Service (XbtpLinkSvc.exe)

Use this tool to coordinate faster transfers of data between the Xbox console and the development PC. This includes network and Xbox Transfer Device (XTD) teaming, tools traffic multiplexing, and allowing console services to initiate a connection back to the development PC by using the XbtpLink protocol.

<table>
<tr><td><b>xbtplinksvc</b> [/register] [/unregister] [/query] [/status] [/log] [/routing] [/enable:service] [/disable:service] [/enable:XTD] [/disable:XTD] [/enable:timeout] [/disable:timeout] [/enable:autorun] [/disable:autorun] [/f] [/?]</td></tr>
</table>

<table>
<tr><th>Option</th><th>Description</th></tr>

<tr><td>/register</td><td>Updates the registry to refer to the invoked executable path. This allows tools that require XbtpLink functionality to open the appropriate executable.</td></tr>

<tr><td>/unregister</td><td>Unregisters the current executable location.</td></tr>

<tr><td>/query</td><td>Displays the current registration options.</td></tr>

<tr><td>/status</td><td>Displays the current connection information.</td></tr>

<tr><td>/log</td><td>Displays packet logging information. Additional supported flags off <b>log</b> include the following: <ul><li><b>/bin:FILE</b> (Save binary logging format to <b>FILE</b>.)</li><li><b>/txt:FILE</b> (Save text logging format to <b>FILE</b>.) </li><li><b>/time:N</b> (Log for <i>n</i> seconds, and then exit.)</li><li><b>/decode:FILE</b> (Decode the binary logging data in <b>FILE</b>.)</li></ul></td></tr>

<tr><td>/routing</td><td>Opens the registered service for routing.</td></tr>

<tr><td>/enable:service</td><td>The default. Enables the service.</td></tr>

<tr><td>/disable:service</td><td>Disables the service from opening.</td></tr>

<tr><td>/enable:XTD</td><td>The default. Enables the use of the XTD.</td></tr>

<tr><td>/disable:XTD</td><td>Disables the use of the XTD.</td></tr>

<tr><td>/enable:timeout</td><td>The default. Enables connection-ping timeout.</td></tr>

<tr><td>/disable:timeout</td><td>Disables connection-ping timeout.</td></tr>

<tr><td>/enable:autorun</td><td>Configure XbtpLinkSvc.exe to open on user sign-in by adding an autorun entry for the current user. This is the setting that we recommend to allow Run from PC connections back to the development PC to be handled without first manually running <b>XbtpLinkSvc.exe /routing</b>.</td></tr>

<tr><td>/disable:autorun</td><td>Removes an autorun entry for XbtpLinkSvc.exe. We don't recommend this.</td></tr>

<tr><td>/f</td><td>Forces registration of the service, even if the currently registered service is newer than this version.</td></tr>

<tr><td>/?</td><td>Displays this Help message.</td></tr>
</table>

<br/>

## Examples

#### XbtpLinkSvc.exe /register /f  

Registers the executable that's being run as the instance to open for any processes requiring XbtpLink support. This is also the executable that's automatically opened on sign-in. Using the **/f** option ignores version checks. Typically, the latest version of the service should run because it must have backward compatibility with previously shipped versions.

<br/>

#### XbtpLinkSvc.exe /unregister

Unregisters the currently registered executable location.

<br/>

#### XbtpLinkSvc.exe /query

Prints information about the service, including changes to default options, the currently registered executable location, and the version of both the current executable and the currently registered executable. Also displays the text "SuggestUpdate=TRUE" or "SuggestUpdate=FALSE" to help automated scripts determine if a new version should be registered.

<br/>

#### XbtpLinkSvc.exe /routing  

Opens the registered executable to provide transport functionality. This option is useful to start the process and configure firewall rules.

<br/>

#### XbtpLinkSvc.exe /status  

Provides information about current and past sessions between the console and the development PC.

<br/>

#### XbtpLinkSvc.exe /disable:XTD  

Disables XTD support. If poor performance occurs when using the XTD, this option can disable support without requiring that the XTD be physically unplugged from the development PC.

<br/>

<a id="ID4EZC"></a>

## See also  

[Command-line tools](../tools\tools-pc\commandlinetools/gr-commandlinetools-toc.md)  

[XTF transport errors](./xtf-transport-errors.md)  

[Deploying your title to your Xbox Development Kit](../../../gdk-dev/console-dev/dev-kits/concepts/deployment.md)  



