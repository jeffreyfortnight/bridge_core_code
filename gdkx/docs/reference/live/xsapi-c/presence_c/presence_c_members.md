---
author: XBL
title: "presence_c (contents)"
description: Presence C API
kindex: presence_c
ms.author: tculotta
ms.topic: navigation
security: public
edited: 00/00/0000
applies-to: pc-gdk
---

# presence_c  

  
## Functions  

| Function | Description |  
| --- | --- |  
| [XblPresenceAddDevicePresenceChangedHandler](../reference\live\xsapi-c\presence_c\functions/xblpresenceadddevicepresencechangedhandler.md) | Registers an event handler for device presence change notifications. Notifications will only be received for the Users configured with [XblPresenceTrackUsers](../reference\live\xsapi-c\presence_c\functions/xblpresencetrackusers.md). |  
| [XblPresenceAddTitlePresenceChangedHandler](../reference\live\xsapi-c\presence_c\functions/xblpresenceaddtitlepresencechangedhandler.md) | Registers an event handler for title presence change notifications. Notifications will only be received for the Users and Titles configured with [XblPresenceTrackUsers](../reference\live\xsapi-c\presence_c\functions/xblpresencetrackusers.md) and [XblPresenceTrackAdditionalTitles](../reference\live\xsapi-c\presence_c\functions/xblpresencetrackadditionaltitles.md) respectively. |  
| [XblPresenceDevicePresenceChangedHandler](../reference\live\xsapi-c\presence_c\functions/xblpresencedevicepresencechangedhandler.md) | Event handler for device presence change notifications. |  
| [XblPresenceGetPresenceAsync](../reference\live\xsapi-c\presence_c\functions/xblpresencegetpresenceasync.md) | Gets presence info for a specific Xbox User Id. |  
| [XblPresenceGetPresenceForMultipleUsersAsync](../reference\live\xsapi-c\presence_c\functions/xblpresencegetpresenceformultipleusersasync.md) | Gets presence info for multiple users. |  
| [XblPresenceGetPresenceForMultipleUsersResult](../reference\live\xsapi-c\presence_c\functions/xblpresencegetpresenceformultipleusersresultcount.md) | Get result for an XblPresenceGetPresenceForMultipleUsers call. |  
| [XblPresenceGetPresenceForMultipleUsersResultCount](../reference\live\xsapi-c\presence_c\functions/xblpresencegetpresenceformultipleusersresultcount.md) | Get result count for an XblPresenceGetPresenceForMultipleUsersAsync call. |  
| [XblPresenceGetPresenceForSocialGroupAsync](../reference\live\xsapi-c\presence_c\functions/xblpresencegetpresenceforsocialgroupasync.md) | Gets presence info for a specific group of users. |  
| [XblPresenceGetPresenceForSocialGroupResult](../reference\live\xsapi-c\presence_c\functions/xblpresencegetpresenceforsocialgroupresultcount.md) | Get result for an XblPresenceGetPresenceForSocialGroup call. |  
| [XblPresenceGetPresenceForSocialGroupResultCount](../reference\live\xsapi-c\presence_c\functions/xblpresencegetpresenceforsocialgroupresultcount.md) | Get result count for an XblPresenceGetPresenceForSocialGroupAsync call. |  
| [XblPresenceGetPresenceResult](../reference\live\xsapi-c\presence_c\functions/xblpresencegetpresenceresult.md) | Get result for an XblPresenceGetPresenceAsync call. |  
| [XblPresenceRecordCloseHandle](../reference\live\xsapi-c\presence_c\functions/xblpresencerecordclosehandle.md) | Closes a XblPresenceRecordHandle. |  
| [XblPresenceRecordDuplicateHandle](../reference\live\xsapi-c\presence_c\functions/xblpresencerecordduplicatehandle.md) | Duplicates a XblPresenceRecordHandle. |  
| [XblPresenceRecordGetDeviceRecords](../reference\live\xsapi-c\presence_c\functions/xblpresencerecordgetdevicerecords.md) | Get the device presence records associated with a returned presence record. |  
| [XblPresenceRecordGetUserState](../reference\live\xsapi-c\presence_c\functions/xblpresencerecordgetuserstate.md) | Get the global presence state for a presence record. |  
| [XblPresenceRecordGetXuid](../reference\live\xsapi-c\presence_c\functions/xblpresencerecordgetxuid.md) | Get the Xuid for the user a presence record is associated with. |  
| [XblPresenceRemoveDevicePresenceChangedHandler](../reference\live\xsapi-c\presence_c\functions/xblpresenceremovedevicepresencechangedhandler.md) | Unregisters an event handler for device presence change notifications. |  
| [XblPresenceRemoveTitlePresenceChangedHandler](../reference\live\xsapi-c\presence_c\functions/xblpresenceremovetitlepresencechangedhandler.md) | Unregisters an event handler for title presence change notifications. |  
| [XblPresenceSetPresenceAsync](../reference\live\xsapi-c\presence_c\functions/xblpresencesetpresenceasync.md) | Sets presence info for the current user context. |  
| [XblPresenceStopTrackingAdditionalTitles](../reference\live\xsapi-c\presence_c\functions/xblpresencestoptrackingadditionaltitles.md) | Configures the list of titles for which real-time title presence will be tracked. Title presence updates for the specified titles will no longer be received. |  
| [XblPresenceStopTrackingUsers](../reference\live\xsapi-c\presence_c\functions/xblpresencestoptrackingusers.md) | Configures the list of users for whom real-time device and title presence updates will be tracked. Presence updates for the specified Users will no longer be received. |  
| [XblPresenceTitlePresenceChangedHandler](../reference\live\xsapi-c\presence_c\functions/xblpresencetitlepresencechangedhandler.md) | Event handler for title presence change notifications. |  
| [XblPresenceTrackAdditionalTitles](../reference\live\xsapi-c\presence_c\functions/xblpresencetrackadditionaltitles.md) | Configures the list of titles for which real-time title presence will be tracked. To receive title presence updates for titles other than the current title, they must be added using this API. |  
| [XblPresenceTrackUsers](../reference\live\xsapi-c\presence_c\functions/xblpresencetrackusers.md) | Configures the list of users for whom real-time device and title presence updates will be tracked. |  
  
