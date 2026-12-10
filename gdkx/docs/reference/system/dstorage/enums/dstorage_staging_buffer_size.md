---
author: tadswift
title: "DSTORAGE_STAGING_BUFFER_SIZE"
description: "Valid staging buffer sizes."
kindex: DSTORAGE_STAGING_BUFFER_SIZE
ms.topic: reference
edited: 05/02/2020
ms.date: '06/11/2025'
permissioned-type: private
---

# DSTORAGE_STAGING_BUFFER_SIZE  

Valid staging buffer sizes.    

## Syntax  
  
```cpp
enum DSTORAGE_STAGING_BUFFER_SIZE  : UINT32  
{  
    DSTORAGE_STAGING_BUFFER_SIZE_0 = 0,  
    DSTORAGE_STAGING_BUFFER_SIZE_16MB = 16 * 1048576,  
    DSTORAGE_STAGING_BUFFER_SIZE_20MB = 20 * 1048576,  
    DSTORAGE_STAGING_BUFFER_SIZE_24MB = 24 * 1048576,  
    DSTORAGE_STAGING_BUFFER_SIZE_28MB = 28 * 1048576,  
    DSTORAGE_STAGING_BUFFER_SIZE_32MB = 32 * 1048576,  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| DSTORAGE_STAGING_BUFFER_SIZE_0 | Zero bytes. |  
| DSTORAGE_STAGING_BUFFER_SIZE_16MB | 16 MB |  
| DSTORAGE_STAGING_BUFFER_SIZE_20MB | 20 MB |  
| DSTORAGE_STAGING_BUFFER_SIZE_24MB | 24 MB |  
| DSTORAGE_STAGING_BUFFER_SIZE_28MB | 28 MB |  
| DSTORAGE_STAGING_BUFFER_SIZE_32MB | 32 MB *Default Size* |
  
## Remarks  

This enumeration is used by the [IDStorageFactoryX::SetStagingBufferSize](../interfaces/IDStorageFactoryX/methods/idstoragefactoryx_setstagingbuffersize.md) method. 

The staging buffer temporarily stores content loaded from the storage device before it is decrypted or decompressed. The default size is 32MB, but experimentation has shown that the size can be reduced to save memory with minimal performance reduction.

The read speeds verses the Staging Buffer size can be seen in the graph below. **Note:** All read speeds shown are approximations from a performance app and are not guaranteed for your title.

![Staging Buffer Size tests](DStorage_StagingBuffer_graph.png)

If only memory-sourced queues are used, the size of the staging buffer can be zero. 

For more information, see the "Staging buffer" section in [DirectStorage Overview](../gdk-dev\console-dev\overviews\file-system/storage.md). 
  
## Requirements  
  
**Header:** dstorage_xs.h  
   
**Supported platforms:** Xbox Series consoles  
  
## See also  
[DStorage](../gdk-dev\console-dev\overviews\file-system/storage.md)  
  



