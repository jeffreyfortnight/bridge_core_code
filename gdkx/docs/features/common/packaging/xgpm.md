---
title: "XBOX Game Package Manager"
description: "Use XBOX Game Package Manager to create game packages and upload them to Partner Center."
kindex:
- XBOX Game Package Manager
author: dmcmahon
ms.author: dmcmahon
ms.topic: article
edited: 10/13/2026
ms.date: '10/13/2026'
permissioned-type: public
---

# XBOX Game Package Manager

XBOX Game Package Manager (XGPM) is an open-source Windows desktop app that provides a user-friendly graphical user interface for Package Uploader and MakePkg. You can view the source code and contribute in the [XBOX Game Package Manager GitHub repository](https://github.com/microsoft/PackageUploader). This app simplifies both package creation and upload operations with the following key features.

## Package creation

- **GDK integration**: Uses your installed Microsoft Game Development Kit (GDK) to create game packages directly from loose game files
- **Simple configuration**: Point to the folder that contains your MicrosoftGame.config file
- **Custom layout support**: An option to specify a custom layout XML file for advanced packaging scenarios
- **Output directory selection**: Choose where the packaged files are saved

## Package upload

- **Streamlined workflow**: Select your package, branch, and market group in a simple interface
- **Status monitoring**: Track upload progress in real time with visual indicators
- **Browser-based authentication**: Authenticate seamlessly by using your default browser
- **Multi-tenant support**: An advanced option to specify a tenant ID if your account has access to multiple tenants

## Benefits

- **Smart packaging**: Automatically analyzes your .config and loose files to optimize packaging and has manual override options when needed.
- **No JSON configuration files**: Create and upload packages without writing JSON configuration files
- **Visual progress**: Monitor packaging and upload progress through a visual interface
- **Simplified authentication**: Uses browser-based authentication to eliminate the need for client secrets or certificates
- **Error handling**: Provides clear error messages and troubleshooting guidance through the UI

To use XBOX Game Package Manager, download the latest version from the [Releases page](https://github.com/microsoft/PackageUploader/releases/latest) and run `XboxGamePackageManager.exe`.

## MSIXVC2 support

XBOX Game Package Manager can create MSIXVC2 packages from loose files and upload the resulting packages when used with the April 2026 GDK or later. For the release timeline and the corresponding `makepkg /msixvc2` option, see [PC packaging improvements](./overviews/packaging-msixvc2-overview.md).

> [!NOTE]
> XBOX Game Package Manager currently creates an MSIXVC2 package from loose files before uploading the built package. It doesn't support selecting a loose-content directory in the upload workflow or performing the one-step package-and-upload operation provided by `makepkg upload /d`. Support for that one-step workflow is planned for a future release.

