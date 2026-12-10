---
author: aablackm
title: "Using the SDK registry values after installing the Microsoft Game Development Kit (GDK)"
description: "Describes the process of using the registry after installing Microsoft Game Development Kit (GDK)"
kindex:
- Configuring Build Environment after installing Microsoft Game Development Kit (GDK)
- registry, variables, environment
- Command Prompt
- GamingXboxVars.cmd
- GamingDesktopVars.cmd
- Registry Values
- advanced
ms.author: mathy
ms.topic: article
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# Using the registry values after installing the Microsoft Game Development Kit
   
  
This topic covers using the registry values after installing the Microsoft Game Development Kit (GDK). 

## Registry values

A set of registry variables is included in the Microsoft Game Development Kit (GDK). It should be noted that all Xbox editions are implied to include desktop edition files.

| Value | Applicable Platforms | Purpose |
| ----------- | ------- | --------------- |
| HKEY_LOCAL_MACHINE\SOFTWARE\WOW6432Node\Microsoft\GDK@InstallPath | Xbox | The root location of the Microsoft Game Development Kit (GDK) |
| HKEY_LOCAL_MACHINE\SOFTWARE\WOW6432Node\Microsoft\GDK@BuildRevision | Xbox | The build revision of the Microsoft Game Development Kit (GDK) Xbox shared tools |
| HKEY_LOCAL_MACHINE\SOFTWARE\WOW6432Node\Microsoft\GDK@InstallVersion | Xbox | The install revision of the Microsoft Game Development Kit (GDK) Xbox shared tools |
| HKEY_LOCAL_MACHINE\SOFTWARE\WOW6432Node\Microsoft\GDK@EditionVersion | Xbox | The numeric edition version of the Microsoft Game Development Kit (GDK) Xbox shared tools |
| HKEY_LOCAL_MACHINE\SOFTWARE\WOW6432Node\Microsoft\GDK@EditionVersionFriendlyName | Xbox | The friendly edition version of the Microsoft Game Development Kit (GDK) Xbox shared tools |
| HKEY_LOCAL_MACHINE\SOFTWARE\WOW6432Node\Microsoft\GDK@Latest | Xbox | The latest Xbox edition number currently installed. |
| HKEY_LOCAL_MACHINE\SOFTWARE\WOW6432Node\Microsoft\GDK@GRDKInstallPath | Desktop | The root location of the Microsoft Game Development Kit (GDK) |
| HKEY_LOCAL_MACHINE\SOFTWARE\WOW6432Node\Microsoft\GDK@GRDKBuildRevision | Desktop | The build revision of the Microsoft Game Development Kit (GDK) desktop shared tools |
| HKEY_LOCAL_MACHINE\SOFTWARE\WOW6432Node\Microsoft\GDK@GRDKInstallVersion | Desktop | The install revision of the Microsoft Game Development Kit (GDK) desktop shared tools |
| HKEY_LOCAL_MACHINE\SOFTWARE\WOW6432Node\Microsoft\GDK@GRDKEditionVersion | Desktop | The numeric edition version of the Microsoft Game Development Kit (GDK) desktop shared tools |
| HKEY_LOCAL_MACHINE\SOFTWARE\WOW6432Node\Microsoft\GDK@GRDKEditionVersionFriendlyName | Desktop | The friendly edition version of the Microsoft Game Development Kit (GDK) desktop shared tools |
| HKEY_LOCAL_MACHINE\SOFTWARE\WOW6432Node\Microsoft\GDK@GRDKLatest | Desktop | The latest desktop edition number currently installed. |
| HKEY_LOCAL_MACHINE\SOFTWARE\WOW6432Node\Microsoft\GDK\<edition>\<GRDK or GXDK>\@InstallPath | Desktop or Xbox | The root location of the specific desktop or Xbox edition |
| HKEY_LOCAL_MACHINE\SOFTWARE\WOW6432Node\Microsoft\GDK\<edition>\<GRDK or GXDK>\@BuildRevision | Desktop or Xbox | The build revision of the specific desktop or Xbox edition |
| HKEY_LOCAL_MACHINE\SOFTWARE\WOW6432Node\Microsoft\GDK\<edition>\<GRDK or GXDK>\@InstallVersion | Desktop or Xbox | The install revision of the specific desktop or Xbox edition |
| HKEY_LOCAL_MACHINE\SOFTWARE\WOW6432Node\Microsoft\GDK\<edition>\<GRDK or GXDK>\@EditionVersion | Desktop or Xbox | The numeric edition version of the specific desktop or Xbox edition |
| HKEY_LOCAL_MACHINE\SOFTWARE\WOW6432Node\Microsoft\GDK\<edition>\<GRDK or GXDK>\@EditionVersionFriendlyName | Desktop or Xbox | The friendly edition version of the specific desktop or Xbox edition |