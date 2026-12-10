---
author: M-Stahl
title: "IDStorageQueueX (Interface contents)"
description: "Represents a DirectStorage queue."
kindex: IDStorageQueueX
ms.topic: reference
edited: 04/24/2020
ms.date: '08/01/2022'
permissioned-type: public
---

# IDStorageQueueX  

Represents a DirectStorage queue.
  
## Syntax  
  
```cpp  
class IDStorageQueueX : public IUnknown  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [CancelRequestsWithTag](./methods/idstoragequeuex_cancelrequestswithtag.md) | Attempts to cancel a group of previously enqueued read requests. |  
| [IDStorageQueueX::Close](./methods/idstoragequeuex_close.md) | Closes the DirectStorage queue. |  
| [EnqueueRequest](./methods/idstoragequeuex_enqueuerequest.md) | Enqueues a read request. |  
| [EnqueueSignal](./methods/idstoragequeuex_enqueuesignal.md) | Enqueues a fence write. |  
| [EnqueueStatus](./methods/idstoragequeuex_enqueuestatus.md) | Enqueues a status write. |  
| [GetErrorEvent](./methods/idstoragequeuex_geterrorevent.md) | Obtains an event to wait on. |  
| [RetrieveErrorRecord](./methods/idstoragequeuex_retrieveerrorrecord.md) | Retrieves an error record. |  
| [Submit](./methods/idstoragequeuex_submit.md) | Submits enqueued requests to DirectStorage. |  
| [Query](./methods/idstoragequeuex_query.md) | Obtains information about the queue. |  


## Remarks

A DirectStorage queue holds entries until the title calls
[Submit](./methods/idstoragequeuex_submit.md) on the queue, or one of the Enqueue methods
fills more than half of the queue's capacity since last submission and triggers
an automatic submission. All entries in a DirectStorage queue complete in the
order they are enqueued. 

For more information, see the "IDStorageQueueX" section in [DirectStorage
overview](../gdk-dev\console-dev\overviews\file-system/storage.md). 

## Requirements  
  
**Header:** dstorage_xs.h  
  
**Library:** dstorage.lib  
  
**Supported platforms:** Xbox Series consoles  
  
## See also  
[IDStorageFactoryX::CreateQueue](../IDStorageFactoryX/methods/idstoragefactoryx_createqueue.md)  
[DStorage](../gdk-dev\console-dev\overviews\file-system/storage.md)  
  



