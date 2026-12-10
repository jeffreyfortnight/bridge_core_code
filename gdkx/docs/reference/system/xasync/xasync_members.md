---
author: M-Stahl
title: "XAsync (API contents)"
description: "Reference material for XAsync APIs."
kindex: XAsync
ms.topic: article
edited: 00/00/0000
applies-to: pc-gdk
ms.date: '08/01/2022'
permissioned-type: public
---

# XAsync  
  
Reference material for XAsync APIs.  
  
  
## Functions  
  
| Function | Description |  
| --- | --- |  
| [XAsyncCancel](./functions/xasynccancel.md) | Attempts to cancel an asynchronous call. |  
| [XAsyncCompletionRoutine](./functions/xasynccompletionroutine.md) | Represents the completion callback for an asynchronous call. |  
| [XAsyncGetResultSize](./functions/xasyncgetresultsize.md) | Returns the required size of the buffer to pass to [XAsyncGetResult](../xasyncprovider/functions/xasyncgetresult.md). |  
| [XAsyncGetStatus](./functions/xasyncgetstatus.md) | Returns the status of the asynchronous call, optionally waiting for it to complete. |  
| [XAsyncRun](./functions/xasyncrun.md) | Asynchronously runs the specified callback function. |  
| [XAsyncWork](./functions/xasyncwork.md) | Represents the callback function invoked by [XAsyncRun](./functions/xasyncrun.md). |  
  
## Structures  
  
| Structure | Description |  
| --- | --- |  
| [XAsyncBlock](./structs/xasyncblock.md) | Represents the lifetime of an asynchronous call. |  
  
  
## Conceptual documentation

- [XAsync library overview](../features\common\async\async-libraries/async-library-xasync-example-setup-async-task.md)

## See also  

[System API reference](../reference\system/gc-reference-system-toc.md)  
[Asynchronous Programming Design Goals and Improvements](../../../features/common/async/async-whitepaper.md)  
[Asynchronous Programming Model](../../../features/common/async/async-programming-model.md)  



