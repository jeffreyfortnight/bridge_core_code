---
author: edigonzales
title: "XGameSaveFiles (API contents)"
description: "Reference material for XGameSaveFiles APIs."
kindex: XGameSaveFiles
ms.topic: article
edited: 6/15/2026
applies-to: pc-gdk
ms.date: '6/15/2026'
permissioned-type: public
---

# XGameSaveFiles  

XGameSaveFiles is a set of APIs that enable reading and writing data on behalf of a user / game to be persisted across game sessions and seamlessly synced with the cloud to be used across multiple devices.  

This is a variation of the XGameSave API designed to be used with Simple File based access once the gamesave path is retrieved.  
  
  
## Functions  
  
| Function | Description |  
| --- | --- |  
| [XGameSaveFilesGetFolderWithUiAsync](./functions/xgamesavefilesgetfolderwithuiasync.md) | Returns a folder that can be used to contain directories and files for storage. |  
| [XGameSaveFilesGetFolderWithUiResult](./functions/xgamesavefilesgetfolderwithuiresult.md) | Returns a folder that can be used to contain directories and files for storage in the cloud. |  
| [XGameSaveFilesGetRemainingQuota](./functions/xgamesavefilesgetremainingquota.md) | Returns the amount of data available to store save data using the XGameSaveFiles API. |  
  
  
## Error Codes

XGameSaveFiles shares error codes with the XGameSave API. The following codes may be returned. For a complete list, see [Error codes](../reference/errorcodes.md).

| Code | Value | Description |
| --- | --- | --- |
| E_GS_PROVIDER_MISMATCH | 0x8083000F | The game is mixing XGameSave and XGameSaveFiles calls, which is not supported. |

## Conceptual documentation

- [Game Saves overview](../features\common\game-save/game-saves-overview.md)
- [XGameSaveFiles guide](../../../features/common/game-save/xgamesavefiles.md)
- [Game Saves tools](../../../features/common/game-save/game-saves-tools.md)

## See also
[System API reference](../reference\system/gc-reference-system-toc.md)  




