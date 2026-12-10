---
author: aablackm
title: "Credentials (xbcred.exe)"
description: "Manages the credentials that are stored on the console."
ms.assetid: 6de3944b-9cb1-0d26-d5d3-07cc307daf72
kindex:
- Credentials (xbcred.exe)
- xbcred.exe
- remote share credentials, xbcred.exe
- network credentials, xbcred.exe
ms.topic: article
edited: '09/04/2020'
ms.date: '08/01/2022'
permissioned-type: private
---

# Credentials (xbcred.exe)

Use this tool to manage the credentials that are stored on the console.  

<a id="ID4ES"></a>

<table>
<tr><td><b>xbcred</b> [<i>command [command-specific-options]</i>] [/X[: <i>address[+&lt;accesskey>]</i>] ]</td></tr>
</table>


| Option | Description |
| ------ | ----------- |
| *command [command-specific-options]* | The command to be run and any command-specific options. The following commands are supported.<br/>**add** - Adds the network credential to the console.<br/>**remove** - Removes the network credential from the console.<br/>**list** - Lists the network credentials that are stored on the console. |
| /X[: *address[+&lt;accesskey>]*] | - Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>- If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used.<br/>- Use the *accesskey* string to provide console access only to those people who have the access key.<br/>- Set the access key by using the command **xbconfig** **accesskey=your-key**, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md). |
| /LC | Specify the locale code. Used to overide the default locale code |

<a id="ID4EXC"></a>

## xbcred add  

Adds or replaces a network credential on the console.  

>![caution - credentials are not encrypted](caution.gif)**CAUTION:** The password for the network credential isn't encrypted when it's passed over the network to the console.  
  
<table>
<tr><td><b>xbcred add</b> [<i>ServerName</i>] [<i>UserName</i>] [<i>Password</i>]</td></tr>
</table>
  
<table>
<tr><th>Option</th><th>Description</th></tr>

<tr><td><i>ServerName</i></td><td>The server name with which the credentials are associated.</td></tr>

<tr><td><i>UserName</i></td><td>The username for the account on the server. The username must include either the machine name or domain name explicitly in the following format.<br/> <b>machine name\username</b> or <b>domain\username</b>.</td></tr>

<tr><td><i>Password</i></td><td>The password for the account on the server.</td></tr>
</table>
  
<a id="ID4EHE"></a>

## xbcred remove  

Removes a network credential from the console.  

<table>
<tr><td><b>xbcred remove</b> [<i>ServerName</i>]</td></tr>
</table>
  
<table>
<tr><th>Option</th><th>Description</th></tr>

<tr><td><i>ServerName</i></td><td>The server for which the credential is to be removed.</td></tr>
</table>

  
<a id="ID4E3E"></a>

## xbcred list

Lists all network credentials that are stored on the console.  
 
<table>
<tr><td><b>xbcred list </b></td></tr>
</table>
  
<a id="ID4EGF"></a>

## See also  

 [Command-line tools](../tools\tools-pc\commandlinetools/gr-commandlinetools-toc.md)  

 [XTF transport errors](./xtf-transport-errors.md)  

 [Connect (xbconnect.exe)](./xbconnect.md)  



