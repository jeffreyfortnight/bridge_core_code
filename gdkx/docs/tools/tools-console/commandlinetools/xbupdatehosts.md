---
author: aablackm
title: "Update hosts (XbUpdateHosts.exe)"
description: "Overrides name resolution behavior with a static IP to help resolve issues with name resolution."
kindex:
- XbUpdateHosts.exe
- XbUpdateHosts
ms.author: dmcmahon
ms.topic: article
edited: 10/16/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Update hosts (XbUpdateHosts.exe)

Use this tool to map a specified host/domain name to a specified IP address on the Xbox Development Kit. Issues with name resolution have been more prevalent when developing in a work-from-home environment. **XbUpdateHosts** provides a specific IP address for a specific host/domain name, overriding how the Xbox Development Kit would normally resolve that name. This tool requires user input, which configures the HOSTS file on the Xbox Development Kit and isn't exposed as an automatic solution for name resolution issues.

Issues encountered with name resolution have been most common when using Run from PC deployment. For more information about the use of **XbUpdateHosts** with Run from PC deployment, see [XbUpdateHosts usage with Run from PC](#XbUpdateHosts_RfPC) later in this topic.

<br/>

## Command-line format

```
xbupdatehosts [command-independent-options] <command> [command-specific-options]
```

<br/>

<a id="XbUpdateHosts_Usage"></a>

## Command-line usage

| Command | Description |
| --- | --- |
| [xbupdatehosts add](#XbUpdateHosts_Add) | Adds or replaces the provided host name mapping to the console |
| [xbupdatehosts remove](#XbUpdateHosts_Remove) | Removes the provided host name mapping from the console |
| [xbupdatehosts list](#XbUpdateHosts_List) | Lists all host name mappings that are stored on the console |
| [xbupdatehosts backup](#XbUpdateHosts_Backup) | Creates a backup of all host name mappings that are stored on the console |
| [xbupdatehosts restore](#XbUpdateHosts_Restore) | Restores all host name mappings to the console from a file |
| [xbupdatehosts examples /?](#XbUpdateHosts_Examples) | Lists example usage for common commands in **XbUpdateHosts** |
| [xbupdatehosts commands /?](#XbUpdateHosts_Usage) | Lists all the available commands for **XbUpdateHosts** |
| [xbupdatehosts `<command>` /?](#XbUpdateHosts_Usage) | Lists the Help information for a particular command in **XbUpdateHosts** |
| /LC | Specify the locale code. Used to overide the default locale code |

<br/>

<a id="XbUpdateHosts_Add"></a>

### XbUpdateHosts add

Adds or replaces the provided host name mapping to the console.

#### Usage

**xbupdatehosts add &lt;*target host name*> &lt;*IP address*>**

@auto can be specified for the host name to use the development PC host name and fully qualified domain name.

@auto can be specified for the IP address parameter to indicate the IP address that's connecting to the console is used for the value. This is useful if the development PC is connected to multiple networks.

<br/>

<a id="XbUpdateHosts_Remove"></a>

### XbUpdateHosts remove

Removes the provided host name mapping from the console.

#### Usage  

**xbupdatehosts remove &lt;*target host name*>**

@auto can be specified for the host name to remove both the development PC host name and the fully qualified domain name.

<br/>

<a id="XbUpdateHosts_List"></a>

### XbUpdateHosts list

Lists all host name mappings that are stored on the console.

#### Usage

**xbupdatehosts list**

This command outputs the list of host name mappings that are on the console.

<br/>

<a id="XbUpdateHosts_Backup"></a>

### XbUpdateHosts backup

Creates a backup of all host name mappings that are stored on the console.

#### Usage

**xbupdatehosts backup &lt;*backup file name*>**

<br/>

<a id="XbUpdateHosts_Restore"></a>

### XbUpdateHosts restore

Restores all host name mappings to the console from a file.

#### Usage

**xbupdatehosts restore &lt;*backup file name*>**

<br/>

<a id="XbUpdateHosts_Examples"></a>

## Command-line examples

Common command-line examples for **XbUpdateHosts** are as follows.

* Add a mapping for the current development PC based on the address connecting to the console: **xbupdatehosts&nbsp;add&nbsp;@auto&nbsp;@auto**

* Add a mapping for another host based on the address connecting to the console: **xbupdatehosts&nbsp;add&nbsp;other.host.name&nbsp;@auto**

* Remove a mapping: **xbupdatehosts remove other.host.name**

* Backup mappings: **xbupdatehosts backup .\\hostsbackup.txt**

* Restore mappings: **xbupdatehosts restore .\\hostsbackup.txt**
 

<br/>

<a id="XbUpdateHosts_RfPC"></a>

## XbUpdateHosts usage with Run from PC

**XbUpdateHosts** allows for modifying the Hosts file to provide a static IP for resolution. This can help resolve domain name resolution issues that are encountered during Run from PC deployment.

Run from PC over XBTP (non-Server Message Block (SMB) share syntax) sends the fully qualified domain name to the console. This name is found by using **ipconfig /all** and adding the "Primary DNS Suffix" to the end of your development PC name. An example of the format for a fully qualified domain name is as follows.  
  
   
mypc.domain.example.com

<br/>

<a id="XbUpdateHosts_SeeAlso"></a>

## See also  

[Command-line tools](../tools\tools-pc\commandlinetools/gr-commandlinetools-toc.md)  

[XTF transport errors](./xtf-transport-errors.md)  

[Deploying your title to your Xbox Development Kit](../../../gdk-dev/console-dev/dev-kits/concepts/deployment.md)  


