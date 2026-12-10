---
author: aablackm
title: "File delete (xbdel.exe)"
description: "Deletes one or more files from a remote console."
ms.assetid: 9ef43fc8-a8fa-d986-74d5-806bead37060
kindex:
- File delete (xbdel.exe)
- delete files, remote
- xbdel.exe
- file delete, remote
- remote file delete, tools options
- tools options, remote file delete
ms.topic: article
edited: 10/09/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# File delete (xbdel.exe)

Use this tool to delete one or more files from a remote console.  

<table>
<tr><td><b>xbdel </b><i>file_name</i> [/A[ [:]<i>attributes</i>] ] [/S[ [:]<i>levels</i>] ] [/U] [/X[:]<i>address[+&lt;accesskey>][/title]</i>]</td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| *file_name* | The file or files to be deleted. A fully qualified path, including the drive letter, must be supplied. Wildcard characters in *file_name* are supported. The drive letter in *file_name* must be prefixed with **X** to specify that the drive is on the remote console. |
| /A[ [:]*attributes*] | Deletes files with the specified attributes.<br/>**H** Hidden files<br/>**R** Read-only files<br/>**S** System files<br/>**A** Files that are ready for archiving<br/>**-** Negation prefix; deletes files that do *not* have the specified flag |
| /S[ [:]*levels*] | Deletes files in the directory specified by *file_name* and all subdirectories down to a depth specified by *levels*, an integer. For example, **xbdel /S:1** will process only the specified directory and subdirectories one level below it. If /S is specified but *levels* is not specified, then all subdirectories will be processed. |
| /U | Deletes files in Update mode. Files will be flagged for deletion during the next system boot. |
| /X[:]*address[+&lt;accesskey>]* | - Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>- If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used.<br/>- Use the *accesskey* string to provide console access only to those people who have the access key.<br/>- Set the access key by using the command **xbconfig** **accesskey=your-key**, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md). |
| /LC | Specify the locale code. Used to overide the default locale code |

<a id="remarks"></a>

## Remarks  
  
### Target files and directories in the shared scratch-drive partition  
  
The drive-D partition is now accessible as a shared scratch space, in the system as well as from within the game OS. To delete a file from this shared drive, use *xbdel* (with or without the /x/title address) to access the drive partitions and files being used by the exclusive resource app. For example, to delete all text files on the scratch drive of the console, use the following:  

```cmd
xbdel /X:/title XD:\*.txt  
```

or

```cmd
xbdel XD:\*.txt 
```

If a legacy Xbox One Software Development Kit title is running, drive D will be the legacy TitleScratch drive, which is not the same as drive D in the system but is accessible in the system via the TitleScratch network share when the title is not running.
  
<a id="ID4E2E"></a>

### Target files and directories in an app container  
  
While an exclusive app is running, the app container is read-only and mapped to drive G in the exclusive partition.  

Apps packaged at build time are read-only. Files and directories can be copied for these apps but can't be added, deleted, or modified.  
  
<a id="ID4EIF"></a>

## See also  

[Command line tools](../tools\tools-pc\commandlinetools/gr-commandlinetools-toc.md)  

[XTF transport errors](./xtf-transport-errors.md)  

[Connect (xbconnect.exe)](./xbconnect.md)  



