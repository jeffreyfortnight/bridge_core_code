---
author: elroyc
title: "Publisher Content packages"
description: "Describes how to create and ship Publisher Content packages, a package type that lets game publishers host and update supplemental content on their own CDNs."
kindex:
- Publisher Content
- Publisher Content packages
- PubXVC
ms.author: elroyc
ms.topic: article
edited: 07/22/2026
ms.date: '07/22/2026'
permissioned-type: public
---

# Publisher Content packages

*Publisher Content* is a package type that lets you host supplemental game content on your own content delivery network (CDN) while the platform continues to manage installation, background download, integrity validation, and the user experience. Publisher Content packages are supported on XBOX One family consoles, and XBOX Series X&#124;S consoles starting with the October 2026 GDK (GDK 2610).

Publisher Content packages behave like downloadable content (DLC) at runtime, they install alongside a base game, mount into your process, and unmount when the game exits. Unlike DLC, they aren't ingested through Partner Center, have no store ID and aren't sold or licensed through Microsoft Store. Your service is the source of truth for what content ships, when it updates, and who receives it.

## When to use Publisher Content

Consider Publisher Content when you want to do any of the following:

* Ship small live-service updates (config data, tuning tables, small asset packs) without going through Store ingestion.
* Deliver publisher-branded add-on content that all players of the base game receive automatically.
* Reuse an existing CDN and content pipeline that you already operate for your games on other platforms.
* Keep control over rollout timing, regional targeting, or A/B tests at the CDN layer.

Publisher Content isn't a replacement for DLC. Continue to use standard [DLC packages](../features\common\packaging\overviews/packaging.md) when you need per-user entitlements, purchase flows, or Microsoft Store licensing.

## Requirements and constraints

* One Publisher Content package per base game.
* Available to any player who owns the base game. There's no per-user licensing check.
* Supported on XBOX One family consoles, and XBOX Series X&#124;S consoles.
* The base game and the Publisher Content package must use the same package format. For example, if the base game is packaged as MSIXVC2, then the Publisher Content package must also be MSIXVC2.
* The Publisher Content package must be small, i.e. less than 1 GB in size.
* The Publisher Content package is signed with publisher-provided signing material, and the base game embeds the corresponding public material so the platform can validate Publisher Content that claims to belong to it. The base game itself is signed the same way as any other title. The signing material differs by package format:
    * **XVC and MSIXVC** &mdash; A raw CNG signing key. RSA-4096 is required.
    * **MSIXVC2** &mdash; An X.509 certificate with an RSA-4096 key. The certificate must be currently valid, have an accessible RSA private key, and permit digital signatures.

> [!IMPORTANT]
> The platform doesn't provide content secrecy for Publisher Content packages. Unlike Microsoft Store DLC, Publisher Content isn't encrypted for distribution: anyone who downloads the file from your CDN can inspect its contents. If you need confidentiality for portions of your payload, encrypt those portions inside the content itself before packaging.


## How the pieces fit together

At a high level:

1. You declare a **manifest URL** on your base game in *MicrosoftGame.config*. This URL points to a small JSON file that you host on your CDN and can update at any time.
2. You author a **Publisher Content package** that references the base game by store ID.
3. You sign the Publisher Content package with your publisher signing material. The base game embeds the corresponding public material so the platform can validate any Publisher Content that claims to belong to it.
4. When a player installs the base game, the platform fetches your manifest, reads the CDN URL of the current Publisher Content package, and queues its installation.
5. At runtime, your game enumerates installed packages and mounts the Publisher Content package the same way it would mount DLC.

To ship a new revision of the content, upload a new package to your CDN and update your manifest to point at it. The platform picks up the change on the next update check.

## Set up your base game

In your base game's *MicrosoftGame.config* file, add a `PublisherContent` element with a `ManifestUrl` child. The URL must be reachable by every device that runs your game.

```xml
<?xml version="1.0" encoding="utf-8"?>
<Game configVersion="1">
    <!-- Existing Identity, ShellVisuals, ExecutableList, StoreId, etc. -->

    <StoreId>9NZTKMP36L8J</StoreId>

    <PublisherContent>
        <ManifestUrl><!-- TODO: Replace placeholder URL: https://example.com/space-raiders/pubxvc/console/manifest.json</ManifestUrl> -->
    </PublisherContent>
</Game>
```

For more information about these elements, see [PublisherContent Element (MicrosoftGame.config)](../../../reference/system/microsoftgameconfig/elements/microsoftgameconfig-element-publishercontent.md) and [ManifestUrl Element (MicrosoftGame.config)](../../../reference/system/microsoftgameconfig/elements/microsoftgameconfig-element-manifesturl.md).

## Author the Publisher Content package

Create a *MicrosoftGame.config* alongside your Publisher Content payload. Reference the base game by its store ID with the `PublisherContentBaseProduct` element.

