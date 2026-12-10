---
author: joannaleecy
title: "XblTitleStorageBlobMetadataResultGetNextAsync"
description: "Retrieves the next page of XblTitleStorageBlobMetadata objects."
kindex: XblTitleStorageBlobMetadataResultGetNextAsync
ms.topic: reference
edited: 00/00/0000
applies-to: pc-gdk
quality: good
ms.date: '08/01/2022'
permissioned-type: public
---

# XblTitleStorageBlobMetadataResultGetNextAsync  

Retrieves the next page of XblTitleStorageBlobMetadata objects.  

## Syntax  
  
```cpp
HRESULT XblTitleStorageBlobMetadataResultGetNextAsync(  
         XblTitleStorageBlobMetadataResultHandle resultHandle,  
         uint32_t maxItems,  
         XAsyncBlock* async  
)  
```  
  
### Parameters  
  
*resultHandle* &nbsp;&nbsp;\_In\_  
Type: [XblTitleStorageBlobMetadataResultHandle](../handles/xbltitlestorageblobmetadataresulthandle.md)  
  
Title storage blob metadata result handle.  
  
*maxItems* &nbsp;&nbsp;\_In\_  
Type: uint32_t  
  
The maximum number of items the result can contain. Pass 0 to attempt to retrieve all items.  
  
*async* &nbsp;&nbsp;\_In\_  
Type: XAsyncBlock*  
  
Caller allocated AsyncBlock.  
  
  
### Return value  
Type: HRESULT
  
HRESULT return code for this API operation.
  
## Remarks  
  
To get the result, call [XblTitleStorageBlobMetadataResultGetNextResult](../gdk-dev\console-dev\overviews\file-system/storage.md) inside the AsyncBlock callback or after the AsyncBlock is complete.
  
## Requirements  
  
**Header:** title_storage_c.h
  
**Library:** Microsoft.Xbox.Services.14x.GDK.C.lib
  
## See also  
[title_storage_c](../gdk-dev\console-dev\overviews\file-system/storage.md)  
  
  



