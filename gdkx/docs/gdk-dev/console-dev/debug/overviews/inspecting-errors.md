---
author: aablackm
title: "Using the Microsoft Game Development Kit (GDK) tools to analyze and diagnose errors"
description: "Describes how to use the Microsoft Game Development Kit (GDK) tools to analyze and diagnose errors."
kindex:
- errors, HRESULT
- troubleshooting
- diagnostics
- '0x8'
- error codes, Using the Microsoft Game Development Kit (GDK) tools to analyze and diagnose errors
- Xbox services, GDK errors
- Xbox services, HRESULT
- Xbox services, GDK error troubleshooting
- Xbox services, GDK error diagnostics
- Xbox services, '0x8'
- Xbox services, GDK error codes
ms.author: dmcmahon
ms.topic: article
edited: 01/07/2021
ms.date: '08/01/2022'
permissioned-type: private
---

# Using the Microsoft Game Development Kit tools to analyze and diagnose errors

This topic describes how to use the Microsoft Game Development Kit (GDK) tools to analyze and diagnose errors.

## Error Lookup (xberror.exe)

Error lookup [xberror.exe](../tools\tools-console\commandlinetools/xberror.md) is a command-line tool that translates HRESULT error codes into error messages. If you have an HRESULT (for example, 0x87E5000A) that doesn't have an associated message in the tool directly, you can input the HRESULT into `xberror` (for example, 'xberror.exe 0x87E5000A') and it returns the error message information. We are continuing to work on ensuring that all our tooling displays friendly, human-readable error messages alongside HRESULTs. In addition to helping translate errors, we monitor this tool's usage telemetry as an indication of HRESULTs that lack error messages, or HRESULTs that are frequently looked up, as a way to identify issues with message clarity.

## xbWatson

[xbWatson](../tools\tools-console\xbWatson/xbwatson.md) is a UI tool for using your development PC to monitor system-wide debug output and critical system events that are coming from an Xbox console. In addition to analyzing debug output, you can use it to get additional output when you get an error on the console. `xbWatson` also supports capturing crash dumps. For more information about crash dumps, see [Retrieving crash dumps](./retrieving-crash-dumps.md).

## Fiddler

Fiddler is a web-debugging proxy that you can use to inspect web service calls. For more information, see [Using Fiddler to inspect web service calls](../tools\tools-services/live-fiddler-inspect-web-calls.md).

## Connect Diagnostics (xbconnect.exe /DX)

You can use [xbconnect.exe /DX](xbconnect.md#xbconnect_diagnostics) to run diagnostic tests to evaluate the health of the connection between the development PC and Xbox Development Kit. This approach is helpful when investigating devkit-specific connection issues.

## Diagnostics information (xbdiaginfo.exe)

You can use [xbdiaginfo.exe](../tools\tools-console\commandlinetools/xbdiaginfo.md) to get additional diagnostic information, version information, and the state of settings from a target devkit for further inspection when investigating devkit-specific issues.

## Xbox Devkit Reboot and Shutdown Diagnostics

You can use additional notifications in DevHome and XbConfig to better understand why your Xbox Devkit may have unexpectedly reboot or shutdown. For more information, see [Diagnosing why your Xbox Devkit may have rebooted or shutdown unexpectedly](../../dev-kits/concepts/gc-console-rebootreason.md).

## Additional sources of error documentation

The following links provide more information about error codes in the Microsoft Game Development Kit (GDK).

* [GDK error codes](../reference/errorcodes.md)
* [XTF transport error codes](../tools\tools-console\commandlinetools/xtf-transport-errors.md)
* [Universal Error Messages](../../dev-kits/concepts/gc-console-uems.md)
* [ACP error codes (ACP_MESSAGE_ERROR)](../reference\audio\acphal\structs/acp_message_error.md)
* [Xbox services HRESULT error codes](../reference\live/xbl-hresult-error-codes.md)
* [Direct32 12 return codes](/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues)

The following links provide more information about error handling in the Microsoft Game Development Kit (GDK).

* [Error handling in the Microsoft Game Development Kit](../../../overviews/error-handling.md)
* [Error handling in Xbox services](../services\develop\error-handling/live-types-of-error-handling.md)
* [Error handling in Win32](/windows/win32/debug/error-handling)
* [Error handling in COM](/windows/win32/com/error-handling-in-com)

The following links provide troubleshooting tips for the Microsoft Game Development Kit (GDK).

* [Troubleshooting Xbox Development Kit setup](../../dev-kits/setup/troubleshooting-setup.md)
* [Troubleshooting common issues in the Microsoft Game Development Kit](./troubleshooting-common-issues.md)
* [Troubleshooting Xbox Services APIs](../services\develop\troubleshooting/live-troubleshooting-apis.md)
* [Troubleshooting Xbox deployment and launch issues](deployment.md#Deploy-Trouble)
* [Troubleshooting PC install and launch issues](launching-on-pc.md#PC-Errors)
* [Troubleshooting deployment errors in Visual Studio](../tools\tools-console\visualstudio/deployment-errors.md)
* [Xbox One title debugging checklist](./xbox-one-title-debugging-checklist.md)
* [Frequently asked questions for PC titles](../../../pc-dev/gr-pc-faq.md)
* [Frequently asked questions for Xbox titles](../../dev-kits/setup/devkit-faq.md)
* [Frequently asked questions for Xbox services multiplayer](../services\multiplayer\mpsd\concepts/live-multiplayer-2015-faq.md)

## Reporting error issues to Xbox

If you are unable to find an error documented or have issues diagnosing an error, please use Report a Problem (via [Report a problem in Xbox Manager](xbom.md#ID4EHCAC), [Report a problem in DevHome](../tools\tools-console\devhome/devhome-report-a-problem.md), or [Report a problem in Xbox Gaming Explorer](../tools\tools-console\visualstudio/xbox-gaming-explorer.md)) to file a ticket to get additional directly.

## See also

[Debug string monitoring (xbdbgmon.exe)](../tools\tools-console\commandlinetools/xbdbgmon.md)  

[Debugging Xbox projects by using Visual Studio](../tools\tools-console\visualstudio/debugging-with-visualstudio.md)  

[Analyzing title performance](../tools\tools-console\pix/analyzing-system-performance.md)  

[Hang Investigation for Xbox (HIX)](../tools\tools-console\hix/hix.md)  

[PIX](../tools\tools-console\pix/pix.md)  

[Xbox console game development: environment and tools](../_content/TOC.md)  

[Diagnostic information (xbdiaginfo.exe)](../tools\tools-console\commandlinetools/xbdiaginfo.md)  

[Emergency Offline System Updates for Xbox Devkits](../../dev-kits/concepts/gc-console-eou.md)



