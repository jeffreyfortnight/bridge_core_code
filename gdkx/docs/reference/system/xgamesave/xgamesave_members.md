---
author: edigonzales
title: "XGameSave (API contents)"
description: "Reference material for XGameSave APIs."
kindex: XGameSave
ms.topic: article
edited: 6/15/2026
applies-to: pc-gdk
ms.date: '6/15/2026'
permissioned-type: public
---

# XGameSave  

The XGameSave API is designed to enable creating, loading, saving and managing game related states. The primary difference between this and previous implementations is that this will provide a flat API with access to an Asynchronous Programming Model that allows the caller to control the threading and memory management of how the API behaves.  
  
  
## Functions  
  
| Function | Description |  
| --- | --- |  
| [XGameSaveBlobInfoCallback](./functions/xgamesaveblobinfocallback.md) | Callback function to retrieve the results of [XGameSaveEnumerateBlobInfo](./functions/xgamesaveenumerateblobinfo.md). |  
| [XGameSaveCloseContainer](./functions/xgamesaveclosecontainer.md) | Closes the XGameSaveContainer. |  
| [XGameSaveCloseProvider](./functions/xgamesavecloseprovider.md) | Releases resources held by the XGameSaveProvider. |  
| [XGameSaveCloseUpdate](./functions/xgamesavecloseupdate.md) | Closes a XGameSaveUpdate. |  
| [XGameSaveContainerInfoCallback](./functions/xgamesavecontainerinfocallback.md) | The callback function for a call made to [XGameSaveGetContainerInfo](./functions/xgamesavegetcontainerinfo.md). |  
| [XGameSaveCreateContainer](./functions/xgamesavecreatecontainer.md) | Creates a XGameSaveContainer handle. |  
| [XGameSaveCreateUpdate](./functions/xgamesavecreateupdate.md) | Creates an update which will later be submitted by calling [XGameSaveSubmitUpdate](./functions/xgamesavesubmitupdate.md). |  
| [XGameSaveDeleteContainer](./functions/xgamesavedeletecontainer.md) | Deletes a XGameSaveContainer from cloud storage. |  
| [XGameSaveDeleteContainerAsync](./functions/xgamesavedeletecontainerasync.md) | Deletes a XGameSaveContainer asynchronously. |  
| [XGameSaveDeleteContainerResult](./functions/xgamesavedeletecontainerresult.md) | Retrieves the result of a [XGameSaveDeleteContainerAsync](./functions/xgamesavedeletecontainerasync.md) call, use this function to check the success of the call. |  
| [XGameSaveEnumerateBlobInfo](./functions/xgamesaveenumerateblobinfo.md) | Retrieves the blob info for the contents of a XGameSaveContainer. |  
| [XGameSaveEnumerateBlobInfoByName](./functions/xgamesaveenumerateblobinfobyname.md) | Retrieves the blob info for the contents of a XGameSaveContainer limited to the blobs which share a prefix with the blobNamePrefix parameter. |  
| [XGameSaveEnumerateContainerInfo](./functions/xgamesaveenumeratecontainerinfo.md) | Retrieves the container info for a XGameSaveProvider. |  
| [XGameSaveEnumerateContainerInfoByName](./functions/xgamesaveenumeratecontainerinfobyname.md) | Retrieves the container info for a XGameSaveProvider. |  
| [XGameSaveGetContainerInfo](./functions/xgamesavegetcontainerinfo.md) | Retrieves info for the containers in a XGameSaveProvider. |  
| [XGameSaveGetRemainingQuota](./functions/xgamesavegetremainingquota.md) | Returns the amount of data available to store using the XGameSave api. |  
| [XGameSaveGetRemainingQuotaAsync](./functions/xgamesavegetremainingquotaasync.md) | Returns the amount of data available to store using the XGameSave api asynchronously. |  
| [XGameSaveGetRemainingQuotaResult](./functions/xgamesavegetremainingquotaresult.md) | Retrieves the results of the [XGameSaveGetRemainingQuotaAsync](./functions/xgamesavegetremainingquotaasync.md) function. |  
| [XGameSaveInitializeProvider](./functions/xgamesaveinitializeprovider.md) | Provides and initializes a XGameSave Provider handle. |  
| [XGameSaveInitializeProviderAsync](./functions/xgamesaveinitializeproviderasync.md) | Provides and initializes an XGameSave Provider handle asynchronously. |  
| [XGameSaveInitializeProviderResult](./functions/xgamesaveinitializeproviderresult.md) | Contains the results of a [XGameSaveInitializeProviderAsync](./functions/xgamesaveinitializeproviderasync.md) call. |  
| [XGameSaveReadBlobData](./functions/xgamesavereadblobdata.md) | Reads the blob data for a container. |  
| [XGameSaveReadBlobDataAsync](./functions/xgamesavereadblobdataasync.md) | Read XGameSaveBlob data from a XGameSaveContainer asynchronously. |  
| [XGameSaveReadBlobDataResult](./functions/xgamesavereadblobdataresult.md) | Retrieves the results of a [XGameSaveReadBlobDataAsync](./functions/xgamesavereadblobdataasync.md) call. |  
| [XGameSaveSubmitBlobDelete](./functions/xgamesavesubmitblobdelete.md) | Adds a delete action to a game save XGameSaveUpdate. |  
| [XGameSaveSubmitBlobWrite](./functions/xgamesavesubmitblobwrite.md) | Adds a write action to a XGameSaveUpdate. |  
| [XGameSaveSubmitUpdate](./functions/xgamesavesubmitupdate.md) | Submit an update to the XGameSave service. Updates blobs within a container. |  
| [XGameSaveSubmitUpdateAsync](./functions/xgamesavesubmitupdateasync.md) | Submit an update to the XGameSave service asynchronously. Updates blobs within a container. |  
| [XGameSaveSubmitUpdateResult](./functions/xgamesavesubmitupdateresult.md) | Retrieves the result of the [XGameSaveSubmitUpdateAsync](./functions/xgamesavesubmitupdateasync.md) call. |  
  
