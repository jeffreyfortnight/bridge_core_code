---
author: M-Stahl
title: "XGameUiShowSendGameInviteResult"
description: "Gets the result of a call to XGameUIShowSendGameInviteAsync."
kindex: XGameUiShowSendGameInviteResult
ms.author: aarocar
ms.topic: reference
edited: 01/11/2021
applies-to: pc-gdk
ms.date: '08/01/2022'
permissioned-type: public
---

# XGameUiShowSendGameInviteResult  

Gets the result of a call to [XGameUIShowSendGameInviteAsync](./xgameuishowsendgameinviteasync.md).

<a id="syntaxSection"></a>

## Syntax  

```cpp
HRESULT XGameUiShowSendGameInviteResult(  
         XAsyncBlock* async  
)  
```  

<a id="parametersSection"></a>

### Parameters  

*async* &nbsp;&nbsp;\_In\_  
Type: [XAsyncBlock](../../xasync/structs/xasyncblock.md)\*  

A pointer to the [XAsyncBlock](../../xasync/structs/xasyncblock.md) object that was passed to [XGameUIShowSendGameInviteAsync](./xgameuishowsendgameinviteasync.md).  

<a id="retvalSection"></a>

### Return value  

Type: HRESULT  

HRESULT success or error code.  

<a id="remarksSection"></a>

## Remarks  

Typically, you specify this function in [XAsyncBlock](../../xasync/structs/xasyncblock.md) as the callback function for [XGameUIShowSendGameInviteAsync](./xgameuishowsendgameinviteasync.md).  

You can also retrieve the result by calling this function after `XGameUIShowSendGameInviteAsync` completes.  

<a id="requirementsSection"></a>

## Requirements  

**Header:** XGameUI.h  

**Library:** xgameruntime.lib  

**Supported platforms:** Windows, Steam Deck, Xbox One family consoles and Xbox Series consoles  

<a id="seealsoSection"></a>

## Conceptual documentation

- [Asynchronous programming design goals and improvements](../features\common\async/async-whitepaper.md)

## See also  

[XGameUI](../reference\system\xgameui/xgameui_members.md)  
  


