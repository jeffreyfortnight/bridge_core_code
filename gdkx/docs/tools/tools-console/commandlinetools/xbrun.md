---
author: aablackm
title: "Execute (xbrun.exe)"
description: "Starts an executable on a remote console."
ms.assetid: 298d7e95-adae-74f9-7283-f99691a0da61
kindex:
- Execute (xbrun.exe)
- execute, remote
- running applications, remote
- xbrun.exe
- tools options, remote execute
ms.topic: article
edited: '09/16/2020'
ms.date: '08/01/2022'
permissioned-type: private
---

# Execute (xbrun.exe)

Use this tool to start an executable (that is, a test tool) on a remote console.

> [!NOTE]
> If an executable that's being passed into **xbrun** calls `XGameRuntimeInitialize`, it encounters the failure message, "The image was not launched as a game". To launch an executable that calls `XGameRuntimeInitialize` with a command-line tool, use [xbapp launch](xbapp.md#xbapp_launch).


<table>
<tr><td><b>xbrun</b> [/D[:]<i>path</i>] [/G] [/I] [/O] [/W] [/J] [/L] [/V] [/X[:]<i>address[+&lt;accesskey>]</i>] <i>command</i></td></tr>
</table>
  
| Option | Description |
| ------ | ----------- |
| /D[:]*path* | Specifies the working directory for the command. If no directory is specified, `%SystemRoot%` is used by default.  |
| /G | Launches the process as the guest user. By default, processes are launched as the system user.  |
| /I | Redirects input to the local console. Any text that's entered in the current console window is redirected to the remote console.  |
| /O | Redirects output to the local console. Any text that's printed to the remote console window is redirected to the local console.  |
| /W | Before exiting, waits for the remote process to terminate. If **/I**, **/O**, or both are specified, **/W** is implied.  |
| /V | Show verbose output. This option will append information about where return values are coming from (whether the exit code is from the remotely run process or from xbrun). |
| /L | Format output suitable for a log file. Only has an effect when /O is specified. |
| /J | Launches the new process within the tools job object. This applies only to the `title` partition. <br/>**NOTE:** Use this option with care because the tools job object has very limited reserved memory that's shared by all processes within the tools job object. Exceeding the overall limit ends the tools job object, all processes within it, and the tools connection to the `title` partition (until it's restarted).  |
| /X[:]*address[+&lt;accesskey>]* | - Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>- If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used. <br/>- Use the *accesskey* string to provide console access only to those people who have the access key. <br/>- Set the access key by using the command **xbconfig** **accesskey=your-key**, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md).</li></ul> |
| *command* | The command to be executed and the arguments to be passed to the executable. The command is the final parameter that's passed to **xbrun**. All additional parameters are automatically appended to the command and passed to the remote device. Executables must have the file type specified. For example, the **net** command would have to be specified as net.exe. |
| /LC | Specify the locale code. Used to overide the default locale code |


<a id="remarks"></a>

## Remarks  
  
* **xbrun** runs as the guest user with system privileges in the `exclusive` partition.  
* **xbrun** supports environment variables that are expanded on the remote device. For example, `%SystemRoot%` is automatically expanded to the operating system directory of the remote device.  
* Quotation marks around parameters are removed automatically. If a quotation mark is to be preserved in the command line that's passed to the remote device, precede it with a backslash (\\).  
* If the command you specify doesn't contain a directory path, the system searches for the executable file in the following sequence.  
  1. The Windows system directory  
  1. The Windows directory  
  1. The directories that are listed in the PATH environment variable  
  
* During an attempt to load the executable, **xbrun** *doesn't* automatically search the working directory that's specified by using the **/D** switch.  
* Many console apps (including cmd.exe) read their input directly from the console, not from the standard input pipe. These apps don't support the **/I** switch. Also, any app that writes directly to the console instead of **stdout** or **stderr** doesn't have its output redirected by the **/O** switch.  

<a id="ID4EIF"></a>

## Example  
  
```
xbrun /O /D:%SystemRoot%\System32 CMD.EXE /C ECHO Here are some \"quotes.\"  
```
  
<a id="ID4EOF"></a>

## See also  

[Command-line tools](../tools\tools-pc\commandlinetools/gr-commandlinetools-toc.md)  

[XTF transport errors](./xtf-transport-errors.md)  

[Connect (xbconnect.exe)](./xbconnect.md)  

[Application management (xbapp.exe)](./xbapp.md)  



