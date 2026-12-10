---
author: joannaleecy
title: "privacy_c (contents)"
description: "Privacy C API"
kindex: privacy_c
ms.topic: article
edited: 00/00/0000
applies-to: pc-gdk
ms.date: '08/01/2022'
permissioned-type: public
---

# privacy_c  



  
## Enumerations  
  
| Enumeration | Description |  
| --- | --- |  
| [XblAnonymousUserType](../reference\live\xsapi-c\privacy_c\enums/xblanonymoususertype.md) | Represents the different classes of non-Xbox Live users that we can check permissions for. |  
| [XblPermission](../reference\live\xsapi-c\privacy_c\structs/xblpermissioncheckresult.md) | Actions that a client can check permission for. |  
| [XblPermissionDenyReason](../reference\live\xsapi-c\privacy_c\structs/xblpermissiondenyreasondetails.md) | This describes the various ways that we expose to a requestor why a permission check may fail. |  
| [XblPrivacyListChangeType](../reference\live\xsapi-c\privacy_c\enums/xblprivacylistchangetype.md) | Defines the type of change that occurred on a privacy list. |  
| [XblPrivacySetting](../reference\live\xsapi-c\privacy_c\enums/xblprivacysetting.md) | All of the things protected by the Privacy Engine. |  
| [XblPrivilege](../reference\live\xsapi-c\privacy_c\enums/xblprivilege.md) | Controls user's privileges. |  
  
## Functions  
  
| Function | Description |  
| --- | --- |  
| [XblPrivacyAddBlockListChangedHandler](../reference\live\xsapi-c\privacy_c\functions/xblprivacyaddblocklistchangedhandler.md) | Registers an event handler for notifications when the user's block list changes. |  
| [XblPrivacyAddMuteListChangedHandler](../reference\live\xsapi-c\privacy_c\functions/xblprivacyaddmutelistchangedhandler.md) | Registers an event handler for notifications when the user's mute list changes. |  
| [XblPrivacyBatchCheckPermissionAsync](../reference\live\xsapi-c\privacy_c\functions/xblprivacybatchcheckpermissionasync.md) | Check multiple permissions with multiple target users. Each permission will be checked against each target user. |  
| [XblPrivacyBatchCheckPermissionResult](../reference\live\xsapi-c\privacy_c\functions/xblprivacybatchcheckpermissionresult.md) | Get the results for an XblPrivacyBatchCheckPermissionAsync call. |  
| [XblPrivacyBatchCheckPermissionResultSize](../reference\live\xsapi-c\privacy_c\functions/xblprivacybatchcheckpermissionresult.md) | Get the result size for an XblPrivacyBatchCheckPermissionAsync call. |  
| [XblPrivacyCheckPermissionAsync](../reference\live\xsapi-c\privacy_c\functions/xblprivacycheckpermissionasync.md) | Check a single permission with a single target user. |  
| [XblPrivacyCheckPermissionForAnonymousUserAsync](../reference\live\xsapi-c\privacy_c\functions/xblprivacycheckpermissionforanonymoususerasync.md) | Check a single permission for class of anonymous users. |  
| [XblPrivacyCheckPermissionForAnonymousUserResult](../reference\live\xsapi-c\privacy_c\functions/xblprivacycheckpermissionforanonymoususerresultsize.md) | Get the result for an XblPrivacyCheckPermissionForAnonymousUserAsync call. |  
| [XblPrivacyCheckPermissionForAnonymousUserResultSize](../reference\live\xsapi-c\privacy_c\functions/xblprivacycheckpermissionforanonymoususerresultsize.md) | Get the result size for an XblPrivacyCheckPermissionForAnonymousUserAsync call. |  
| [XblPrivacyCheckPermissionResult](../reference\live\xsapi-c\privacy_c\functions/xblprivacycheckpermissionresult.md) | Get the result for an XblPrivacyCheckPermissionAsync call. |  
| [XblPrivacyCheckPermissionResultSize](../reference\live\xsapi-c\privacy_c\functions/xblprivacycheckpermissionresult.md) | Get the result size for an XblPrivacyCheckPermissionAsync call. |  
| [XblPrivacyGetAvoidListAsync](../reference\live\xsapi-c\privacy_c\functions/xblprivacygetavoidlistasync.md) | Get the list of Xuids the calling user should avoid during multiplayer matchmaking. |  
| [XblPrivacyGetAvoidListResult](../reference\live\xsapi-c\privacy_c\functions/xblprivacygetavoidlistresult.md) | Get result for an XblPrivacyGetAvoidListAsync call. |  
| [XblPrivacyGetAvoidListResultCount](../reference\live\xsapi-c\privacy_c\functions/xblprivacygetavoidlistresult.md) | Get result count for an XblPrivacyGetAvoidListAsync call. |  
| [XblPrivacyGetMuteListAsync](../reference\live\xsapi-c\privacy_c\functions/xblprivacygetmutelistasync.md) | Get the list of Xuids that the calling user should not hear (mute) during multiplayer matchmaking. |  
| [XblPrivacyGetMuteListResult](../reference\live\xsapi-c\privacy_c\functions/xblprivacygetmutelistresultcount.md) | Get result for an XblPrivacyGetMuteListAsync call. |  
| [XblPrivacyGetMuteListResultCount](../reference\live\xsapi-c\privacy_c\functions/xblprivacygetmutelistresultcount.md) | Get result count for an XblPrivacyGetMuteListAsync call. |  
| [XblPrivacyRemoveBlockListChangedHandler](../reference\live\xsapi-c\privacy_c\functions/xblprivacyremoveblocklistchangedhandler.md) | Removes a block list change handler. |  
| [XblPrivacyRemoveMuteListChangedHandler](../reference\live\xsapi-c\privacy_c\functions/xblprivacyremovemutelistchangedhandler.md) | Removes a mute list change handler. |  
  
## Structures  
  
| Structure | Description |  
| --- | --- |  
| [XblPermissionCheckResult](../reference\live\xsapi-c\privacy_c\structs/xblpermissioncheckresult.md) | Struct describing the result of a permission check request. |  
| [XblPermissionDenyReasonDetails](../reference\live\xsapi-c\privacy_c\structs/xblpermissiondenyreasondetails.md) | This struct gives details about why permission is denied. |  
| [XblPrivacyBlockListChangeEventArgs](../reference\live\xsapi-c\privacy_c\structs/xblprivacyblocklistchangeeventargs.md) | Event arguments for a block list change. |  
| [XblPrivacyMuteListChangeEventArgs](../reference\live\xsapi-c\privacy_c\structs/xblprivacymutelistchangeeventargs.md) | Event arguments for a mute list change. |  