## Structures  
  
| Structure | Description |  
| --- | --- |  
| [XGameSaveBlob](./structs/xgamesaveblob.md) | Unit of information for XGameSave storage. Resides within a XGameSaveContainer. |  
| [XGameSaveBlobInfo](./structs/xgamesaveblobinfo.md) | Information about the XGameSaveBlob. |  
| [XGameSaveContainerInfo](./structs/xgamesavecontainerinfo.md) | Information about a XGameSaveContainer. |  
  
  
## Error Codes

The following error codes may be returned by XGameSave APIs. For a complete list, see [Error codes](../reference/errorcodes.md). For detailed troubleshooting guidance, see [Game Saves Debugging](../../../features/common/game-save/game-saves-debugging.md).

| Code | Value | Description |
| --- | --- | --- |
| E_GS_INVALID_CONTAINER_NAME | 0x80830001 | The name of the container is invalid. Valid container name characters include uppercase/lowercase letters, digits, underscores, and forward slashes. |
| E_GS_NO_ACCESS | 0x80830002 | The operation failed because the title does not have access to the container storage spaces. Check that the SCID and TitleId are configured correctly. |
| E_GS_OUT_OF_LOCAL_STORAGE | 0x80830003 | The device does not have enough storage capacity to save the game. |
| E_GS_USER_CANCELED | 0x80830004 | The user canceled the download of their save games. |
| E_GS_UPDATE_TOO_BIG | 0x80830005 | The size of the save update is too large. The total size of an XGameSave update must be smaller than GS_MAX_BLOB_SIZE (16 MB). |
| E_GS_QUOTA_EXCEEDED | 0x80830006 | The title's storage quota for this user has been exceeded. |
| E_GS_PROVIDED_BUFFER_TOO_SMALL | 0x80830007 | The buffer provided to the API was too small. |
| E_GS_BLOB_NOT_FOUND | 0x80830008 | The specified blob cannot be found. |
| E_GS_NO_SERVICE_CONFIGURATION | 0x80830009 | The title is not properly configured for connected storage. Check that the SCID is correct and the title is configured in Partner Center. |
| E_GS_CONTAINER_NOT_IN_SYNC | 0x8083000A | The container is not synchronized yet. Ensure the XGameSave container is synchronized before submitting updates. |
| E_GS_CONTAINER_SYNC_FAILED | 0x8083000B | The synchronization of the container failed. |
| E_GS_USER_NOT_REGISTERED_IN_SERVICE | 0x8083000C | The user's MSA is not yet an Xbox services account. |
| E_GS_HANDLE_EXPIRED | 0x8083000D | The handle used by the function expired and must be reacquired. |
| E_GS_ASYNC_FUNCTION_REQUIRED | 0x8083000E | This synchronous function is being called on a time-sensitive thread and risks deadlocks. Use the async implementation instead. |
| E_GS_PROVIDER_MISMATCH | 0x8083000F | The game is mixing XGameSave and XGameSaveFiles calls, which is not supported. |

## Conceptual documentation

- [Game Saves overview](../features\common\game-save/game-saves-overview.md)
- [XGameSave guide](../../../features/common/game-save/xgamesave.md)
- [Game Saves Debugging](../../../features/common/game-save/game-saves-debugging.md)

## See also
[System API reference](../reference\system/gc-reference-system-toc.md)  