```xml
<?xml version="1.0" encoding="utf-8"?>
<Game configVersion="1">
    <Identity Name="ContosoStudios.SpaceRaiders.PublisherContent"
              Publisher="CN=REPLACE_WITH_YOUR_PUBLISHER"
              Version="1.0.0.0"/>

    <ShellVisuals DefaultDisplayName="Space Raiders Publisher Content"
                  PublisherDisplayName="Contoso Studios"
                  StoreLogo="StoreLogo.png"
                  Square150x150Logo="Logo.png"
                  Square44x44Logo="SmallLogo.png"
                  Description="Publisher-hosted content for Space Raiders."
                  BackgroundColor="#000040"
                  SplashScreenImage="SplashScreen.png"/>

    <PublisherContentBaseProduct>9NZTKMP36L8J</PublisherContentBaseProduct>
</Game>
```

For more information, see [PublisherContentBaseProduct Element (MicrosoftGame.config)](../../../reference/system/microsoftgameconfig/elements/microsoftgameconfig-element-publishercontentbaseproduct.md).

> [!NOTE]
> Don't include an `AllowedProducts` element in a Publisher Content package. That element identifies a package as standard DLC and is mutually exclusive with `PublisherContentBaseProduct`.

## Author the manifest

Host a small JSON manifest at the `ManifestUrl` you declared in the base game. The manifest contains a single `url` field that points to the current Publisher Content package on your CDN. Be sure not to change the Publisher Content at the url once published, and instead publish every new Publisher Content package version to a new url and update the manifest accordingly.

```json
{
    "url": "<!-- TODO: Replace placeholder URL: https://example.com/space-raiders/pubxvc/console/space-raiders-pubxvc-v2.30.1.xvc" -->
}
```

## Generate publisher signing material

The publisher signing material lives on your build machine and is referenced by name (or thumbprint) when `makepkg` packs the base game and the Publisher Content package. The exact form depends on the package format you target.

> [!IMPORTANT]
> Treat the publisher signing key or the certificate's private key as a production secret. Anyone with access to the private material can produce Publisher Content packages that the platform will accept as coming from you.

### For XVC and MSIXVC packages

Create an RSA-4096 signing key in a Windows CNG key storage provider on the build machine.

The following PowerShell example creates an exportable RSA-4096 signing key named `MyTestPubXvcSigningKey` in the Microsoft Software Key Storage Provider.

```powershell
Add-Type -AssemblyName System.Security

$keyName = "MyTestPubXvcSigningKey"
$providerName = "Microsoft Software Key Storage Provider"

$cngParams = [System.Security.Cryptography.CngKeyCreationParameters]::new()
$cngParams.Provider     = [System.Security.Cryptography.CngProvider]::new($providerName)
$cngParams.KeyUsage     = [System.Security.Cryptography.CngKeyUsages]::Signing
$cngParams.ExportPolicy = [System.Security.Cryptography.CngExportPolicies]::AllowExport

<# Use an RSA-4096 key. #>
$len = [System.Security.Cryptography.CngProperty]::new(
    "Length", [BitConverter]::GetBytes([int]4096),
    [System.Security.Cryptography.CngPropertyOptions]::None)
$cngParams.Parameters.Add($len)

$key = [System.Security.Cryptography.CngKey]::Create(
    [System.Security.Cryptography.CngAlgorithm]::Rsa, $keyName, $cngParams)

Write-Host "Created CNG key '$keyName' in the $providerName."
```

Pass the resulting key name to `makepkg pack` via `/usepublisherkey`. If you use a CNG key storage provider other than the default, also pass its name via `/publisherkeyprovider`.

### For MSIXVC2 packages

Create an X.509 certificate whose subject key is an RSA-4096 key, and install the certificate and its private key in the `CurrentUser\My` certificate store.

The following PowerShell example creates a self-signed RSA-4096 certificate in `CurrentUser\My` and exports its `.cer` file.

```powershell
$subject = "CN=MyTestPubXvcSigningCertificate"
$certificatePath = Join-Path $PWD "MyTestPubXvcSigningCertificate.cer"

$certificate = New-SelfSignedCertificate `
    -Subject $subject `
    -CertStoreLocation "Cert:\CurrentUser\My" `
    -Provider "Microsoft Software Key Storage Provider" `
    -KeyAlgorithm RSA `
    -KeyLength 4096 `
    -HashAlgorithm SHA256 `
    -KeyUsage DigitalSignature `
    -NotAfter (Get-Date).AddYears(5)

Export-Certificate `
    -Cert $certificate `
    -FilePath $certificatePath `
    -Type CERT
