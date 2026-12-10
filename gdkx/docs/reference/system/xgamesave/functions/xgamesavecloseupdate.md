---
author: M-Stahl
title: "XGameSaveCloseUpdate"
description: "Closes a XGameSaveUpdate."
kindex: XGameSaveCloseUpdate
ms.author: kelcon
ms.topic: reference
edited: 02/10/2020
quality: good
applies-to: pc-gdk
ms.date: '08/01/2022'
permissioned-type: public
---

# XGameSaveCloseUpdate  

Closes an XGameSaveUpdate.  

## Syntax  
  
```cpp
void XGameSaveCloseUpdate(  
         XGameSaveUpdateHandle context  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: XGameSaveUpdateHandle  

  
Handle to the XGameSaveUpdate to be closed.  


  
### Return value
Type: void
  
Function result.  
  
## Remarks  
  
> [!NOTE]
> This function isn't safe to call on a time-sensitive thread. For more information, see [Time-sensitive threads](../gdk-dev\console-dev\overviews\threads/time-sensitive-threads.md).  
  
Call this function when you have finished using an XGameSaveUpdateHandle. If you do not close the context handle for a game save update you will cause a memory leak. Every call made to [XGameSaveCreateUpdate](./xgamesavecreateupdate.md) should have a matching call to **XGameSaveCloseUpdate**.  
  
## Requirements  
  
**Header:** XGameSave.h
  
**Library:** xgameruntime.lib  
  
**Supported platforms:** Windows, Xbox One family consoles and Xbox Series consoles  
  

## Conceptual documentation

- [Time-sensitive threads](../gdk-dev\console-dev\overviews\threads/time-sensitive-threads.md)

## See also  
[XGameSave](../reference\system\xgamesave/xgamesave_members.md)  
[XGameSaveCreateUpdate](./xgamesavecreateupdate.md)  
[Debugging Game Saves](../features\common\game-save/game-saves-debugging.md)


