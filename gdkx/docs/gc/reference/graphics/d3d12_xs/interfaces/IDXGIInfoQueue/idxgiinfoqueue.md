---
author: sdgmiller
title: "IDXGIInfoQueue (Xbox Series consoles)"
description: "This interface controls the debug information queue, and can only be used if the debug layer is turned on."
kindex: IDXGIInfoQueue
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIInfoQueue (Xbox Series consoles)  
  
This interface controls the debug information queue, and can only be used if the debug layer is turned on.  
  
## Syntax  
  
```cpp  
class IDXGIInfoQueue : public IGraphicsUnknown  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [AddApplicationMessage](./methods/idxgiinfoqueue_addapplicationmessage.md) | Adds a user-defined message to the message queue and sends that message to the debug output. |  
| [AddMessage](./methods/idxgiinfoqueue_addmessage.md) | Adds a debug message to the message queue and sends that message to the debug output. |  
| [AddRetrievalFilterEntries](./methods/idxgiinfoqueue_addretrievalfilterentries.md) | Adds retrieval filters to the top of the retrieval-filter stack. |  
| [AddStorageFilterEntries](./methods/idxgiinfoqueue_addstoragefilterentries.md) | Adds storage filters to the top of the storage-filter stack. |  
| [ClearRetrievalFilter](./methods/idxgiinfoqueue_clearretrievalfilter.md) | Removes a retrieval filter from the top of the retrieval-filter stack. |  
| [ClearStorageFilter](./methods/idxgiinfoqueue_clearstoragefilter.md) | Removes a storage filter from the top of the storage-filter stack. |  
| [ClearStoredMessages](./methods/idxgiinfoqueue_clearstoredmessages.md) | Clears all messages from the message queue. |  
| [GetBreakOnCategory](./methods/idxgiinfoqueue_getbreakoncategory.md) | Determines whether the break on a message category is turned on or off. |  
| [GetBreakOnID](./methods/idxgiinfoqueue_getbreakonid.md) | Determines whether the break on a message identifier is turned on or off. |  
| [GetBreakOnSeverity](./methods/idxgiinfoqueue_getbreakonseverity.md) | Determines whether the break on a message severity level is turned on or off. |  
| [GetMessage](./methods/idxgiinfoqueue_getmessage.md) | Gets a message from the message queue. |  
| [GetMessageCountLimit](./methods/idxgiinfoqueue_getmessagecountlimit.md) | Gets the maximum number of messages that can be added to the message queue. |  
| [GetMuteDebugOutput](./methods/idxgiinfoqueue_getmutedebugoutput.md) | Determines whether the debug output is turned on or off. |  
| [GetNumMessagesAllowedByStorageFilter](./methods/idxgiinfoqueue_getnummessagesallowedbystoragefilter.md) | Gets the number of messages that a storage filter allowed to pass through. |  
| [GetNumMessagesDeniedByStorageFilter](./methods/idxgiinfoqueue_getnummessagesdeniedbystoragefilter.md) | Gets the number of messages that were denied passage through a storage filter. |  
| [GetNumMessagesDiscardedByMessageCountLimit](./methods/idxgiinfoqueue_getnummessagesdiscardedbymessagecountlimit.md) | Gets the number of messages that were discarded due to the message count limit. |  
| [GetNumStoredMessages](./methods/idxgiinfoqueue_getnumstoredmessages.md) | Gets the number of messages currently stored in the message queue. |  
| [GetNumStoredMessagesAllowedByRetrievalFilters](./methods/idxgiinfoqueue_getnumstoredmessagesallowedbyretrievalfilters.md) | Gets the number of messages that can pass through a retrieval filter. |  
| [GetRetrievalFilter](./methods/idxgiinfoqueue_getretrievalfilter.md) | Gets the retrieval filter at the top of the retrieval-filter stack. |  
| [GetRetrievalFilterStackSize](./methods/idxgiinfoqueue_getretrievalfilterstacksize.md) | Gets the size of the retrieval-filter stack in bytes. |  
| [GetStorageFilter](./methods/idxgiinfoqueue_getstoragefilter.md) | Gets the storage filter at the top of the storage-filter stack. |  
| [GetStorageFilterStackSize](./methods/idxgiinfoqueue_getstoragefilterstacksize.md) | Gets the size of the storage-filter stack in bytes. |  
| [PopRetrievalFilter](./methods/idxgiinfoqueue_popretrievalfilter.md) | Pops a retrieval filter from the top of the retrieval-filter stack. |  
| [PopStorageFilter](./methods/idxgiinfoqueue_popstoragefilter.md) | Pops a storage filter from the top of the storage-filter stack. |  
| [PushCopyOfRetrievalFilter](./methods/idxgiinfoqueue_pushcopyofretrievalfilter.md) | Pushes a copy of the retrieval filter that is currently on the top of the retrieval-filter stack onto the retrieval-filter stack. |  
| [PushCopyOfStorageFilter](./methods/idxgiinfoqueue_pushcopyofstoragefilter.md) | Pushes a copy of the storage filter that is currently on the top of the storage-filter stack onto the storage-filter stack. |  
| [PushDenyAllRetrievalFilter](./methods/idxgiinfoqueue_pushdenyallretrievalfilter.md) | Pushes a deny-all retrieval filter onto the retrieval-filter stack. |  
| [PushDenyAllStorageFilter](./methods/idxgiinfoqueue_pushdenyallstoragefilter.md) | Pushes a deny-all storage filter onto the storage-filter stack. |  
| [PushEmptyRetrievalFilter](./methods/idxgiinfoqueue_pushemptyretrievalfilter.md) | Pushes an empty retrieval filter onto the retrieval-filter stack. |  
| [PushEmptyStorageFilter](./methods/idxgiinfoqueue_pushemptystoragefilter.md) | Pushes an empty storage filter onto the storage-filter stack. |  
| [PushRetrievalFilter](./methods/idxgiinfoqueue_pushretrievalfilter.md) | Pushes a retrieval filter onto the retrieval-filter stack. |  
| [PushStorageFilter](./methods/idxgiinfoqueue_pushstoragefilter.md) | Pushes a storage filter onto the storage-filter stack. |  
| [SetBreakOnCategory](./methods/idxgiinfoqueue_setbreakoncategory.md) | Sets a message category to break on when a message with that category passes through the storage filter. |  
| [SetBreakOnID](./methods/idxgiinfoqueue_setbreakonid.md) | Sets a message identifier to break on when a message with that identifier passes through the storage filter. |  
| [SetBreakOnSeverity](./methods/idxgiinfoqueue_setbreakonseverity.md) | Sets a message severity level to break on when a message with that severity level passes through the storage filter. |  
| [SetMessageCountLimit](./methods/idxgiinfoqueue_setmessagecountlimit.md) | Sets the maximum number of messages that can be added to the message queue. |  
| [SetMuteDebugOutput](./methods/idxgiinfoqueue_setmutedebugoutput.md) | Turns the debug output on or off. |  
  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  
  


