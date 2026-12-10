---
author: M-Stahl
title: "Testing packages on a development PC"
description: "Install and test packaged games on a development PC, and troubleshoot Gaming Services dependencies."
kindex:
- Testing packages on PC
- Gaming Services troubleshooting
ms.author: dmcmahon
ms.topic: how-to
edited: 09/10/2026
ms.date: '09/10/2026'
permissioned-type: public
---

# Testing packages on a development PC

This section will describe how to test a PC Microsoft Game Development Kit (GDK) game after it has been successfully packaged into an MSIXVC build file, in addition to providing diagnostic steps on the GamingServices dependencies that need to be present to run an installed package successfully.

> [!TIP]
> Use the same `wdapp install` command to test packages created with `/msixvc2`. Enable the package testing setting before installation. You can upload the locally tested package to Partner Center without repackaging. See [Package and upload a PC game](packaging-getting-started-for-PC-msixvc2.md#step-7-test-your-package-locally).

To install the following components, and to test packaged games by using this GDK, a 19H1 build of Windows is required on the target development PC.

## Testing an app  

When you have an MSIXVC build file for testing on your development PC, install it by using the `wdapp.exe install <MSIXVC>` command. For more information about installing and managing your PC GDK title, see [Utilizing Microsoft Game Development Kit tools to install and launch your PC title](../../../tools/tools-pc/launching-on-pc.md).

## Diagnosing and troubleshooting Gaming Services dependencies

The MSIXVC packaging and deployment steps for the development PC depend on the Gaming Services package being installed. The GamingServices package is installed with the GDK and shouldn't require any manual steps to set up.

If you run into issues that indicate a Gaming Services package is missing, confirm that this package is installed by running the following Windows PowerShell command:

```powershell
Get-AppxPackage Microsoft.GamingServices
```

If you find that the package isn't present, first try repairing your GDK installation. If it's still missing, locate the *GamingServices.msixbundle* package within the GDK installation directory, and run the following command to install it:

```powershell
Add-AppxPackage "<PathToGamingServices.msixbundle>"
```

Replace `<PathToGamingServices.msixbundle>` with the full path to the package.

If you suspect there's a problem with the Gaming Services package, you can manually remove it by running the following command from an administrator PowerShell session:

```powershell
Get-AppxPackage *Microsoft.GamingServices* | Remove-AppxPackage -allusers
```

Finally, to manually acquire or update Gaming Services, download it from the Microsoft Store by using the following link.

[Gaming Services in Microsoft Store](ms-windows-store://pdp/?productid=9MWPM2CQNLHN)

