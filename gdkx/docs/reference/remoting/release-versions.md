---
author: amccalib
title: "XBOX PC Remote Iteration release versions"
description: "Find API NuGet, WinGet, and executable versions for XBOX PC Remote Iteration releases."
kindex:
- XBOX PC Remote Iteration release versions
ms.author: andmcc
ms.topic: reference
edited: 09/10/2026
applies-to: pc-gdk
ms.date: '09/10/2026'
permissioned-type: public
---

# XBOX PC Remote Iteration release versions

Use this table to identify the API and command-line tool packages for selected XBOX PC Remote Iteration releases. Published entries include both a public API NuGet package and public WinGet client and endpoint packages.

- **WinGet version** applies to both `Microsoft.Gaming.RemoteIterationClient` and `Microsoft.Gaming.RemoteIterationEndpoint`.
- **API NuGet version** identifies the `Microsoft.GDK.RemoteIterationClientApi` package.
- **EXE file version** is the file version of both `wdRemote.exe` and `wdEndpoint.exe`, not the API package version.

## Release versions

| WinGet version | API NuGet version | EXE file version | Date |
| --- | --- | --- | --- |
| `0.0.13-preview` | `0.1.2-preview.26.9.9002` | `26.9.9002.2` | 2026-09-16 |
| `0.0.12-preview` | `0.1.2-preview.26.6.23001` | `26.06.23001.1` | 2026-06-23 |
| `0.0.9-preview` | `0.1.1-preview.26.3.27002` | `26.03.27002.0` | 2026-03-28 |
| `0.0.8-Preview` | `0.1.0-preview.26.3.6001` | `26.03.05004.0` | 2026-03-06 |

## Package links

### Release 0.0.13-preview

Pending publication.

### Release 0.0.12-preview

[API NuGet package][api-12] | [WinGet client package][client-12] | [WinGet endpoint package][endpoint-12]

### Release 0.0.9-preview

[API NuGet package][api-11] | [WinGet client package][client-9] | [WinGet endpoint package][endpoint-9]

### Release 0.0.8-Preview

[API NuGet package][api-10] | [WinGet client package][client-8] | [WinGet endpoint package][endpoint-8]

For API usage and requirements, see [XBOX PC Remote Iteration API](./remoteiteration_members.md).

[api-12]: https://www.nuget.org/packages/Microsoft.GDK.RemoteIterationClientApi/0.1.2-preview.26.6.23001
[api-11]: https://www.nuget.org/packages/Microsoft.GDK.RemoteIterationClientApi/0.1.1-preview.26.3.27002
[api-10]: https://www.nuget.org/packages/Microsoft.GDK.RemoteIterationClientApi/0.1.0-preview.26.3.6001
[client-12]: https://github.com/microsoft/winget-pkgs/tree/master/manifests/m/Microsoft/Gaming/RemoteIterationClient/0.0.12-preview
[endpoint-12]: https://github.com/microsoft/winget-pkgs/tree/master/manifests/m/Microsoft/Gaming/RemoteIterationEndpoint/0.0.12-preview
[client-9]: https://github.com/microsoft/winget-pkgs/tree/master/manifests/m/Microsoft/Gaming/RemoteIterationClient/0.0.9-preview
[endpoint-9]: https://github.com/microsoft/winget-pkgs/tree/master/manifests/m/Microsoft/Gaming/RemoteIterationEndpoint/0.0.9-preview
[client-8]: https://github.com/microsoft/winget-pkgs/tree/master/manifests/m/Microsoft/Gaming/RemoteIterationClient/0.0.8-Preview
[endpoint-8]: https://github.com/microsoft/winget-pkgs/tree/master/manifests/m/Microsoft/Gaming/RemoteIterationEndpoint/0.0.8-Preview


