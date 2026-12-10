---
author: edigonzales
title: "Release notes for the Microsoft Game Development Kit (GDK)"
description: "Describes breaking changes, notifications, bug fixes, and known issues for the Microsoft Game Development Kit (GDK)."
kindex:
- Release notes
ms.author: edigonzales
ms.topic: article
edited: '10/21/2026'
ms.date: '10/22/2026'
permissioned-type: public
---

# Release notes for the Microsoft Game Development Kit (GDK)


<!--- # Release notes in the October 2026 Microsoft Game Development Kit  --->

## October 2026 Microsoft Game Development Kit (GDK) release notes

## Introduction

Welcome to the October 2026 Microsoft Game Development Kit with Xbox Extensions (GDKX) and the public GDK release. You can use the GDKX to develop games that can be certified and approved for release on Windows 11 PCs, Windows 10 PCs, Xbox One, and Xbox Series X|S consoles *by using a shared codebase*. For the GDK, you can develop games that can be certified and approved for release on Windows 11 PCs and Windows 10 PCs.

## GDKX

> - The October 2026 GDKX can be installed side-by-side with GDKXs from November 2019 and later.
> - You can download GDKX releases from [https://aka.ms/gdkdl](https://aka.ms/gdkdl).
> - The release notes for all GDKX releases are at [https://aka.ms/gdkreleasenotes](https://aka.ms/gdkreleasenotes).

## GDK

> - You can download GDK releases and view their release notes at [https://aka.ms/gdk-winget](https://aka.ms/gdk-winget).

### About this document

We have organized this document into the following sections.

- [What's new](#whats-new-in-the-october-2026-microsoft-game-development-kit)
- **Release notes:**
  - [October 2026 GDK](#october-2026-gdk)
- [Documentation](#documentation)

> **NOTE**: Release notes have a number after their descriptions, such as [12345678]. For GDKX users, this number represents an internal ID that Microsoft uses to track the work and history relating to the item. This number can be useful to your developer account manager if you have questions about a particular release note.

---

### What's new in the October 2026 Microsoft Game Development Kit

> - The GDKX and the GDK are released in two types: Major (focused on features, twice a year) and Updates (focused on fixes, as often as needed by partners).
> - To view the full What's new section, see the online version of [What's new](../features\graphics\overviews\presentations\xdd2024/whats-new-in-pix-2024.md).
> - To view release notes for previous versions, for the GDKX, see [release notes posts](https://aka.ms/gdkreleasenotes) on the GDK forums. For the GDKX and the GDK, see [April 2026 release notes](./2604/release-notes-2604.md) and [October 2025 release notes](./2510/release-notes-2510.md).

---

## October 2026 GDK

### Notifications

#### Publisher Content

> PC and console games can now ship Publisher-hosted Content, a new package type that lets game publishers host and update content on their own CDNs while the platform continues to manage installation, background download, integrity, and the user experience.
>
> For more information, see [Publisher Content packages](https://learn.microsoft.com/gaming/gdk/docs/features/common/packaging/packaging-publisher-content?view=gdk-2610).

#### GDK layout deprecation

> The October 2025 and April 2026 GDK releases include both the simplified and legacy layouts. Beginning with the October 2026 GDK, setup installs only the simplified layout by default. The legacy layout can still be selected as an optional installation, but it is deprecated and is no longer the recommended development path.
>
> The legacy layout will no longer be supported and will be removed from the installer starting with the April 2027 GDK release.

#### GDK Setup

> In GDK setup, the default selection for the **Install legacy layout directories** question has changed from **Yes** to **No**.
>
> If you need legacy layouts for compatibility reasons, change the selection to **Yes** or use the `/includelegacylayout` switch when installing in silent mode.
>
> The legacy layouts will no longer be supported and will be removed from the installer starting with the April 2027 GDK release. [64072906]

The following screenshot shows the updated setup screen.

![Screenshot of GDK setup showing Install legacy layout directories with No, only install the cross-platform layout (recommended) selected.](gdk-setup-2610-legacy-layout.png)

### Issue fixes

#### XblPCSandbox

> Fixed an issue that caused `xblpcsandbox.exe` to fail with error code `0x80070520` (`ERROR_NO_SUCH_LOGON_SESSION`) when elevating from a normal user account. [63442452]

#### Visual Studio

> **Visual Studio Dynamic Debugging and Run-from-PC (RfPC)**
>
> Fixed an issue where Dynamic Debugging was not supported when Run-from-PC was selected as the deploy mode. This change also upgrades the remote debugger to Visual Studio 2026 with 100% backward compatibility for Visual Studio 2022.
>
> When using Visual Studio 2022 with Dynamic Debugging, **Debug > Options > Load Symbols In External Process** must be unchecked or the debugging session will hang. [63663764]

> Removed the deprecated **VS Extension Libraries** property page from GDK projects. [64151635]

#### Developer Tools

> Fixed an issue that caused `XrfsSvc.exe /paths:del=PATH` to delete the entire list of paths instead of the specified path. [63925713]

#### Gaming Services

> Fixed an issue that caused an unresolved variable `%GAMING_SERVICES_VERSION%` to appear in `Microsoft GDK\<edition>\Windows\Redist\InstallGamingServicesBundle.ps1`. The correct Gaming Services version now appears in this file. [63999992]

---

## Documentation

> Offline documentation for the October 2026 release of the GDKX is installed on your development PC by the GDKX Setup program. After running Setup, the Help file for the GDKX (`gdk.chm`) is in `C:\Program Files (x86)\Microsoft GDK\Documentation`.
>
> - The online GDKX and GDK documentation is at [Game Development Kit (GDK) documentation](https://aka.ms/gdkonline).



