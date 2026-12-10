---
author: chuckw
title: "TimeTravelDebugging for Xbox tool (xbttd.exe)"
description: "Creates reate a Time Travel Debugging (TTD) trace for a title running on the remote console."
ms.assetid: 107bddcd-05ae-47bf-baf8-89e023ddcc1f
kindex:
- TimeTravelDebugging for Xbox tool (xbttd.exe)
- xbttd.exe
ms.topic: article
edited: 11/07/2022
ms.date: 11/07/2022
permissioned-type: private
---

# TimeTravelDebugging for Xbox tool (xbttd.exe)

Create a Time Travel Debugging (TTD) trace for a title running on the remote console, and copies the resulting .run file back to the PC host.

<table>
<tr><td>
<p><b>xbttd.exe</b> start [/Q] [/CTO[:]timeout] [/X[:]address] [/AVX &#124; /AVX2] [/FULLDUMP]</p>
<p><b>xbttd.exe</b> stop [/Q] [/X[:]address] [/OUT[:]directory]</p>
</td></tr>
</table>


<table>
<tr><th>Command</th><th>Description</th></tr>
<tr><td>start</td><td>Starts a CPU trace of the currently running title on the remote console.</td></tr>
<tr><td>stop</td><td>Stops any active CPU trace, and then copies the resulting files (.run, .out, etc.) back to the PC host.</td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| /Q | Operate with minimal output. |
| /CTO:timeout | Sets the capture time out period in seconds. Defaults to 5 seconds. Valid range includes 1 to 10 seconds. |
| /X:[*:address*] [*+accesskey*] | Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used. |
| /AVX2 | Forces the tool to assume the replay will be on a PC whose CPU supports the AVX2 instruction set. |
| /AVX | Forces the tool to assume the replay will be on a PC whose CPU supports the AVX instruction set. |
| /FULLDUMP | The resulting .run file will contain a full memory dump of the title. Without this switch, only a dump of the binary modules is included. |
| /OUT:directory | For the *stop* verb, this provides the target directory for the copy back to the PC Host. By default this is the Current Working Directory. |
| /LC | Specify the locale code. Used to overide the default locale code |

## Remarks

This tool only supports capturing titles running in the Game OS.

Without either ``/AVX2`` or ``/AVX``, the tool will base the capture settings decision on the capabilities of the PC Host CPU. Capturing for ``AVX2`` playback is strongly recommended as this provides for the smallest .run file size. Even for captures of titles running on Xbox One captures, the ``AVX2`` playback provides for smaller captures of F16C and other instruction sets.

The primary use for this tool is to diagnose issues with Xbox PIX "Instruction Trace" capture, and the default settings mimic that tool's use of TTD.

The ``.run`` file produced by this tool is compatible with recent versions of WinDbg which can be obtained from the [Microsoft Store](https://www.microsoft.com/store/p/windbg/9pgjgd53tn86). For the debugging scenario, use of ``/FULDUMP`` is recommended. For more information, see [Microsoft Learn](/windows-hardware/drivers/debugger/time-travel-debugging-overview).

## Example  

```
XBTTD start /CTO:5
XBTTD stop /OUT:MyFolder
```
  
## See also  

 [Command-line tools](../tools\tools-pc\commandlinetools/gr-commandlinetools-toc.md)



