---
author: zachhooper
title: "Getting started with Unity"
description: "Describes how to integrate the GDK with your Unity PC game."
kindex:
- Integrating the GDK with your PC Unity game
- Unity, integrating with the GDK
- Xbox services, Unity GDK integration
- Xbox services, Unity GDK integration for PC
- 'Xbox services, Unity GDK integration for PC: get started'
- Xbox services, Integrating the GDK with your PC Unit game
- Xbox services, Unity
- Xbox services, Unity integration
ms.author: zachhooper
ms.topic: tutorial
edited: 00/00/0000
user-access-banner: true
ms.date: '08/13/2026'
permissioned-type: public
---

# Getting started with Unity  

## Overview  

This article explains how to get started with Unity as you integrate Microsoft Game Development Kit (GDK) components into your project. It outlines the different types of Unity packages, shows you how to set them up, and describes the functionality included in each package.

The latest [Microsoft GDK packages for Unity](https://aka.ms/unity_gdk_announce), codeveloped by Microsoft and Unity, provide the capability to target Windows x64, XBOX Series X\|S, and XBOX One console devices with the same configuration and code base.  

## Prerequisites  

> [!IMPORTANT]
> Unity provided an important security update advisory that affects specific versions of the Unity Engine. For more information, see [Unity Security Update Advisory](https://aka.ms/unity_security).

To use the GDK packages for Unity, you need the following prerequisites:  

* [Unity Editor Version 2021.3 or later](https://aka.ms/unity_gdk_engine)
* [Visual Studio 2019 (16.9) or later](sdk-and-tools.md#install-visual-studio)
* [Windows SDK (22000 or later)](sdk-and-tools.md#IDWSDK)
* [Windows 10 (1809 or later) or Windows 11](set-up-dev-pc.md#software-requirements)
* [October 2023 GDK Update 4 or later](https://aka.ms/gdkdl)
* [Valid Unity license if targeting XBOX consoles](https://aka.ms/unity_gdk_license)

For more information about package requirements, see the Unity [requirements and installation document](https://aka.ms/unity_gdk_requirements).

## GDK packages for Unity  

Unity distributes several GDK packages. Each package adds specific capabilities to your project and to the Unity Editor. You can find the GDK Unity packages and more details on the Unity [download portal](https://aka.ms/unity_gdk_downloads).  

You must belong to an XBOX Developer program, like ID@XBOX, and request access to the Unity XBOX Discussions site from your Microsoft representative before you can access the GDK XBOX console packages. The packages necessary to start PC development are available publicly and are found at [Microsoft GDK Package Releases](https://aka.ms/unity_gdk_packages).  

The full list of packages is as follows.  

* Microsoft GDK API package for Unity (PC and console)
* Microsoft GDK Tools package for Unity (PC and console)
* Microsoft GDK Intelligent Delivery package for Unity (PC and XBOX Series X\|S)
* Microsoft GDK Tools for XBOX package for Unity (Console only)
* GXDK Input System package for Unity (Console only)
* Game Core Render Pipeline package for Unity (Console only)

The [Microsoft GDK API package for Unity](https://aka.ms/unity_gdk_api) provides C# wrappers for native APIs that run on PC, XBOX Series X\|S, and XBOX One. The package provides access to XBOX network services, including achievements, cloud saves, and leaderboards.  

The [Microsoft GDK Tools package for Unity](https://aka.ms/unity_gdk_tools) provides the necessary integration for development workflows within Unity to create a Microsoft Game Configuration file and package your PC game with the GDK for submission to the Microsoft Store.  

The **Microsoft GDK Intelligent Delivery package for Unity** adds Intelligent Delivery support for XBOX games on PC and XBOX Series X\|S, so you can author Intelligent Delivery features and recipes and map Addressable asset groups to Intelligent Delivery chunks. This package requires Unity 6.5 (6000.5) or later and Addressables 2.6 or later. For more information, see [Intelligent Delivery](#intelligent-delivery) later in this article.  

The **Microsoft GDK Tools for XBOX package for Unity** extends the GDK Tools package with integration for developer workflows for XBOX Series X\|S and XBOX One consoles, including packaging your console GDK game for submission to the Microsoft Store.  

The **GXDK Input System package for Unity** provides console-specific functionality to the Unity Input System when targeting XBOX Series X\|S or XBOX One consoles.  

The **Game Core Render Pipeline package for Unity** provides console-specific functionality to use the Unity Scriptable Render Pipelines (SRP) such as the Universal Render Pipeline (URP) or the High Definition Render Pipeline (HDRP) on XBOX Series X\|S or XBOX One consoles.  

## Unity Editor add-ons for console  

Install the Unityâ€‘provided **Editor Add-ons provided by Unity**. It enables the build profiles and project settings that are required to configure, build, deploy, and launch your game on XBOX Series X\|S and XBOX One consoles directly in the Unity Editor.

These add-ons are .exe installers that provide additional functionality to each editor. You must install them on each machine using the Unity Editor to unlock these capabilities. After you install the add-ons, the associated Unity Editor version in the Installs tab of the Unity Hub lists them as supported capabilities. Any projects using that version of the Unity Editor can now enable XBOX Series X\|S and XBOX One GDK project settings and build profiles.  

The following screenshot shows the Unity 6 version of the Unity Editor with both add-ons installed.

**Figure 1.  Unity 6 version of the Unity Editor with both add-ons installed.**

![Unity 6 version of the Unity Editor with both add-ons installed.](unity-both-add-ons.png)  

## Package, add-on, GDK, and engine compatibility  

Get the **Microsoft GDK API and Tools packages for Unity** from the Unity Registry through the Package Manager in the Unity Editor. The version that appears aligns with the active Unity Editor version when you use Unity 2021.3.47f1, 2022.3.55f1, 6000.0.31f1, or a later release.  

For details about GDK and engineâ€‘version compatibility for each release of the GDK API package for Unity, see the documentation at [Microsoft GDK Package Releases](https://aka.ms/unity_gdk_packages_1.30). These packages support the GDK obtained from [GitHub](https://github.com/microsoft/GDK) and the GDK obtained from the [XBOX Developer Downloads portal](https://aka.ms/gdkdl).

Get the **Microsoft GDK Intelligent Delivery package for Unity** from the Unity Registry through the Package Manager in the Unity Editor. This package requires Unity 6.5 (6000.5) or later and the [Addressables](https://docs.unity3d.com/Packages/com.unity.addressables@latest/index.html) package version 2.6 or later. For more information, see [Intelligent Delivery](#intelligent-delivery) later in this article.

Get the **Microsoft GDK Tools for XBOX package for Unity** from a direct download link from the Unity XBOX Discussions site. This package is compatible with Unity Editor versions 2021.3.45f1, 2022.3.49f1, 6000.0.22f1 or later. For more information about requirements for this package, see this [Unity XBOX forum post](https://aka.ms/unity_gdk_tools_console). This package is only supported with the GDK that's downloaded from the [XBOX Developer Downloads portal](https://aka.ms/gdkdl). This package appears in the Unity Editor only when you install the **XBOX Series X\|S and XBOX One Add-ons for Unity Editor**.

Get the **GXDK Input System package for Unity** from a direct download link from the Unity XBOX Discussions site. For more information about requirements for this package, see this [Unity XBOX Discussions post](https://aka.ms/unity_gdk_input_console). This package is only supported with the GDK downloaded from the [XBOX Developer Downloads portal](https://aka.ms/gdkdl). This package requires the **XBOX Series X\|S and XBOX One Add-ons for Unity Editor** to be installed before it appears in the Unity Editor.  

Get the **Game Core Render Pipeline Package for Unity** from a direct download link from the Unity XBOX Discussions site. For more information about requirements for this package, see this [Unity XBOX Discussions post](https://aka.ms/unity_gdk_render_console). This package is only supported with the GDK downloaded from the [XBOX Developer Downloads portal](https://aka.ms/gdkdl). This package requires the **XBOX Series X\|S and XBOX One Add-ons for Unity Editor** to be installed before it appears in the Unity Editor.  

Get the **XBOX Series X\|S and XBOX One Add-ons for Unity Editor** from a direct download link from the Unity XBOX Discussions site. For more information about requirements for these add-ons, see this [Unity XBOX Discussions post](https://aka.ms/unity_gdk_downloads) These add-ons are only supported with the GDK downloaded from the [XBOX Developer Downloads portal](https://aka.ms/gdkdl).  

## Integrate packages into your project  

To get started with the Microsoft GDK API and Tools packages for Unity, follow these steps.  

1. Select the **Start** button, and then select **Package Manager**.
1. Select the **Unity Registry** option from the right column.
1. In the **Search** box, enter **gdk**, and then wait for the list to refresh.
1. Select the **Microsoft GDK API** package, and then select **Install**.
1. After the installation is finished, select the **Microsoft GDK Tools** package and then select **Install**.
1. Close the Package Manager after both packages are installed.

Here's an overview of searching for the packages in the Unity registry in Unity 6.

**Figure 2.  Overview of searching for the packages in the Unity registry in Unity 6.**

![Overview of searching for the packages in the Unity registry in Unity 6.](unity-searching-for-packages.png)

For the XBOX console-specific packages, get them from the Unity XBOX Discussions download portal. Add these packages locally to the project.

1. Select the **Start** button, and then select **Package Manager**.
1. Select **+**, and then select **Add package from tarball**.
1. Go to your .tgz extension downloaded package.
1. Select it, and then install it to your project.

**Figure 3.  Packages locally installed in a project in Unity 6.**

![Packages locally installed in a project in Unity 6.](unity-packages-locally-installed.png)
  
The Unity packages are associated with your Unity project. When you create a new Unity project, you must reacquire and reinstall these packages for that project. Users who open a Unity project that already includes these packages don't need to download them again from the registry to use the functionality. 

> [!NOTE]
> You need to install the XBOX Series X\|S and XBOX One add-ons for each Unity Editor installation. These add-ons unlock the capabilities to configure, build, deploy, and launch on these devices.

## Configure your project to be GDK aware  

This section covers the initial integration of your project to be GDK aware.  

### Create GDK settings asset  

After you install the Microsoft GDK API and Tools packages for Unity in your project, you get additional menu options. One of these options is a GDK-specific set of assets, which you use to generate a GDK Settings Asset. This step adds GDK-specific settings to your Project Settings that you use to configure your GDK product directly within Unity. For more information about managing your GDK Settings in Unity, see [GDK Settings](https://aka.ms/unity_gdk_settings).  

Example of GDK Settings Asset being created in Unity 6.

**Figure 4.  GDK Settings Asset being created in Unity 6.**

![GDK Settings Asset being created in Unity 6.](unity-creating-gdk-settings-asset.gif)
  
If you install the GDK Tools for XBOX package and the XBOX add-ons, the GDK Settings have multiple tabs for each platform. You can create platform-specific settings and .config files from them. Your project might contain more than one GDK Settings Asset, but only one asset can be active at a time.

The following shows an example of GDK Settings being created for XBOX Series X\|S and XBOX One in Unity 6.

**Figure 5.  GDK Settings being created for XBOX Series X\|S and XBOX One in Unity 6.**

![GDK Settings being created for XBOX Series X\|S and XBOX One in Unity 6.](unity-creating-gdk-settings-asset-xs-one.gif)

### Create a Microsoft Game Config Asset  

After you create your GDK Settings Asset, add a Microsoft Game Config Asset to your project. This step generates the necessary files to configure your project to work with GDK-specific features and capabilities. For more information about managing your Microsoft Game Configuration file in Unity, see [Microsoft Game Configuration file](https://aka.ms/unity_gdk_gameconfig).  

The following shows an example of a Microsoft Game Config Asset being created in Unity 6.

**Figure 6.  Microsoft Game Config Asset being created in Unity 6.**

![Microsoft Game Config Asset being created in Unity 6.](unity-creating-game-config-asset.gif)

### Associate your Microsoft Game Config with your GDK Asset  

After you create your Microsoft Game Config, open the **GDK Project Settings** and associate your Microsoft Game Config with the project. This step ensures that the .config file is used for that platform as part of the build and packaging steps.  

The following example shows associating your Microsoft Game Config in Unity 6.

**Figure 7.  Associating your Microsoft Game Config in Unity 6.**

![Associating your Microsoft Game Config in Unity 6.](unity-associating-game-config.gif)
  
### Edit your Microsoft Game Config Asset  

The GDK Tools package integrates with the Unity Editor, allowing you to view and update the Microsoft Game Config asset directly in Unity. When you select this asset in the Project window, its configurable GDK settings appear in the Inspector. For more information about managing your Microsoft Game Config file in Unity, see [Microsoft Game Configuration file](https://aka.ms/unity_gdk_gameconfig).  

The following example shows editing your Microsoft Game Config file in Unity 6:

**Figure 8.  Editing your Microsoft Game Config in Unity 6.**

![Editing your Microsoft Game Config in Unity 6.](unity-editing-game-config.gif)

### Associate your GDK game with your Microsoft Partner Center product  

As part of the GDK Tools package integration, the Microsoft Game Config Editor enables you to use a built-in wizard to easily associate your GDK game with your Partner Center product. Sign in by using a Microsoft account that has permission to access the Partner Center product you want to associate your GDK game with. 

After your project successfully associates with Partner Center, the wizard shows which values it automatically maps from Partner Center to your projectâ€™s Microsoft Game Config Asset. For more information about creating your product in Partner Center and accessing XBOX service capabilities, see [Setting up an app or game at Partner Center, for Managed Partners](https://aka.ms/gdk_partnercenter).  

> [!NOTE]
> For more information about necessary permissions for each user to properly associate with the Microsoft Store, see [Associating with the Microsoft Store](https://aka.ms/unity_gdk_storewizard).

The following example shows starting the Store Association wizard within Unity 6. 

**Figure 9.  Starting the Store Association wizard within Unity 6.**

![Starting the Store Association wizard within Unity 6.](unity-store-association-wizard.png)

> [!NOTE]
> To properly use the Store Association wizard, get the Publisher information from the **Package/Identity/Publisher** row in Partner Center, and then enter it in the **Publisher** field in the Microsoft Game Config Editor.

## Use C# wrappers for access APIs  

The Microsoft GDK API package for Unity provides a set of C# wrappers for native GDK APIs. Use these wrappers to directly access GDK APIs in your Unity project. For more information about accessing GDK APIs, see [Using C# wrappers for GDK APIs in your Unity project](./features/gdk-unity-api-wrappers.md).  

The following example shows the C# wrappers within the Microsoft GDK API package for Unity in the Packages window.  

**Figure 10.  C# wrappers within the Microsoft GDK API package for Unity in the Packages window.**

![C# wrappers within the Microsoft GDK API package for Unity in the Packages window.](unity-csharp-wrappers-packages-window.png)

## Using Visual Studio and Unity  

Visual Studio provides a Gaming Workload, as part of the Visual Studio Installer, for direct integration with Unity. For more information about the Visual Studio Tools for Unity extension, see [Quickstart: Configure Visual Studio for cross-platform development with Unity](https://aka.ms/unity_visualstudio).

## Using samples  

Three sets of Unity samples are available for referencing code when youâ€™re building your project.

### Unity registry samples  

The first set of samples comes with the Microsoft GDK API package for Unity. After you download the package, these samples are in the **Samples** tab of the Microsoft GDK API entry in the Unity Registry. This image shows where the samples appear in the Unity Editor.

**Figure 11.  Samples tab within the Microsoft GDK API entry in the Unity registry after being downloaded.**

![Samples tab within the Microsoft GDK API entry in the Unity registry after being downloaded.](unity-registry-samples.png)

  
These samples demonstrate basic interactions with systems like Achievements, Cloud Saves, Game Saves, In-Game Store behavior, Leaderboards, Sign-In, Speech Synthesizer, and User behavior. For more information about these samples, see [Samples overview](https://aka.ms/unity_gdk_samples).  

> [!NOTE]
> These samples have dependencies on the Unity Input System package. For more information about the Unity Input System and how to install the package, see [Input System](https://aka.ms/unity_gdk_input).  

### Unity GDK samples  

In addition to the samples provided from the Unity registry, the GDK download includes a set of samples. They demonstrate more advanced use of APIs and are as follows.  

* **UnityAchievements:** Demonstrates usage of `XblAchievement` APIs to query and update achievement progress.
* **UnityInGameStore:** A complete in-game store experience that you can configure to run as any game. It demonstrates most `XStore` APIs to query catalog offerings, user entitlements, and license products.
* **UnityLeaderboardsTitleManaged:** Demonstrates the use of title-managed leaderboards to update and query user statistics, and to query social and global leaderboards.
* **UnitySimpleMPSD:** A basic multiplayer session sample that uses Multiplayer Session Directory (MPSD) and SmartMatch APIs for session management and matchmaking.
* **UnityRumble:** A simple multiplayer game that uses Multiplayer Manager (MPM) and Microsoft Azure PlayFab Party to create, join, matchmake, and leave multiplayer sessions. It updates session state, shares gameplay data, and communicates over chat.
* **UnityRumblePlayFabMultiplayer:** Similar to UnityRumble but uses Microsoft Azure PlayFab Multiplayer for session management and matchmaking instead of MPM.
* **UnitySimpleHttpCall:** Demonstrates the use of XBOX networking HTTP calls to send and receive messages as a string or byte array.
* **UnitySimpleWebSockets:** Demonstrates use of HTTP Client Web Sockets to send and receive binary or string messages to a preconfigured web socket end point.
* **UnitySimplePLM:** A basic sample that shows how to detect and respond to process lifetime management (PLM) events.
* **UnityAssetWorkflow (XBOX only):** Demonstrates the use of XBOX console resources and tooling APIs to facilitate quick iteration of game assets.

You can view and get these samples from the [XBOX GDK Samples GitHub](https://aka.ms/gdk_unity_samples). In addition to these samples, three private samples (UnityRumble, UnityRumblePlayFabMultiplayer, and UnityAssetWorkflow) are available from the [XBOX Developer Downloads portal](https://aka.ms/gdkdl). 

Here's an example of the sample name in the list of builds under the GDK file type in the download portal.

**Figure 12.  Sample name in the list of builds under the GDK file type in the download portal.**

![Sample name in the list of builds under the GDK file type in the download portal.](unity-sample-name-in-download-portal.png)

### Unity HandheldBestPractices sample

The **Unity HandheldBestPractices sample** provides best practices and managed C# code examples that you can integrate into your Unity games when you build for Windows handheld devices, like ROG XBOX Ally.

You can get this sample from the [Unity Handheld Best Practices Sample](https://aka.ms/hhexpsample_unity) GitHub site.

> [!NOTE]
> The Unity Handheld Best Practices sample doesn't use the GDK directly. Instead, it shows how to use Windows APIs effectively when you build for Windows handheld gaming scenarios.

## Build and package your project  

This section describes how to build and package your project in Unity.  

### Localization and packaging settings  

As part of your GDK settings for the Windows platform, specify whether Unity builds shell visuals, includes localized assets, and creates a package during the build process. You don't need to configure specific **Build Profiles** settings for Windows packaging. For more information about packaging settings, see [Package creation settings and encryption methods](https://aka.ms/unity_gdk_msixvc).  

The following image shows an example of setting those GDK Settings values in Unity 6.  

**Figure 13.  Setting the GDK Settings values in Unity 6.**

![Setting the GDK Settings values in Unity 6.](unity-setting-gdk-settings.png)  

For console, your project includes the [Microsoft GDK Tools for XBOX](https://aka.ms/unity_gdk_tools_console) package. Set **Shell Visuals Mode** to **Copy Only**. This setting ensures that the Microsoft Store images copy into the build folder before packaging, so you don't need to copy them yourself.

To set the package encryption method for console, select **Project Settings** > **Player** > **Publisher Settings**. The XBOX targets include a **Package Encryption** setting. Use the **Development** option when building a package that you want to sideload for local testing (when using **Build and Deploy** or `xbapp install`). Use **Submission** for packages that you upload to Partner Center and then install from the Microsoft Store.  

Unity configures console package generation on the **Build Profiles** page. Change the target platform to **XBOX One** or **XBOX Series**, depending on the device you plan to build for. To create a local package that you can sideâ€‘load, set **Build Type** to **Development player**. To produce a package for uploading to Partner Center, set **Build Type** to **Master player**. Then set **Deploy Method** to **Package**.

For a console sideloadable package built with **Development** encryption, you can use the **Build and Run** option to deploy to your console. This option creates a loose folder build, runs makepkg.exe with test signing, and installs and launches the package on your default Development Kit.  

A package built with the **Submission** encryption can't be sideloaded. It must be uploaded to Partner Center, and then installed from the Microsoft Store.  
  
### Intelligent Delivery

Intelligent Delivery divides your package into chunks that install on demand, so players can start playing sooner and download only the content they need, such as a single language or a specific set of assets. This capability especially benefits players on storage-constrained [handheld devices](../../handheld/handheld-guidance.md). For more information about the underlying platform feature, see [Intelligent Delivery](../features\common\packaging\overviews/intelligentdelivery.md) and [Intelligent Delivery: features and recipes](../features\common\packaging/intelligentdelivery-features-recipes.md).

The **Microsoft GDK Intelligent Delivery package for Unity** brings this workflow into the Unity Editor for XBOX games on PC and XBOX Series X\|S. Built on Addressables, the package adds a **GDK Intelligent Delivery Mapper** window that you use to map Addressable groups to chunks, group those chunks into features such as campaign, multiplayer, or high-definition textures, and define recipes that determine what installs by default. The Mapper generates the layout configuration that the Microsoft Store requires, so you don't have to author the packaging XML by hand.

To use the package, you need Unity 6.5 (6000.5) or later and Addressables 2.6 or later. Install it from the Package Manager. For more information, see the [Microsoft GDK Intelligent Delivery package documentation](https://docs.unity3d.com/Packages/com.unity.microsoft.gdk.intelligent-delivery@1.0/manual/index.html) and the [Unity announcement](https://discussions.unity.com/t/unity-ships-support-for-microsoft-gdk-intelligent-delivery-for-xbox-on-pc-using-the-gdk/1731016) on Unity Discussions.

### Build profiles  

Each target platform has its own build profile. Windows reads the GDK Settings file and generates an MSIXVC package in the MSIXVC folder when the build is finished, if the Windows GDK settings specify a package. For more information about build profiles, see [Build an application with the Microsoft GDK API package](https://aka.ms/unity_gdk_build).  

For console platforms, you specify the deployment settings, including packaging, in the platform-specific build settings. These settings also include additional build, deployment, and debugging options. After the build is finished, the output directory contains an XVC package in an XVC folder.  

This example shows the build profiles for each platform in Unity 6.

**Figure 14.  Viewing each platform's build profiles in Unity 6.**

![Viewing each platform's build profiles in Unity 6.](unity-viewing-platform-build-profiles.gif)

### Test your project in Play Mode  

To ensure GDK-based projects work properly in Play Mode, you need to follow additional steps and considerations. For more information about the steps that are required to properly use Play Mode, see [Test your project in Play mode](https://aka.ms/unity_gdk_pie).

### Test your game remotely via XBOX PC Remote Tools  

The XBOX PC Remote Tools let you deploy and launch your Windows build on a remote target device directly from the Unity Editor, without generating a Visual Studio project. After you install the XBOX PC Toolbox on both your development machine and the target device and pair them, you can select **XBOX PC Remote Tools** in the **Build and Run on** dropdown of your Windows build profile. Unity then builds, deploys, and runs your game on the paired device, which enables faster iteration when you test builds on representative hardware.

For setup steps and more information, see [Deploy a Windows application with the XBOX PC Remote Tools](https://aka.ms/unity_remote_docs).

## Additional information  

### Using PlayFab with Unity

For more information about working with PlayFab, which includes direct integration and packages to work within Unity, see the [Unity3D (C#) SDK for PlayFab](https://aka.ms/unity_playfab).

### Windows handheld device detection

As of July 2025, Unity provides support for detecting if a device is a Windows handheld device. This capability was added to SystemInfo.deviceType within the Unity Engine and was included as part of the following releases.

* Unity 6000.2.0b10
* Unity 6000.1.12f1
* Unity 6000.0.54f1

### Getting help  

For help with any issues, see the [Unity XBOX Discussions](https://aka.ms/unity_gdk_forums). If you're not part of the XBOX Developers program and are using the public packages for Windows development, use the [Unity Windows Discussions](https://aka.ms/unity_windows_forums).

If you need help related to GDK-specific articles that aren't specific to Unity integration, post your request on the [XBOX GDK forums](https://aka.ms/gdk_xbox_forums).

### Known issues  

For a list of known issues related to the GDK API package for Unity, see [GDK API package for Unity: Issues and limitations](https://aka.ms/unity_gdk_knownissues).  

For a list of known issues related to the GDK Tools package for Unity, see [Microsoft GDK Tools package: Issues and limitations](https://aka.ms/unity_gdk_tools_knownissues).

### Using earlier versions of Unity  

The Microsoft GDK API and Tools Packages support Unity 2021.3 and later versions of the Unity Editor. Use a supported version of it to get integrated tools, full feature support, and reliable build and run capabilities across all platforms.

If you're using an earlier version of Unity, you can reference the C# wrappers that are provided in the GDK API package to provide your own project-specific interfaces with GDK native APIs. You can also use the Unity Editor to create the MicrosoftGame.config file, set up localization, configure shell visuals, and package your game. 

These processes are manual and don't provide direct Unity Editor integration. If you're unable to upgrade your Unity Editor version and need more guidance about options, contact your Microsoft representative.  

### Deprecated packages

Microsoft no longer distributes the [GDK Unity Package (PC Only)](https://github.com/microsoft/gdk-unity-package) on GitHub. This package is deprecated. Unity developers now use the Microsoft GDK API and Tools packages for Unity. If you have any questions about the GDK Unity Package (PC Only), reach out to your Microsoft representative. 

If you're using the previous GDK Unity Package (PC Only) and need steps for how to migrate, see the [Upgrade guide](https://aka.ms/unity_gdk_upgrade).  

For more information about Unity-provided packages that are now deprecated, see the [Unity XBOX forums](https://aka.ms/unity_gdk_downloads). 

