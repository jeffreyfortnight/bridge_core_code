---
author: M-Stahl
title: "XGameSaveFilesGetRemainingQuota"
description: "Returns the amount of data available to store save data using the XGameSaveFiles API."
kindex: XGameSaveFilesGetRemainingQuota
ms.author: kelcon
ms.topic: reference
edited: 00/00/0000
applies-to: pc-gdk
quality: good
ms.date: '08/01/2022'
permissioned-type: public
---

# XGameSaveFilesGetRemainingQuota  

Returns the amount of data available to store save data using the XGameSaveFiles API.  

## Syntax  

```cpp
HRESULT XGameSaveFilesGetRemainingQuota(
  XUserHandle userContext,
  const char * configurationId,
  int64_t * remainingQuota
)
```

### Parameters  

`userContext`  
Type: _In_ XUserHandle  

Handle to an Xbox Live User.  

`configurationId`  
Type: _In_z_ const char *  

Service configuration ID (SCID).  

`remainingQuota`  
Type: _Out_ int64_t *  

Amount of data available to be used as game save storage.  

### Return value  

Type: HRESULT  

Function result.  

## Requirements  

**Header:** XGameSaveFiles.h  

## Conceptual documentation

- [Game Saves storage systems](../features\common\game-save/game-saves-storage-systems.md)
- [XGameSaveFiles API overview](./xgamesavefilesgetfolderwithuiasync.md)
- [Implement cloud saves in your game](../gdk-dev\pc-dev\tutorials\pc-e2e-guide\e2e-services/e2e-cloud-saves.md)

## See also  

[XGameSaveFiles members](../features\common\game-save/xgamesavefiles.md)  
[XGameSaveFiles Overview](./xgamesavefilesgetfolderwithuiasync.md)



