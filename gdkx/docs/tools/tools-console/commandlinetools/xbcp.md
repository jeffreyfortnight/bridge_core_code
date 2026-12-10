---
author: aablackm
title: "File copy (xbcp.exe)"
description: "Copies one or more files to or from a remote console."
ms.assetid: 0c67b47a-e305-a176-63a7-3915c6c0802e
kindex:
- File copy (xbcp.exe)
- copy files to console, remote
- xbcp.exe
- file copy, remote
- remote file copy, tools options
- tools options, remote file copy
ms.topic: article
edited: 10/09/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# File copy (xbcp.exe)

Use this tool to copy one or more files to or from a remote console.  
  
<table>
<tr><td><b>xbcp</b> <i>source</i> [<i>target</i>] [/A[<i>:attributes</i>] ] [/B] [/M] [/S[<i>:levels</i>] ] [/W] [/X[<i>:address</i>] [<i>+accesskey</i>] [/title] ]</td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| *source* | The source files' names or directory. Wildcard characters in the file name are supported. For details, see the [Remarks](#remarks) section later in this topic.  |
| *target* | The target file's name or directory. When more than one file is copied, the target must be a directory. If the target directory doesn't exist, it's created. For details, see the [Remarks](#remarks) section later in this topic.  |
| /A[*:attributes*] |  Copies only files with the specified attributes. If no attributes are specified, it copies all non-system files that aren't hidden.<br/>&bull; **H** Hidden files<br/>&bull; **R** Read-only files<br/>&bull; **S** System files<br/>&bull; **A** Files that are ready for archiving<br/>&bull; **-** Negation prefix; copies files that *don't* have the specified flag |
| /B | Uses bare format; only file names are displayed. |
| /M | Prints a summary of the transfer performance metrics after all files have been transferred. |
| /S[*:levels*] |  Copies files that are in a specified directory and all its subdirectories. *levels* is an optional integer that specifies the subdirectory recursion depth. For example, **xbcp /S:1** processes only the specified directory and the subdirectories one level below it. If **/S** is specified but *levels* isn't, all subdirectories are included.  |
| /W |  Copies files by using FILE_SHARE_WRITE semantics. |
| /X[*:address*] [*+accesskey*] [/title] | &bull; Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>&bull; If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used.<br/>&bull; Use the *accesskey* string to provide console access only to those people who have the access key.<br/>&bull;  Set the access key by using the command **xbconfig** **accesskey=your-key**, and then restart your console to make the access key effective.<br/>&bull; To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>&bull; If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>&bull; For more information about access keys, see [xbconfig accesskey](./xbconfig.md).<br/>&bull; If you append **/title** to **/X**, after the address or by itself, the partition mapping that's seen by a running exclusive app is used. For example, specifying **/X/title xd:** would provide access to the default console's scratch-drive partition that's visible to the running exclusive apps. |
| /LC | Specify the locale code. Used to overide the default locale code |

<a id="remarks"></a>

## Remarks  

### Targeting files and directories in the shared scratch-drive partition  

The drive-D partition is now accessible as a shared scratch space in the system and from within the Game OS. To copy titles in this shared drive, use **xbcp** (with or without the **/x/title** address) to access the drive partitions and files that are being used by the exclusive resource app. For example, to copy all files from the console scratch drive, use one of the following commands.  
   
```
xbcp /X:/Title /S xd:\ c:\
```

or

```
xbcp /S xd:\ c:\
```

If a legacy Xbox One Software Development Kit title is running, drive D is the legacy TitleScratch drive, which isn't the same as drive D in the system but is accessible in the system via the TitleScratch network share when the title isn't running.
 
<a id="ID4E2E"></a>
  
### Targeting files and directories in an app container  
  
While an exclusive app is running, the app container is read-only and mapped to drive G in the `exclusive` partition. For example, to copy data.bin from the app container while an exclusive app is running, use the following command.  


```
xbcp /S /X:/title XG:\ c:\
```
Apps that are packaged at build time are read-only. Files and directories can be copied for these apps but can't be added, deleted, or modified.
  
<a id="ID4EIF"></a>

## See also  

[Command-line tools](../tools\tools-pc\commandlinetools/gr-commandlinetools-toc.md)

[XTF transport errors](./xtf-transport-errors.md)

[Connect (xbconnect.exe)](./xbconnect.md)

[Deploying your title to your Xbox Development Kit](../../../gdk-dev/console-dev/dev-kits/concepts/deployment.md)