```

Pass either the exported `.cer` path or the certificate thumbprint to `makepkg pack` via `/usepublishercert`. If the certificate is installed in a store other than `My`, also pass its name via `/publishercertstore`.

## Package the base game and the Publisher Content

Both `pack` invocations must reference the same key or certificate.

### For XVC and MSIXVC packages

Package the base game:

```console
makepkg pack /f layout.xml /d <base_game_folder> /pd <output_folder> /usepublisherkey <publisherkeyname>
```

Package the Publisher Content:

```console
makepkg pack /f layout.xml /d <publisher_content_folder> /pd <output_folder> /usepublisherkey <publisherkeyname>
```

If you use a CNG key storage provider other than the Microsoft Software Key Storage Provider, add `/publisherkeyprovider <providername>` to both commands.

### For MSIXVC2 packages

Package the base game:

```console
makepkg pack /msixvc2 /d <base_game_folder> /pd <output_folder> /usepublishercert <thumbprint|certificate.cer>
```

Package the Publisher Content:

```console
makepkg pack /msixvc2 /d <publisher_content_folder> /pd <output_folder> /usepublishercert <thumbprint|certificate.cer>
```

If the certificate is installed in a store other than `CurrentUser\My`, add `/publishercertstore <store>` to both commands.

For details, see [Make package (makepkg.exe)](./deployment/makepkg.md).

## Publish and update

> [!NOTE]
> Publisher Content packages are hosted on your CDN and can't be uploaded to Partner Center. `makepkg upload` rejects Publisher Content packages in both loose and packaged form. The base game package uploads normally through the standard Partner Center flow.

1. Upload the packaged Publisher Content XVC to your CDN at the URL you referenced in your manifest.
2. Upload your manifest JSON to the URL you declared in the base game's `ManifestUrl` element.
3. Submit and ship the base game through Partner Center as usual.

To roll out an update:

1. Upload the new Publisher Content package to your CDN at a new URL. Do not replace the old Publisher Content package.
2. Update the `url` value in the manifest to point at the new package.
3. Upload the updated JSON file to the URL you declared in the base game's `ManifestUrl` element.

Installed devices detect the change on the next update check and download the new Publisher Content package in the background.

## Access Publisher Content at runtime

At runtime, discover installed Publisher Content the same way you discover DLC, by using [XPackageEnumeratePackages](../../../reference/system/xpackage/functions/xpackageenumeratepackages.md), then mounting the returned package with [XPackageMountWithUiAsync](../../../reference/system/xpackage/functions/xpackagemountwithuiasync.md).

Pass [XPackageKind::PublisherContent](../../../reference/system/xpackage/enums/xpackagekind.md) to filter enumeration to Publisher Content only:

```cpp
HRESULT hr = XPackageEnumeratePackages(
    XPackageKind::PublisherContent,
    XPackageEnumerationScope::ThisOnly,
    nullptr,
    [](void*, const XPackageDetails* details) -> bool
    {
        // details->packageIdentifier can be passed to XPackageMountWithUiAsync.
        // details->kind is XPackageKind::PublisherContent.
        return true;
    });
```

If you already have a package identifier from another source, use [XPackageGetPackageKind](../../../reference/system/xpackage/functions/xpackagegetpackagekind.md) to determine whether it refers to a Publisher Content package:

```cpp
XPackageKind kind;
HRESULT hr = XPackageGetPackageKind(packageIdentifier, &kind);
if (SUCCEEDED(hr) && kind == XPackageKind::PublisherContent)
{
    // Handle Publisher Content.
}
```

Because Publisher Content isn't licensed through Microsoft Store, you don't need to call [XStoreQueryPackageIdByKind](../../../reference/system/xstore/xstore_members.md) or perform a store license check before mounting.

## Uninstall behavior

When a player uninstalls the base game, the platform automatically uninstalls the associated Publisher Content package. You don't need to remove it explicitly from your game code.

## See also

* [PublisherContent Element (MicrosoftGame.config)](../../../reference/system/microsoftgameconfig/elements/microsoftgameconfig-element-publishercontent.md)
* [ManifestUrl Element (MicrosoftGame.config)](../../../reference/system/microsoftgameconfig/elements/microsoftgameconfig-element-manifesturl.md)
* [PublisherContentBaseProduct Element (MicrosoftGame.config)](../../../reference/system/microsoftgameconfig/elements/microsoftgameconfig-element-publishercontentbaseproduct.md)
* [Make package (makepkg.exe)](./deployment/makepkg.md)
* [XPackageKind](../../../reference/system/xpackage/enums/xpackagekind.md)
* [XPackageGetPackageKind](../../../reference/system/xpackage/functions/xpackagegetpackagekind.md)
* [XPackageEnumeratePackages](../../../reference/system/xpackage/functions/xpackageenumeratepackages.md)
* [GDK downloadable content (DLC) packages](../features\common\packaging\overviews/packaging.md)