## Structures  

| Structure | Description |  
| --- | --- |  
| [XblPresenceBroadcastRecord](../reference\live\xsapi-c\presence_c\structs/xblpresencebroadcastrecord.md) | The broadcast information of what the user is broadcasting. |  
| [XblPresenceDeviceRecord](../reference\live\xsapi-c\presence_c\structs/xblpresencedevicerecord.md) | Defines values representing the xbl presence device record. |  
| [XblPresenceQueryFilters](../reference\live\xsapi-c\presence_c\structs/xblpresencequeryfilters.md) | Struct passed to presence APIs to filter the presence records returned. |  
| [XblPresenceRichPresenceIds](../reference\live\xsapi-c\presence_c\structs/xblpresencerichpresenceids.md) | Ids needed to set Rich Presence. |  
| [XblPresenceTitleRecord](../reference\live\xsapi-c\presence_c\structs/xblpresencetitlerecord.md) | Defines values representing the xbl presence title record. |  
  
## Handles  

| Handle | Description |  
| --- | --- |  
| [XblPresenceRecordHandle](../reference\live\xsapi-c\presence_c\handles/xblpresencerecordhandle.md) | The handle to an xbl presence record.|  
  
## Enumerations  

| Enumeration | Description |  
| --- | --- |  
| [XblPresenceBroadcastProvider](../reference\live\xsapi-c\presence_c\enums/xblpresencebroadcastprovider.md) | Defines values representing the streaming provider.|  
| [XblPresenceDetailLevel](../reference\live\xsapi-c\presence_c\enums/xblpresencedetaillevel.md) | Defines values used to set the level of presence detail return from the service. Choosing proper detail level could help the performance of the API.|  
| [XblPresenceDeviceType](../reference\live\xsapi-c\presence_c\enums/xblpresencedevicetype.md) | Defines values used to indicate the device type associate with an XblSocialManagerPresenceTitleRecord.|  
| [XblPresenceMediaIdType](../reference\live\xsapi-c\presence_c\enums/xblpresencemediaidtype.md) | Defines values used to indicate the media id types for media presence data.|  
| [XblPresenceTitleState](../reference\live\xsapi-c\presence_c\enums/xblpresencetitlestate.md) | Defines values used to indicate the title presence state for a user.|  
| [XblPresenceTitleViewState](../reference\live\xsapi-c\presence_c\enums/xblpresencetitleviewstate.md) | Defines values used to indicate the states of the screen view of presence information.|  
| [XblPresenceUserState](../reference\live\xsapi-c\presence_c\enums/xblpresenceuserstate.md) | Defines values used to indicate the state of the user with regard to the presence service.|  




