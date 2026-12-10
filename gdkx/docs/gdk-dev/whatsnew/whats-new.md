---
author: dkushmerick
ms.author: dmcmahon
title: "What's new in the Microsoft Game Development Kit (GDK)"
description: "Highlights features, tools, and documentation introduced in supported Microsoft Game Development Kit releases."
kindex:
- What's New
- Release notes
ms.topic: article
edited: '10/22/2026'
ms.date: '10/22/2026'
permissioned-type: public
monikerRange: '>=gdk-2510'
---

# What's new in the Microsoft Game Development Kit (GDK)


<!--- # What's new in the October 2026 Microsoft Game Development Kit  --->

## What's new in the October 2026 Microsoft Game Development Kit

The Microsoft Game Development Kit (GDK) is a complete set of tools, APIs, extensions, and programming models that can be used across current and future Microsoft Gaming platforms and initiatives. The GDK's design and features are driven by your feedback about how you like to develop games. For a complete introduction, see [Welcome to the Microsoft Game Development Kit](../intro/welcome.md).

In addition to many bug fixes, this release includes the following new features.    
  
## Table of contents

[Packaging](#packaging)  
[Developer tools](#developer-tools)  
[GDK](#gdk)  
[Samples](#samples)  

___

### Packaging

#### MSIXVC2 for PC games

MSIXVC2 is now the default PC packaging format. Building on the preview introduced in the April 2026 (2604) GDK, MSIXVC2 is now the default for games built with the Microsoft GDK and is fully supported across the publishing, ingestion, licensing, and download stack.

Key general availability (GA) improvements include the following:

- **Version-aware licensing**. Per-version encryption keys flow through CELS and Catalog.
- **Production-scale ingestion**. Hardened deduplication, version validation, integrity checks, and scan workflow scale.
- **Platform GA**. Retail-ready download, install, and update on PC, with full Gaming Services integration.
- **Telemetry parity**. Install and network speed reports cover MSIXVC2 alongside MSIXVC1.
- **Middleware enablement**. Unity and Unreal engine paths for MSIXVC2 packaging.
- **XPlaytest support**. The playtest publishing pipeline supports MSIXVC2 packages end-to-end.

#### Publisher Content packages

PC and console games can now ship Publisher-hosted Content, a new package type that lets game publishers host and update content on their own CDNs while the platform continues to manage installation, background download, integrity, and the user experience.

For more information, see [Publisher Content packages](../../features/common/packaging/packaging-publisher-content.md).

___

### Developer tools

#### XBOX Test Account CLI

`XblTestAccount.exe`, new in the October 2026 GDK, signs an XBOX test account in to a sandbox once, caches the credential, and then reads or changes the account's privileges and privacy settings without any UI. Use it to script restricted-account tests, such as blocking privilege 254 (Multiplayer Sessions) to check how your title responds, or to sign accounts in ahead of time so `XblPlayerDataReset.exe` can run unattended.

#### PIX

A new command-line tool, `convertpevt.exe`, converts `.pevt` offline timing captures from Xbox Series X|S consoles into `.xpix` captures without opening PIX, so programmatic captures taken with `PIXBeginCapture` can be processed in automated workflows. The tool is installed in the GDK `bin` folder; run `convertpevt --help` for usage, options, and exit codes. Also available in the April 2026 GDK Update 3. [62625022]

___

### GDK

#### GDK layout deprecation

The October 2025 and April 2026 GDK releases include both the simplified and legacy layouts. Beginning with the October 2026 GDK, setup installs only the simplified layout by default. The legacy layout can still be selected as an optional installation, but it is deprecated and is no longer the recommended development path.

The legacy layout will no longer be supported and will be removed from the installer starting with the April 2027 GDK release.

#### AMD Compiler Optimizer (ACO) in GDK

Experimental new shader compiler for XBOX consoles (Xbox Series X|S) based on ACO from Mesa

XBOX is working to bring further optimizations to game developers' shader compilation and runtime performance via an experimental new shader compiler. Developers can use this compiler as an optimization tool and may find significant improvements in compilation and runtime performance compared with the standard XBOX shader compiler. In our initial testing and evaluation, developers have seen improvements in the range of 2-16%, depending on game engine, content, and current shader bottlenecks. Please see the documentation and samples for more information and connect with us via the developer forums or your developer account manager.

___

#### AMD FSRâ„¢ Upscaling 4

Developed in collaboration with AMD, this sample demonstrates AMD FSRâ„¢ Upscaling 4 on Xbox Series X|S. FSR4 uses machine learning to reconstruct high-resolution images from lower-resolution rendering, combining information across frames to improve image quality. Compared with FSR 3.1 upscaling, it improves temporal stability, preserves fine detail, and reduces ghosting. The sample provides a starting point for developers integrating FSR4 upscaling into their Xbox titles. (gpuopen.com)

### Samples

For a complete list of samples included with the Microsoft Game Development Kit (GDK), see [Microsoft Game Development Kit samples](../development-downloads/gdk-samples-home.md).

