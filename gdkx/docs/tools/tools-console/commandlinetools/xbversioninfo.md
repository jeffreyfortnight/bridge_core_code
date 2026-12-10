---
author: aablackm
title: "Version information (xbVersionInfo.exe)"
description: "Shows Gaming eXtensions Development Kit (GXDK) and Xbox One Software Development Kit version information for a binary file, the currently installed Gaming eXtensions Development Kit (GXDK) and Xbox One Software Development Kit tools, or the currently installed Development Kits on your development PC."
ms.assetid: f4da1313-5330-8d7e-bbd4-0ec4e714cc66
kindex:
- Version information (xbVersionInfo.exe)
- xbVersionInfo.exe
ms.topic: article
edited: '09/17/2020'
ms.date: '08/01/2022'
permissioned-type: private
---

# Version information (xbVersionInfo.exe)  

Use this tool to show Gaming eXtensions Development Kit (GXDK) and Xbox One XDK version information for a binary file, the currently installed GXDK and XDK tools, or the currently installed Development Kits on your development PC.  



<table>
<tr><td><b>xbversioninfo</b> [/F:file] [/Tools] [/GXDK] [/B]

</td></tr>
</table>

<table>
<tr><th>

Option</th><th>

Description</th></tr>

<tr><td>/F:file</td><td>Shows version information that tells you which dev kit was used to build this binary file. This operation is only valid against binary files that are built by using the dev kit. <br><b>NOTE:</b> <b>/F</b> can't be used with the <b>/GDK</b> or <b>/Tools</b> switches.</td></tr>

<tr><td>/Tools</td><td>
Shows version information for the currently installed Gaming eXtensions Development Kit (GXDK) and XDK tools.</td></tr>

<tr><td>/GDK</td><td>Shows version information for the currently installed dev kits.</td></tr>

<tr><td>/B</td><td>Uses bare output format.</td></tr>
</table>

 
<a id="ID4EYB"></a>

## Example  

```
XBVERSIONINFO /F:mygame.exe
XBVERSIONINFO /F:mygame.exe /B
XBVERSIONINFO /GDK
XBVERSIONINFO /GDK /B  
```
  
<a id="ID4E5B"></a>

## See also  

 [Command-line tools](../tools\tools-pc\commandlinetools/gr-commandlinetools-toc.md)



