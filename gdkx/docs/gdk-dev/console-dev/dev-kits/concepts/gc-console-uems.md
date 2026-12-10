---
author: dkushmerick
title: "Universal Error Messages on Xbox Devkits"
description: "Describes what Universal Error Messages on Xbox Devkits are and how to resolve them"
kindex:
- troubleshooting
- diagnostics
- System Update
- Power Loss
- Emergency Offline
- Something went wrong
- System Error
- Universal Error Message
- UEM
ms.author: dmcmahon
ms.topic: article
edited: 02/25/2022
ms.date: '08/01/2022'
permissioned-type: private
---

# Universal Error Messages on Xbox Devkits

Universal Error Messages can occur when an error is hit on the Xbox Devkit. They often are presented with wording indicating "Something went wrong" or "System Error". These error messages often happen on boot or during a system update and don't have much interaction. A reboot can often resolve the issue but sometimes other steps are required for the Universal Error Message to stop happening. Below is a table listing the most common Universal Error Messages and ways to resolve them from continuing to happen if hit repeatedly.

| Error Code | Message ID | Action |
|---|---|---|
| E100 | UEM_HOST_SYSTEM_UPDATE_PASS2 | An unexpected issue has occurred. Please reboot your Xbox Devkit. If the issue persists, please try to perform an emergency offline system update. Instructions on how to perform this can be found in the [Microsoft GDK documentation](./gc-console-eou.md). If this does not resolve this issue, please contact your Microsoft representative. |
| E102 | UEM_HOST_FACTORY_RESET | An unexpected issue has occurred. Please reboot your Xbox Devkit. If the issue persists, please try to perform an emergency offline system update. Instructions on how to perform this can be found in the [Microsoft GDK documentation](./gc-console-eou.md). If this does not resolve this issue, please contact your Microsoft representative. |
| E105 | UEM_HOST_RESET_XVD_MOUNT | An unexpected issue has occurred. Please reboot your Xbox Devkit. If the issue persists, please try to perform an emergency offline system update. Instructions on how to perform this can be found in the [Microsoft GDK documentation](./gc-console-eou.md). If this does not resolve this issue, please contact your Microsoft representative. |
| E106 | UEM_HOST_WELL_KNOWN_XVD_MOUNT | An unexpected issue has occurred. Please reboot your Xbox Devkit. If the issue persists, please try to perform an emergency offline system update. Instructions on how to perform this can be found in the [Microsoft GDK documentation](./gc-console-eou.md). If this does not resolve this issue, please contact your Microsoft representative. |
| E107 | UEM_HOST_ENGINEERING_HARDWARE_EXPIRED | An unexpected issue has occurred. This issue may require you to perform an RMA (Return Merchandise Authorization) to fully resolve the issue. Please contact your Microsoft account representative for more information. |
| E200 | UEM_SYS_BUGCHECK | An unexpected issue has occurred. Please reboot your Xbox Devkit. If the issue persists, please try to perform an emergency offline system update. Instructions on how to perform this can be found in the [Microsoft GDK documentation](./gc-console-eou.md). If this does not resolve this issue, please contact your Microsoft representative. |
| E201 | UEM_SYS_XCI_FAILURE | An unexpected issue has occurred. Please reboot your Xbox Devkit. If the issue persists, please try to perform an emergency offline system update. Instructions on how to perform this can be found in the [Microsoft GDK documentation](./gc-console-eou.md). If this does not resolve this issue, please contact your Microsoft representative. |
| E202 | UEM_SYS_XAM_FAILURE | An unexpected issue has occurred. Please reboot your Xbox Devkit. If the issue persists, please try to perform an emergency offline system update. Instructions on how to perform this can be found in the [Microsoft GDK documentation](./gc-console-eou.md). If this does not resolve this issue, please contact your Microsoft representative. |
| E203 | UEM_SYS_SYSTEM_UPDATE_PASS3 | An unexpected issue has occurred. Please reboot your Xbox Devkit. If the issue persists, please try to perform an emergency offline system update. Instructions on how to perform this can be found in the [Microsoft GDK documentation](./gc-console-eou.md). If this does not resolve this issue, please contact your Microsoft representative. |
| E205 | UEM_SYS_UPDMGR_CRASH | An unexpected issue has occurred. Please reboot your Xbox Devkit. If the issue persists, please try to perform an emergency offline system update. Instructions on how to perform this can be found in the [Microsoft GDK documentation](./gc-console-eou.md). If this does not resolve this issue, please contact your Microsoft representative. |
| E208 | UEM_SYS_XBOX_USERMODE_INIT_FAILURE | An unexpected issue has occurred. Please reboot your Xbox Devkit. If the issue persists, please try to perform an emergency offline system update. Instructions on how to perform this can be found in the [Microsoft GDK documentation](./gc-console-eou.md). If this does not resolve this issue, please contact your Microsoft representative. |

## See also

[Using the Microsoft Game Development Kit tools to analyze and diagnose errors](../../debug/overviews/inspecting-errors.md)  

