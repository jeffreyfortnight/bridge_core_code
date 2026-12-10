---
author: M-Stahl
title: "XGameSaveInitializeProviderResult"
description: "Contains the results of a XGameSaveInitializeProviderAsync call."
kindex: XGameSaveInitializeProviderResult
ms.author: kelcon
ms.topic: reference
edited: 00/00/0000
quality: good
applies-to: pc-gdk
ms.date: '08/01/2022'
permissioned-type: public
---

# XGameSaveInitializeProviderResult  

Contains the results of a [XGameSaveInitializeProviderAsync](./xgamesaveinitializeprovider.md) call.  

## Syntax  
  
```cpp
HRESULT XGameSaveInitializeProviderResult(  
         XAsyncBlock* async,  
         XGameSaveProviderHandle* provider  
)  
```  
  
### Parameters  
  
*async* &nbsp;&nbsp;\_In\_  
Type: [XAsyncBlock*](../../xasync/structs/xasyncblock.md)  

  
Asyncblock passed from the [XGameSaveInitializeProviderAsync](./xgamesaveinitializeprovider.md) call. 


*provider* &nbsp;&nbsp;\_Outptr\_result\_nullonfailure\_  
Type: XGameSaveProviderHandle*  

  
the gs_provider_handle_t to be assigned.  


  
### Return value
Type: HRESULT
  
Function result.  
  
## Remarks  
  
This function is called as a part of the AsyncBlock call function of [XGameSaveInitializeProviderAsync](./xgamesaveinitializeprovider.md). This function will be used to get the results of [XGameSaveInitializeProviderAsync](./xgamesaveinitializeprovider.md) and will return the **XGameSaveProviderHandle** created by the call. Result methods are commonly written in line with the asynchronous call which will call them later, but can also be written as separate functions.
  
## Requirements  
  
**Header:** XGameSave.h
  
**Library:** xgameruntime.lib  
  
**Supported platforms:** Windows, Xbox One family consoles and Xbox Series consoles  
  

## Conceptual documentation

- [Asynchronous programming design goals and improvements](../features\common\async/async-whitepaper.md)

## See also  
[XGameSave](../reference\system\xgamesave/xgamesave_members.md)  
[XGameSaveInitializeProviderAsync](./xgamesaveinitializeprovider.md)  
[Debugging Game Saves](../features\common\game-save/game-saves-debugging.md)


