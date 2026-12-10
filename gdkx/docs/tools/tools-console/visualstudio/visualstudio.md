---
author: aablackm
title: "Visual Studio development environment (contents)"
description: "The Visual Studio integrated development environment (IDE) is the development environment used to create, build, deploy, and debug GDK Xbox apps. The Microsoft GDK supports Visual Studio 2019, Visual Studio 2022, and Visual Studio 2026."
kindex:
- Visual Studio
- Visual Studio IDE, overview topics
- Visual Studio compiler, overview topics
ms.author: bunmiogidan
ms.topic: article
edited: '03/19/2026'
ms.date: '08/01/2022'
permissioned-type: private
---

# Visual Studio for console development

Use the Visual Studio Integrated Development Environment (IDE) to create, build, deploy, and debug the Microsoft Game Development Kit (GDK) on PC apps. The GDK supports Visual Studio 2019 (16.11), Visual Studio 2022 (17.12 or later), and Visual Studio 2026. Use Visual Studio 2022 version 17.14 or the latest Visual Studio 2026 update for GDK development.

> [!NOTE]
> If you install a new edition of Visual Studio after installing the GDK, uninstall and then reinstall the GDK. Repairing the GDK isn't sufficient, because reinstalling it allows the GDK to integrate with the newly installed edition of Visual Studio.

> ARM64 native versions of Visual Studio aren't supported for Xbox development.

<a id="ID4EW"></a>


## In this section

[Visual Studio 2026 support notes](./vs-2026-support-notes.md)
Describes GDK support for Visual Studio 2026.

[Visual Studio 2022 support notes](./vs-2022-support-notes.md)
Describes GDK support for Visual Studio 2022.

[Visual Studio 2019 support notes](./gr-vs-2019-support-notes.md)
Describes GDK support for Visual Studio 2019.


[Project templates in Visual Studio for Xbox One development](./durango-visual-studio-templates.md)
Provides information about how the GDK installs several Visual Studio C++ project templates for making Xbox One titles.


[Visual Studio properties for Xbox One Development](./durango-property-pages.md)
Provides information about the GDK having custom Visual Studio property pages that are used to configure Xbox One projects.

[Xbox Gaming Explorer](./xbox-gaming-explorer.md)
Describes the Xbox Gaming Explorer. It's a window that's hosted within the Visual Studio IDE that streamlines common console-related developer workflows, primarily around debugging, launching processes, and monitoring the status of your consoles.

[Xbox System Monitor](./xbox-system-monitor.md)
Describes the Xbox System Monitor. It's a window that's hosted within the Visual Studio IDE that presents a Task Manager-like view of the state of the console the monitor is connected to.

[Xbox Game View](./xbox-game-view.md)
Describes the Xbox Game View. It's a window that's hosted within the Visual Studio IDE that shows a video stream of the game that is currently running on the console the view is connected to.

[Xbox Gaming Project Control](./xbox-gaming-project-control.md)
Describes the Xbox Gaming Project control. It's a window that's hosted within the Visual Studio IDE that provides a central location in which to manage all console-related Visual Studio project settings.

[Debugging with Visual Studio](./gr-vs-debugging-with-visualstudio.md)
Describes how to use Visual Studio in various debugging scenarios.

[Build configurations for Xbox One and Xbox Series X&#124;S](./vs-cross-gen.md)
Describes how to use Visual Studio to build Xbox One and Xbox Series X&#124;S versions of your title.

[Using Clang/LLVM with the Microsoft Game Development Kit (GDK)](./vs-clang.md)
Describes how to use the Clang/LLVM support in Visual Studio to build gaming projects.

[How to: deploying game resource files by using Visual Studio](./how-to-deploy-resources.md)
Describes how to deploy game resource files by using Visual Studio. When you use it to deploy or launch an Xbox One project, the contents of the `Gaming.Xbox.XboxOne.x64\Layout\Image\Loose` project subdirectory are deployed to the console. When you build an Xbox One project, compiled application files are automatically copied to this directory and deployed.


[How to: enabling multiple build configurations in a single deployment](./multiple-build-configurations.md)
Describes how to enable multiple build configurations in a single deployment. Xbox One projects can be set up to allow executables that are built with different configurations (for example, debug and release) to deploy to and run in the same directory on the Xbox One console.


[Xbox Compiler Technology](./compiler-technology.md)
Describes Xbox One compiler technology. The compiler for the GDK is the Visual C++ x64 complier that ships with Visual Studio.


[Deployment Errors](./deployment-errors.md)
Describes deployment errors. Checks added in the May 2014 release might cause a deployment error in Visual Studio under certain circumstances.


[Table of intrinsics](./table-of-intrinsics.md)
Lists the Visual Studio intrinsic functions, and whether they're available on Xbox One.


[Microsoft Game Development Kit on Xbox preprocessor definitions](./preprocessor-definitions.md)
Lists the preprocessor definitions that are specific to GDK Xbox development.


[Compiler and linker switch recommendations](./compiler-switch-recommendations.md)
Describes the various Visual C++ compiler and linker switches recommended for GDK Xbox development.


[Additional Compiler Resources](./compiler-resources.md)
Lists presentations, documentation, and blog post resources for Visual C++ development for GDK Xbox development.


<a id="ID4EFD"></a>

## See also

[Tools](../_content/TOC.md)

