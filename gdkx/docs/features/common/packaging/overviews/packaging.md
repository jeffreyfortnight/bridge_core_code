---
author: jgup
title: "Overview of packaging"
description: "Understand XBOX console and PC package formats, installation chunks, content updates, and the makepkg packaging workflow."
kindex:
- Packaging Overview
ms.author: jgup
ms.topic: article
edited: 09/10/2026
ms.date: '09/10/2026'
permissioned-type: public
---

# Overview of packaging

## Packaging for XBOX and PC

Use the Microsoft Game Development Kit (GDK) packaging tools to prepare games for XBOX consoles and Windows PCs. The workflow is the same across platforms: prepare game content and `MicrosoftGame.config`, define an installation layout, create a package, test it, and upload it to Partner Center.

| Target | Package format | Package extension |
|--------|----------------|-------------------|
| XBOX consoles | XVC | `.xvc` |
| PC, original packaging | MSIXVC | `.msixvc` |
| PC, packaging with the `/msixvc2` option | MSIXVC2 | `.msixvc` |

The same `makepkg.exe` tool supports all three formats. The `/msixvc2` option is an evolution of PC packaging, not a separate toolchain. It changes segmentation, compression, and distribution encryption while retaining your configuration and game file-access APIs. See [PC packaging improvements](../overviews/packaging-msixvc2-overview.md) for details and release-specific defaults.

Your layout file groups content into **chunks** for streaming installation and Intelligent Delivery. These control which files are installed and when. They are distinct from the data **segments** used internally to identify unchanged content during updates.

## Getting started

The following articles get you started creating sideloadable packages for testing installations on both PC and XBOX consoles.

[Package and upload a PC game](./packaging.md)

[Package a PC game in original MSIXVC](../overviews/packaging-getting-started-for-PC.md)

[Getting started packaging for XBOX consoles](../overviews/packaging-getting-started-for-console.md)

## Encryption

An app package contains executable code, game data, and configuration metadata. For XBOX console XVC packages, content is encrypted in the following contexts:

*  On optical disc media

*  While stored on and transmitted from the package's content distribution network, if the package is downloadable

*  While installed on a console

*  While installed on an external hard drive that is formatted for games and apps and that is connected to a console

On a PC, installed game data files are accessible unencrypted. Executables designated in `MicrosoftGame.config` remain encrypted and can be launched but not read as ordinary data files. Packaging by itself doesn't constitute a complete digital rights management (DRM) solution for PC games. See [PC package encryption and content protection](./packaging.md).

> [!NOTE]
> Certain parts of an app package are always stored unencrypted&mdash;even on the content distribution network. This rule includes the app's MicrosoftGame.config and any icons, images, and strings referenced by that MicrosoftGame.config. Tags used in the layout.xml for the purpose of Intelligent Delivery are also stored unencrypted in the package.  

App contents might span multiple packages. This organization supports downloadable content and cross-title sharing. Packages can specify a set of files that must be installed for the app to run. These packages can also specify additional files that are loaded on demand, and files in additional packages that can be downloaded after the purchase.

## Advantages of an app package's organization

### Time to begin playing after install is reduced

Because apps start as soon as the minimum required set of code and resources have been loaded, time to begin playing the game following install is reduced. Additional resources will continue to load in the background, though when the game is running, the downstream bandwidth will be throttled. User can begin playing the game as soon as their first playable chunk is installed. 


### Chunks can be tagged as language-specific or hardware-specific

Games that have large amounts of localized content can tag it such that only the necessary localized content is installed, according to the language configuration of the system. Games can also tag content needed only on certain hardware configurations, such as 4K textures for supporting highest-fidelity rendering on XBOX One X and XBOX Series consoles.


### The title can dynamically change the chunk installation order

The order in which chunks are installed can be changed dynamically in response to user selection while playing the game, for example, selecting a particular mode or map.


### Order of loading can change dynamically

The order in which app packages are installed can be changed dynamically. As a result, installation can be adjusted to provide the content and features that a user is engaging. 


### Apps targeting PCs can declare dependencies on common redistributable frameworks

Apps that need frameworks like C runtimes or DX redistributables can reference them statically; from within their package manifests. Windows 10 automatically ensures that the frameworks are installed as part of the acquisition and installation of the app. Updates to these frameworks for bug and security fixes are also handled automatically.


### Apps targeting PCs can include their own setup packages that are triggered as part of the app installation

If custom software must be installed alongside the app, the necessary setup package can be included within the app package. In addition, the app can declare an action that occurs upon installation and invokes the custom software setup. Any update to this software must be handled by including an updated version of the custom software setup package in an updated version of the app package. The setup package is again invoked as part of the main app package's update to ensure the new custom software is updated. App uninstall won't automatically uninstall accompanying custom software since it can't be guaranteed that other installed apps happen to be dependent on this.


### Package uploading and publishing

Package uploading and publishing can be automated by using the Package Uploader open-source tool. Package Uploader is a .NET 5.0-based cross-platform application and library that enables game developers to interact programmatically with Partner Center. For more information, see [Automating package uploading](../features\common\packaging/package-uploader.md).

For more information about installing apps, see [Streaming Installation and Intelligent Delivery: an overview](streaming_install-intelligent_delivery.md).  

## Enable PC packaging improvements

In the October 2026 GDK workflow, add `/msixvc2` to enable content-based segmentation and built-in compression for PC packages. These improvements reduce overhead and allow unchanged file content to be reused even when files move between installation chunks.

The option also enables `makepkg upload` to package and upload loose files in one command. Use an explicit `/branch` destination; when neither `/branch` nor `/flight` is specified, uploads default to `main`.

For examples and the release timeline, see [PC packaging improvements](../overviews/packaging-msixvc2-overview.md).

## Related topics

[Packaging](./packaging.md)  
[PC packaging improvements](../overviews/packaging-msixvc2-overview.md)  
[Package and upload a PC game](./packaging.md)  
[Package a PC game in original MSIXVC](../overviews/packaging-getting-started-for-PC.md)  
[Getting started packaging for XBOX consoles](../overviews/packaging-getting-started-for-console.md)  
[MicrosoftGame.config](../reference\system\microsoftgameconfig\elements/gc-microsoftgameconfig-toc.md)  
[Deploying your title to your XBOX dev kit (NDA topic)](../gdk-dev\console-dev\dev-kits\concepts/deployment.md)  
[Automating package uploading](../features\common\packaging/package-uploader.md)



