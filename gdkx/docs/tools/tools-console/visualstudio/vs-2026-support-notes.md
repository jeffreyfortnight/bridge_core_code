---
author: sdgmiller
title: "Visual Studio 2026 Microsoft Game Development Kit (GDK) support notes"
description: "Describes Microsoft Game Development Kit (GDK) support for console development using Visual Studio 2026."
kindex:
- Visual Studio 2026 Support Notes (console)
- support notes (console), Visual Studio 2026
ms.author: stevenpr
ms.topic: article
edited: 03/19/2026
ms.date: '04/01/2026'
permissioned-type: private
---

# Visual Studio 2026 Microsoft Game Development Kit (GDK) support notes

This article describes GDK support for Visual Studio 2026. [Visual Studio 2026](https://visualstudio.microsoft.com/) supports Microsoft Game Development Kit (GDK) development.

## Installing Visual Studio 2026

The GDK supports development with either the **Professional** edition or the **Enterprise** edition of Visual Studio 2026. The Community edition isn't supported.

> [!IMPORTANT]
> GDK Visual Studio extension (VSIX) components aren't supported on ARM-based devices. To use GDK Visual Studio project templates, property pages, and debugging extensions, install the GDK on an x64-based development PC.

When installing Visual Studio 2026, select the **Game development with C++** workload during setup as shown in the following screenshot.

![Installing the Game Development with C++ workload with Visual Studio 2026](vs2026_workloads_game_development.png)

In addition to the core C++ tools that you need for game development, make sure the **Windows 10 SDK (22000)** component is installed to provide the Windows SDK required to build games with the GDK. You can also use the *Windows SDK for Windows 11, Version 22H2 (10.0.22621), or *Windows SDK for Windows 11, Version 24H2 (10.0.26100)*, but they're not required.

While not required, installing the **Desktop development with C++** workload provides more tools and samples that you might find helpful. For example, **Desktop development with C++** is required if you're building with the Clang/LLVM toolset.

## Installing optional toolsets

The **Game development with C++** workload installs the Visual Studio 2026 version of the MSVC build tools (version **v145**). In addition to the **v145** toolset, the GDK also supports building with the following toolsets:

* v143 (the Visual Studio 2019 toolset)
* v142 (the Visual Studio 2019 toolset)
* the C++ Clang tools for windows

This flexibility allows you to upgrade to the Visual Studio 2026 IDE without updating your toolset.

You can find the optional toolsets under the **Desktop Development with C++** workload, or by searching the **Individual Components** in the Visual Studio installation dialog.

![Selecting optional toolsets when installing Visual Studio 2026](vs2026_optional_toolsets.png)

## Selecting a toolset for a project

Specify the toolset to use for a project by using the **Platform Toolset** property from the project's property page.

![Specifying the toolset to use when building a project](vs2026_specify_a_toolset.png)

You can also manually specify the **PlatformToolset** property in the project file, as shown in the following property group.

```xml
<PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Debug|Gaming.Xbox.Scarlett.x64'" Label="Configuration">
  <ConfigurationType>Application</ConfigurationType>
  <PlatformToolset>v145</PlatformToolset>
  <UseDebugLibraries>true</UseDebugLibraries>
  <CharacterSet>Unicode</CharacterSet>
  <EmbedManifest>false</EmbedManifest>
  <GenerateManifest>false</GenerateManifest>
</PropertyGroup>
```

## Visual Studio 2026 Servicing Model

Visual Studio 2026 includes a new servicing model that includes both an Insiders and Stable Channel. For more information, see [Visual Studio Product Lifecycle and Servicing](/visualstudio/productinfo/vs-servicing).

## Reporting bugs

Report bugs for the **Visual C++ compiler** (if possible) through Visual Studio _Report a Problem..._. See [Microsoft Docs](/visualstudio/ide/how-to-report-a-problem-with-visual-studio) and the [Developer Community](https://aka.ms/feedback/report?space=62) website. For details on creating a good bug report for the compiler, see [this page](https://aka.ms/compilerbug).

> [!NOTE]
> You can add a comment to a public report issue marked as "Microsoft only" if private information is required to reproduce the issue.

For bug reporting for the **clang/LLVM for Windows compiler**, use https://bugs.llvm.org/

For bug reports for the **Microsoft Standard C++ Library** (also known as STL), use https://github.com/microsoft/STL/issues

As always, feel free to reach out to your *Microsoft Representative* for critical issues that need escalation.

## See also

[Visual Studio](./gr-vs-debugging-with-visualstudio.md)

[Project templates in Visual Studio for Xbox development](./durango-visual-studio-templates.md)

[Visual Studio properties for Xbox development](./durango-property-pages.md)

[Debugging Xbox projects by using Visual Studio](./gr-vs-debugging-with-visualstudio.md)


