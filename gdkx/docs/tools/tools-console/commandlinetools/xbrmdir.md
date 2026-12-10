---
author: aablackm
title: "Delete directory (xbrmdir.exe)"
description: "Deletes a directory on a remote console."
ms.assetid: e356bb9a-ba60-6c9a-ae05-bbc63e7e53d2
kindex:
- Delete directory (xbrmdir.exe)
- delete directory, remote
- xbrmdir.exe
- delete remote directory
- tools options, remote delete directory
ms.topic: article
edited: '09/15/2020'
ms.date: '08/01/2022'
permissioned-type: private
---

# Delete directory (xbrmdir.exe)

Use this tool to delete a directory on a remote console.  

<table>
<tr><td><b>xbrmdir </b><i>directory</i> [/F] [/U] [/X[:]<i>address[+&lt;accesskey>][/title]</i>]</td></tr>
</table>

| Option | Description |
| ------ | ----------- |
| *directory* |  The directory to be deleted. A fully qualified path that has the drive letter must be supplied. For details, see the [Remarks](#remarks) section later in this topic.  |
| /F | Force-deletes the directory and all the files and subdirectories that are in it. |
| /U | Deletes the directory in Update mode. The directory is deleted during the next system start. |
| /X[:]*address[+&lt;accesskey>][/title]* | - Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>-  If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used. <br/>- Use the *accesskey* string to provide console access only to those people who have the access key. <br/>- Set the access key by using the command **xbconfig** **accesskey=your-key**, and then restart your console to make the access key effective.<br/>- To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.<br/>- If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>- For more information about access keys, see [xbconfig accesskey](./xbconfig.md). |
| /LC | Specify the locale code. Used to overide the default locale code |


<a id="remarks"></a>

## Remarks  
  
### Destination files and directories in the shared scratch-drive partition  
  
The `drive-D` partition is now accessible as a shared scratch space in the system and from within the Game OS. To delete a directory from this shared drive, use xbrmdir (with or without **/x/title address**) to access drive partitions and files that are being used by the exclusive resource app. For example, to delete the foo directory in a title's game-data subdirectory on the console, use the following:  

```
xbrmdir /X:/title XD:\foo  
```

or

```
xbrmdir XD:\foo  
```

If a legacy Xbox One Software Development Kit title is running, drive D is the legacy TitleScratch drive, which isn't the same as drive D in the system. However, drive D is accessible in the system via the TitleScratch network share when the title isn't running.

<a id="ID4E2E"></a>

### Destination files and directories in an app container  
  
While an exclusive app is running, the app container is read-only and mapped to drive G in the `exclusive` partition.  

Apps packaged at build time are read-only. Files and directories can be copied for these apps but can't be added, deleted, or modified.  
  
<a id="ID4EIF"></a>

## See also  

 [Command-line tools](../tools\tools-pc\commandlinetools/gr-commandlinetools-toc.md)  

 [XTF transport errors](./xtf-transport-errors.md)  

 [Connect (xbconnect.exe)](./xbconnect.md)  



