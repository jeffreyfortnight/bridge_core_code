---
author: dkushmerick
title: "Diagnosing why your Xbox Devkit may have rebooted or shutdown unexpectedly"
description: "Describes how to better understand why your Xbox Devkit may have rebooted or shutdown unexpectedly."
kindex:
- EOU
- troubleshooting
- diagnostics
- System Update
- Emergency Offline
ms.author: dmcmahon
ms.topic: article
edited: 02/25/2022
ms.date: '08/01/2022'
permissioned-type: private
---

# Diagnosing why your Xbox Devkit may have rebooted or shutdown unexpectedly

An Xbox Devkit may encounter an error that requires it to reboot or hits an issue that causes it to shutdown. When this happens, this is disruptive to work on the Xbox Devkit and may impact automated tasks. This page provides more insights on how to learn what happened and ways to leverage tooling to detect this in automation.

> [!NOTE]
> If user initiated reboots occur after the reboot that was caused by the initial error, the information indicating the reason for the unexpected reboot will no longer be present. Please check the following areas before trying to manually reboot if you want to understand the reason behind why the unexpected reboot or shutdown occurred. Powering on an Xbox Devkit that unexpectedly shut down will still present the last reason upon boot.

## DevHome Notifications of Reboot Reason

When an error is encountered that causes a reboot or shutdown to occur, a notification will be present in the DevHome Notification center upon rebooting or powering back on. To see this notification, please check the Notification Center icon:

![Dev Home Notification Center](DevHome_Notification.png)

Below are two examples of DevHome notifications indicating last reboot reason:

![Console Crash Notification](DevHome_ExampleReboot_1.png)

![GPU Hang Notification](DevHome_ExampleReboot_2.png)

## XbConfig Value of Last Shutdown Reason

[XbConfig](../tools\tools-console\commandlinetools/xbconfig.md) has been updated with a new read-only field called LastShutdownReason. Querying this with xbconfig /d will provide details on what caused the last reboot or shutdown to occur.

## Reporting issues to Xbox

These tools are aimed to provide more clarity when this happens to your Xbox Devkit. Some of these issues may require additional help from your Microsoft Account Manager and Xbox team members to resolve. If you continue to experience issues and can't resolve them on your own, please use Report-a-Problem (via [Report a problem in Xbox Manager](xbom.md#ID4EHCAC), [Report a problem in DevHome](../tools\tools-console\devhome/devhome-report-a-problem.md), or [Report a problem in Xbox Gaming Explorer](../tools\tools-console\visualstudio/xbox-gaming-explorer.md)) to file a ticket to get additional help.


## See also

[Using the Microsoft Game Development Kit tools to analyze and diagnose errors](../../debug/overviews/inspecting-errors.md)  

