---
author: aablackm
title: "Xbox One and Xbox Series X&#124;S GDK Tools"
description: "Describes the development tools in the Microsoft Game Development Kit that are available as a separate GDK Tools download."
ms.assetid: e6590c23-d121-bacf-3b6d-2324bebf5010
kindex:
- GDK Tools
- remote tools, tools sdk
- PIX, tools sdk
- command-line tools, tools sdk
- "Xbox Manager, tools sdk"
- tools, tools sdk
ms.topic: article
edited: 01/20/2021
ms.date: '08/01/2022'
permissioned-type: private
---

# Microsoft Game Development Kit Tools

This topic describes the Xbox One and Xbox Series X&#124;S GDK Tools, which support development on both the Xbox One family and the Xbox Series X&#124;S device families. These tools are also available as a separate GDK Tools download. Having the development tools available as a separate download provides a way for you to update them independently of the Microsoft Game Development Kit (GDK). This way, you get critical tools, bug fixes, and updates while continuing to develop against your target GDK.

If you installed GDK Tools on a development PC that already has XDK Tools installed on it, GDK Tools are installed side-by-side with XDK Tools. They aren't replaced in this scenario.

> [!NOTE] 
> GDK Tools include GDK development tools such as Xbox Manager, PIX, and the command-line tools. GDK Tools don't include build tools such as the compiler and linker. They are available in Visual Studio.

## Get GDK Tools

Get GDK Tools by going to [Xbox Developer Downloads](https://aka.ms/gdkdl).

## GDK Tools versioning

The version of GDK Tools must be the same as, or later than that of the currently installed GDKs.

> [!NOTE]
> The recovery version of your Development Kit must be later than or the same as the GDK Tools version that you're using. This in turn must be later than or the same as the GDK version (headers, libs, *gameos.xvd* ) that you're using.

## Separate GDK Tools installation 

Install GDK Tools independently of a GDK installation, then use the GDK tools (such as Xbox Manager) on development PCs that don't have a GDK installed on them.

> [!NOTE]
> The tools from the GDK overwrite the version of the tools installed by GDK Tools only if the GDK is an earlier version than the installed GDK Tools. If the GDK is a later version, it skips installing the tools because there's already a newer version present.

## Reverting to the GDK version of the tools

If you uninstall GDK Tools, it won't restore the original version of the tools that shipped with the GDK. If you install a GDK, install a newer version of GDK Tools, and then uninstall the newer GDK Tools. You must uninstall and reinstall your existing GDK to restore the original version of the tools that shipped with the GDK.
