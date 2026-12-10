---
author: aablackm
title: "Using the build environment after installing the Microsoft Game Development Kit (GDK)"
description: "Describes the process of using the build environment after installing Microsoft Game Development Kit (GDK)"
kindex:
- Configuring Build Environment after installing Microsoft Game Development Kit (GDK)
- evnvar, variables, environment
- Build Environment, Batch, SET
- Command Prompt
- GamingXboxVars.cmd
- GamingDesktopVars.cmd
- Environment Variables
- advanced
- MSBuild, Environment, Projects
ms.author: mathy
ms.topic: article
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# Using the build environment after installing the Microsoft Game Development Kit
   
  
This topic covers using the build environment and command prompts after installing the Microsoft Game Development Kit (GDK). 

## Environment variables

A set of environment variables is included in the Microsoft Game Development Kit (GDK). It should be noted that all Xbox editions are implied to include desktop edition files.

| Variable | Applicable Platforms | Purpose |
| ----------- | ------- | --------------- |
| GameDK | All| The root location of the Microsoft Game Development Kit (GDK) |
| GameDKLatest | Xbox | The latest edition number folder under the root location for Xbox editions. |
| GXDKLatest | Xbox | This variable is set to the same value as the GameDKLatest variable, and it is intended to unambiguously reference Xbox editions. |
| GRDKLatest | Desktop | The latest edition number folder under the root location for PC editions. |

## See also

[Configuring projects without installing the Microsoft Game Development Kit](../usingwithoutinstall/project-configuration-withoutinstall.md)

[Using the Microsoft Game Development Kit without installation](../usingwithoutinstall/gc-usingwithoutinstall-toc.md)

