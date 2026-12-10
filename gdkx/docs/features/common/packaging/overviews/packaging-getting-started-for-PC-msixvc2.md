---
author: dmcmahon
title: "Package and upload a PC game"
description: "Use makepkg to prepare, package, test, and upload a PC game, and enable packaging improvements with the /msixvc2 option."
kindex:
- PC game packaging
- makepkg upload
- MSIXVC2 getting started
- Packaging MSIXVC2 PC
- makepkg getting started
ms.author: dmcmahon
ms.topic: how-to
edited: 10/21/2026
ms.date: '10/21/2026'
permissioned-type: public
---

# Package and upload a PC game

Use `makepkg.exe` to create a PC game package, sideload it for testing, and upload it to Partner Center. This walkthrough uses the October 2026 GDK's `/msixvc2` option to enable content-based segmentation, compression, and other [PC packaging improvements](../overviews/packaging-msixvc2-overview.md).

Both original MSIXVC and MSIXVC2 packages use the `.msixvc` file extension. Your existing `MicrosoftGame.config` and layout mapping files work with either configuration.

For XBOX console games, use the [console packaging procedure](../overviews/packaging-getting-started-for-console.md). Console games use XVC, not the `/msixvc2` option.

## Before you begin

- **Windows 10 build 18362 or later** on your development PC.
- **October 2026 GDK** installed for the commands in this walkthrough. The GDK includes `makepkg.exe`.
- **Partner Center product.** Obtain your publisher identity, package name, and Store ID.
- **Developer mode** enabled on your target test PC.
- **Package testing setting** enabled on the target PC before installation. See [Step 7](#step-7-test-your-package-locally).

> [!NOTE]
> The October 2026 GDK replaces the legacy packaging tool and the temporary `makepkg2.exe` name with the managed `makepkg.exe`. MSIXVC2 is generally available in this release, including certification for public release. Specify `/msixvc2` to select the new format; if you omit this option with `/pc`, `makepkg` creates an original MSIXVC package. For earlier preview restrictions and planned default-format changes in later releases, see [Scope and timeline](packaging-msixvc2-overview.md#scope-and-timeline).

Some packaging improvements are delivered through Gaming Runtime Services updates independently of the GDK.

Run packaging commands from a GDK command prompt. Replace angle-bracket placeholders with your values, without the brackets, and enclose paths that contain spaces in quotation marks. For example, replace `<your_game_folder>` with `"D:\Game Builds\MyGame"`.

## Step 1: Prepare your content

Place all source material for your title in a single directory. Remove any files that the packaging system can't use or that are unsuitable for shipping in retail packages.

Remove the following files if they're present:

- Program database (PDB) files.
- Assets and binaries that reference other PC game stores.
- Universal Windows Platform (UWP) and Appx footprint files, including `AppxSignature.p7x` and `AppxBlockMap.xml`.

## Step 2: Create your MicrosoftGame.config

Create `MicrosoftGame.config` in the root directory of your game content, or use your existing configuration file.

You can create this file manually or by using the [MicrosoftGame.config Editor](../../game-config/MicrosoftGameConfig-Editor.md), which syncs identity and ID values directly from your Partner Center project.

For a sample configuration, see the **Sample MicrosoftGame.config** section in [Package a PC game in original MSIXVC](../overviews/packaging-getting-started-for-PC.md).

## Step 3: Identify Visual C/C++ runtime dependencies

Declare Visual C/C++ runtime dependencies in `MicrosoftGame.config`, or copy the required runtime files into your package payload. For more information, see [Framework package dependencies](./packaging.md).

## Step 4: Create your icons

Place icon files in the root folder of your game content or a subdirectory, scaled to the sizes specified in the `ShellVisuals` section of `MicrosoftGame.config`. The [MicrosoftGame.config Editor](../../game-config/MicrosoftGameConfig-Editor.md) can generate these images from a single source image.

## Step 5: Generate a layout mapping file (recommended)

A layout mapping file is optional: if you omit `/f` when packaging, `makepkg` generates a default single-chunk layout. We recommend creating an explicit layout file so that you can review the installation layout and configure streaming installation or Intelligent Delivery.

To generate a layout mapping file, open a GDK command prompt and run the following command:

```text
makepkg genmap /f layout.xml /d <your_game_folder>
```

This command creates a layout mapping file that defines how your content is organized into chunks. The generated file contains a single chunk. You can edit the file to split content into multiple chunks or add Intelligent Delivery tags as needed.

> [!TIP]
> With `/msixvc2`, reordering chunks or moving unchanged files between chunks doesn't require redownloading those files. Chunk layout still controls installation order and which content is installed.

For examples of using chunks to control installation, see [Streaming Installation and Intelligent Delivery: an overview](streaming_install-intelligent_delivery.md) and [Intelligent Delivery: features and recipes](../features\common\packaging/intelligentdelivery-features-recipes.md). For XML syntax, see [Deployment package schema](../deployment/atoc-deployment-schema.md).

## Step 6: Create your package

Create a package with a default single-chunk layout:

```text
makepkg pack /msixvc2 /d <your_game_folder> /pc /pd <output_folder>
```

If you created the recommended layout mapping file in Step 5, add `/f layout.xml`. Use the same layout file for subsequent package builds and loose-file uploads that need this installation layout.

Key options:

| Option | Description |
|--------|-------------|
| `/msixvc2` | Enables the PC packaging improvements by selecting MSIXVC2. In the October 2026 GDK, omitting this option with `/pc` selects original MSIXVC. See [Scope and timeline](packaging-msixvc2-overview.md#scope-and-timeline) for later releases. |
| `/f <mapfile>` | Specifies the layout mapping file. If omitted, a default single-chunk layout is generated. |
| `/d <sourcedir>` | Specifies the directory containing your game content and `MicrosoftGame.config`. |
| `/pc` | Generates a package for use on PC. |
| `/pd <outputdir>` | Specifies the directory where the generated package is placed. |
| `/compress <method>` | Compresses the output. Available methods are `Automatic` (default), `Brotli`, and `None`. `Automatic` uses Brotli for MSIXVC2 packages. |

## Step 7: Test your package locally

Enable Windows developer mode on your target PC. For packages built with `/msixvc2`, also enable the package testing setting on that PC from an elevated (administrator) command prompt:

```text
packageutil set msixvc2 on
```

The `packageutil set` command requires the October 2026 GDK or later. Alternatively, set the registry value directly:

```text
reg add HKLM\SOFTWARE\Microsoft\GamingServices /v Xvc2DeveloperMode /t REG_DWORD /d 1 /f
```

> [!IMPORTANT]
> The package testing setting is required for the October 2026 workflow described here. Enable it before installing your package and leave it enabled while testing.

Then install your package:

```text
wdapp install <your_package.msixvc>
```

Packages install to the `[drive]:\XboxGames` folder. Game data files are accessible directly; executables designated in `MicrosoftGame.config` remain protected. This behavior is consistent with [Flat File Install](./packaging.md).

You can upload the same package that you sideload locally to Partner Center&mdash;there's no separate submission package step.

Launch the game and test the installation behavior, including any streaming installation or Intelligent Delivery configuration. After you finish testing, you can disable the package testing setting:

```text
packageutil set msixvc2 off
```

## Step 8: Upload to Partner Center

Use your normal Partner Center upload workflow. The UI identifies MSIXVC2 packages with a tag.

Specify `/branch` explicitly, replacing `<branch>` in the examples with your intended package branch. If neither `/branch` nor `/flight` is specified, the upload goes to `main`. A Partner Center branch is a package upload destination, not a source-control branch.

Choose one of the following upload methods.

### Option A: Upload a prebuilt package

If you created a package in Step 6, keep it, its `.ekb` file, and the Submission Validator log in the output directory, then upload that directory. The uploader includes these accompanying files automatically:

```text
makepkg upload /pd <output_folder> /branch <branch>
```

### Option B: Upload from loose files (one-command workflow)

You can combine packaging and uploading into a single command. This command uploads directly from your build output without creating a local package file:

```text
makepkg upload /d <your_game_folder> /msixvc2 /pc /branch <branch>
```

If you created a layout file in Step 5, add `/f layout.xml` so that this upload uses the same installation layout as your locally tested package.

### Upload options

| Option | Description |
|--------|-------------|
| `/branch <branch>` | Specifies the package branch. Defaults to `main` if neither a branch nor a flight is specified. |
| `/flight <flight>` | The flight to upload to. Can't be used with `/branch`. |
| `/market <market>` | The market to upload to. Defaults to `default`. |
| `/storeid <storeId>` | The Store ID. Extracted from the package if not specified. |
| `/auth <method>` | Authentication method. Default is `CacheableBrowser`. See [Authentication methods](#authentication-methods) for CI/CD options. |

For the full list of upload options, see [Make package (makepkg.exe)](../deployment/makepkg.md).

### Authentication methods

The `upload` command supports multiple authentication methods for different environments.

| Method | Use case |
|--------|----------|
| `CacheableBrowser` | Default. Opens a browser for interactive sign-in. Caches credentials for subsequent uploads. |
| `Browser` | Opens a browser for interactive sign-in without caching. |
| `AzureCli` | Uses Azure CLI credentials. Useful when already authenticated via `az login`. |
| `AzurePipelines` | Uses the Azure Pipelines service connection. Ideal for Azure DevOps CI/CD pipelines. |
| `ManagedIdentity` | Uses an Azure managed identity. Requires `/clientid`. |
| `ManagedIdentityFederated` | Uses a federated managed identity. Requires `/clientid` and `/resourceid`. |
| `ClientSecret` | Uses a client ID and secret. Requires `/clientid` and `/clientsecret`. |
| `ClientCertificate` | Uses a client certificate. Requires `/clientid` and one of `/certthumbprint`, `/certsubject`, or `/certpath`. |
| `Environment` | Uses credentials from environment variables. |
| `Default` | Tries multiple methods in sequence. |

**Example: CI/CD pipeline upload**

```text
makepkg upload /pd <package_directory> /auth AzurePipelines /branch <branch>
```

**Example: Service principal upload**

```text
makepkg upload /pd <package_directory> /auth ClientSecret /clientid <appId> /clientsecret <secret> /branch <branch>
```

Supply credentials through your pipeline's secret-management mechanism. Don't store client secrets in scripts or source control. For certificate and other authentication options, see the [makepkg reference](makepkg.md#authentication-options).

## Step 9: Validate and publish in Partner Center

After uploading, choose the next step for your intended destination:

- **Development/testing:** Publish to a publisher development/test sandbox or use [Playtest](/gaming/game-publishing/concepts/playtest) in RETAIL, and test the published package. Submission Validator warnings and some failures can be deferred for these workflows, but they can still identify installation, launch, or runtime problems. Review each finding; other package and publishing requirements still apply.
- **Certification/release:** Prepare the tested package for certification and commercial release. Resolve Submission Validator failures or follow the applicable certification exception process. A successful development sandbox or Playtest publish doesn't establish certification readiness.

See [Development sandbox publishing versus certification](submissionvalidator.md#development-sandbox-publishing-versus-certification) for the distinction and [Publishing your game in Partner Center](../gdk-dev\pc-dev\tutorials\pc-e2e-guide/e2e-publishing-your-game.md) for the UI procedure. Playtest isn't a certified commercial retail release; its deferral allowance doesn't extend to all private-audience publishing in RETAIL.

Uploading a package doesn't itself publish an update to players.

## Comparing update sizes

To track update sizes, package two sequential builds of your game and pass the first package to `/priorpackage` when creating the second:

```text
makepkg pack /msixvc2 /d <old_build> /pc /pd <output_old>
makepkg pack /msixvc2 /d <new_build> /pc /pd <output_new> /priorpackage <old_package_path>
```

Replace `<old_package_path>` with the full path to the `.msixvc` file produced by the first command. Add `/f layout.xml` to each command if you're using an explicit layout.

For MSIXVC2, `/priorpackage` writes `.json` and `.html` comparison reports. It doesn't use the prior package to build the new package and doesn't change the resulting package or its update behavior. It is a shortcut for running `packageutil compare` after packaging.

Use the estimated update download size in the comparison report to track changes between builds. To evaluate the option against original MSIXVC, compare the same pair of game builds separately in each format; see [Compare MSIXVC2 with original MSIXVC](packaging-updates-msixvc2.md#compare-msixvc2-with-original-msixvc).

## Configure Intelligent Delivery

Define chunks in your layout mapping file and set language, device, or tag specifiers. The `/msixvc2` option doesn't change these definitions; it avoids redownloading unchanged file content when you reorganize the layout.

For more information, see [Streaming Installation and Intelligent Delivery: an overview](streaming_install-intelligent_delivery.md).

## Related topics

[PC packaging improvements](../overviews/packaging-msixvc2-overview.md)  
[Make package (makepkg.exe)](../deployment/makepkg.md)  
[Package a PC game in original MSIXVC](../overviews/packaging-getting-started-for-PC.md)  
[Measure PC content updates](./packaging.md)  
[PC package encryption and content protection](./packaging.md)  
[XBOX Game Package Manager](../features\common\packaging/xgpm.md)  
[Automating package uploading](../features\common\packaging/package-uploader.md)  
[Flat File Install overview](./packaging.md)  
[Deployment package schema](../deployment/atoc-deployment-schema.md)




