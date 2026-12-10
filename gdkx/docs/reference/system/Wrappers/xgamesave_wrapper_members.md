---
author: edigonzales
title: "XGameSave Wrapper Reference (API contents)"
description: "XGameSave Wrapper Reference"
kindex:
- game save, wrappers
- wrappers, game save
ms.author: jgup
ms.topic: article
ms.date: '6/15/2026'
edited: 6/15/2026
applies-to: pc-gdk
permissioned-type: public
---

# XGameSave Wrapper Reference  

  
  
## Classes  
  
| Class | Description |  
| --- | --- |  
| [Provider](./classes/provider/xgamesave_wrapper_provider.md) | The primary management class for the **XGameSave** wrapper. |  
  
## Structures  
  
| Structure | Description |  
| --- | --- |  
| [BlobInfo](./structs/blobinfo.md) | Contains the name and size of a blob (file) used by XGameSave wrappers. |  
  
## Vectors  
  
| Vector | Description |  
| --- | --- |  
| [BlobData](./vectors/blobdata.md) | Basic unit (file or blob) that can written to or read by the XGameSave wrappers. |  
| [BlobInfoSet](./vectors/blobinfoset.md) | Vector of BlobInfo structures describing what blobs (files) are contained within a given container. |  
| [BlobNames](./vectors/blobnames.md) | Vector of the names of the blobs (files) that are contained within a given container. |  
| [ContainerNames](./vectors/containernames.md) | Vector of the names of the containers used by the game. |

## Error Codes

XGameSave wrapper APIs use XGameSave error codes. The following codes may be returned. For a complete list, see [Error codes](../reference/errorcodes.md).

| Code | Value | Description |
| --- | --- | --- |
| E_GS_NO_ACCESS | 0x80830002 | The operation failed because the title does not have access to the container storage spaces. |
| E_GS_OUT_OF_LOCAL_STORAGE | 0x80830003 | The device does not have enough storage capacity to save the game. |
| E_GS_USER_CANCELED | 0x80830004 | The user canceled the download of their save games. |
| E_GS_UPDATE_TOO_BIG | 0x80830005 | The size of the save update is too large. |
| E_GS_QUOTA_EXCEEDED | 0x80830006 | The title's storage quota for this user has been exceeded. |
| E_GS_NO_SERVICE_CONFIGURATION | 0x80830009 | The title is not properly configured for connected storage. |
| E_GS_USER_NOT_REGISTERED_IN_SERVICE | 0x8083000C | The user's MSA is not yet an Xbox services account. |
| E_GS_HANDLE_EXPIRED | 0x8083000D | The handle used by the function expired and must be reacquired. |

## Conceptual documentation

- [Game saves overview](../features\common\game-save/game-saves-overview.md)
- [XGameSave guide](../../../features/common/game-save/xgamesave.md)
- [XGameSaveFiles guide](../../../features/common/game-save/xgamesavefiles.md)

## See also

[System API reference](../reference\system/gc-reference-system-toc.md)
[XGameSave API reference](../xgamesave/xgamesave_members.md)




