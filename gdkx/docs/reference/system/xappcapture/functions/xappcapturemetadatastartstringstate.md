---
author: M-Stahl
title: "XAppCaptureMetadataStartStringState"
description: "Add a metadata state with a string value to your app capture."
kindex: XAppCaptureMetadataStartStringState
ms.author: ddobyns
ms.topic: reference
edited: 02/10/2020
quality: good
applies-to: pc-gdk
ms.date: '08/01/2022'
permissioned-type: public
---

# AppCaptureMetadataStartStringState  

Add a metadata state with a string value to your app capture.  

## Syntax  
  
```cpp
HRESULT XAppCaptureMetadataStartStringState(  
         const char* name,  
         const char* value,  
         XAppCaptureMetadataPriority priority  
)  
```  
  
### Parameters  
  
*name* &nbsp;&nbsp;\_In\_z\_  
Type: char*  

  
Name of the state being added to the app capture timeline.  


*value* &nbsp;&nbsp;\_In\_z\_  
Type: char*  

  
Value of the state being added to the timeline. Must be a string.  


*priority* &nbsp;&nbsp;\_In\_  
Type: [XAppCaptureMetadataPriority](../enums/xappcapturemetadatapriority.md)  

  
Priority of the metadata. Used to determine what is saved in the case that storage limiters are exceeded. A member of the [XAppCaptureMetadataPriority](../enums/xappcapturemetadatapriority.md) enumeration.  


  
### Return value
Type: HRESULT
  
Function result.  
  
## Remarks  
  
> [!NOTE]
> This function isn't safe to call on a time-sensitive thread. For more information, see [Time-sensitive threads](../gdk-dev\console-dev\overviews\threads/time-sensitive-threads.md).  
  
The system associates a metadata state with the window of time between when the state is started and when it's value is changed or the state is stopped with a call to [XAppCaptureMetaDataStopAllStates](./xappcapturemetadatastopallstates.md). This metadata is used to identify events during live streams, and captured playback to categorize and search content. To store a string value that applies to an instantaneous moment in time, use [XAppCaptureMetadataAddStringEvent](./xappcapturemetadataaddstringevent.md).  
  
> [!CAUTION]
> Metadata may be uploaded to Xbox Live and/or saved to .mp4 files, screenshots or used during broadcast, as such, private user info should never be logged with meta data.  
  
## Requirements  
  
**Header:** XAppCapture.h
  
**Library:** xgameruntime.lib
  
**Supported platforms:** Windows, Xbox One family consoles and Xbox Series consoles  
  

## Conceptual documentation

- [Time-sensitive threads](../gdk-dev\console-dev\overviews\threads/time-sensitive-threads.md)

## See also  
[GameDVR Overview](../features\console\game-dvr/gamedvr-broadcast.md)  
[XAppCapture Members](../reference\system\xappcapture/xappcapture_members.md)  
  
  


