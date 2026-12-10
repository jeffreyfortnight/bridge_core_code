---
author: joannaleecy
title: "XblTitleStorageUploadBlobResult"
description: "Get the result for a completed XblTitleStorageUploadBlobAsync operation."
kindex: XblTitleStorageUploadBlobResult
ms.topic: reference
edited: 00/00/0000
applies-to: pc-gdk
quality: good
ms.date: '08/01/2022'
permissioned-type: public
---

# XblTitleStorageUploadBlobResult  

Get the result for a completed XblTitleStorageUploadBlobAsync operation.  

## Syntax  
  
```cpp
HRESULT XblTitleStorageUploadBlobResult(  
         XAsyncBlock* async,  
         XblTitleStorageBlobMetadata* blobMetadata  
)  
```  
  
### Parameters  
  
*async* &nbsp;&nbsp;\_In\_  
Type: XAsyncBlock*  
  
The same AsyncBlock that passed to XblTitleStorageUploadBlobAsync.  
  
*blobMetadata* &nbsp;&nbsp;\_Out\_  
Type: [XblTitleStorageBlobMetadata*](../structs/xbltitlestorageblobmetadata.md)  
  
A caller allocated XblTitleStorageBlobMetadata that passes back the uploaded blob metadata.  
  
  
### Return value  
Type: HRESULT
  
HRESULT return code for this API operation.
  
## Requirements  
  
**Header:** title_storage_c.h
  
**Library:** Microsoft.Xbox.Services.14x.GDK.C.lib
  
## See also  
[title_storage_c](../gdk-dev\console-dev\overviews\file-system/storage.md)  
  
  



