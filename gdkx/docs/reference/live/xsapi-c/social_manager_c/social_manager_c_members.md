---
author: joannaleecy
title: "social_manager_c (contents)"
description: "Social Manager C API"
kindex: social_manager_c
ms.topic: article
edited: 00/00/0000
applies-to: pc-gdk
ms.date: '08/01/2022'
permissioned-type: public
---

# social_manager_c  



  
## Enumerations  
  
| Enumeration | Description |  
| --- | --- |  
| [XblPresenceFilter](../reference\live\xsapi-c\social_manager_c\enums/xblpresencefilter.md) | The filter level of information. Title will only show users associated with a particular title. |  
| [XblRelationshipFilter](../reference\live\xsapi-c\social_manager_c\enums/xblrelationshipfilter.md) | Possible relationship types to filter by. |  
| [XblSocialManagerEventType](../reference\live\xsapi-c\social_manager_c\enums/xblsocialmanagereventtype.md) | The types of possible social manager events. |  
| [XblSocialManagerExtraDetailLevel](../reference\live\xsapi-c\social_manager_c\enums/xblsocialmanagerextradetaillevel.md) | Controls how much information is exposed in each xbox_live_social_graph_user. Detail level can only be set on construction of social_manager. |  
| [XblSocialUserGroupType](../reference\live\xsapi-c\social_manager_c\enums/xblsocialusergrouptype.md) | Identifies type of social user group created. |  
  
## Functions  
  
| Function | Description |  
| --- | --- |  
| [XblSocialManagerAddLocalUser](../reference\live\xsapi-c\social_manager_c\functions/xblsocialmanageraddlocaluser.md) | Create a social graph for the specified local user. |  
| [XblSocialManagerCreateSocialUserGroupFromFilters](../reference\live\xsapi-c\social_manager_c\functions/xblsocialmanagercreatesocialusergroupfromfilters.md) | Constructs a XblSocialManagerUserGroup, which is a collection of users with social information. |  
| [XblSocialManagerCreateSocialUserGroupFromList](../reference\live\xsapi-c\social_manager_c\functions/xblsocialmanagercreatesocialusergroupfromlist.md) | Constructs a social XblSocialManagerUserGroup, which is a collection of users with social information. |  
| [XblSocialManagerDestroySocialUserGroup](../reference\live\xsapi-c\social_manager_c\functions/xblsocialmanagerdestroysocialusergroup.md) | Destroys a created Social User Group. |  
| [XblSocialManagerDoWork](../reference\live\xsapi-c\social_manager_c\functions/xblsocialmanagerdowork.md) | Called whenever the title wants to update the social graph and get list of change events. |  
| [XblSocialManagerGetLocalUserCount](../reference\live\xsapi-c\social_manager_c\functions/xblsocialmanagergetlocalusercount.md) | Get the number of local users currently tracked by SocialManager. |  
| [XblSocialManagerGetLocalUsers](../reference\live\xsapi-c\social_manager_c\functions/xblsocialmanagergetlocalusers.md) | Returns user handles for all users tracked by SocialManager. |  
| [XblSocialManagerPresenceRecordIsUserPlayingTitle](../reference\live\xsapi-c\social_manager_c\structs/xblsocialmanagerpresencerecord.md) | Query whether the user associated with the provided presence record is playing a given title id. |  
| [XblSocialManagerRemoveLocalUser](../reference\live\xsapi-c\social_manager_c\functions/xblsocialmanagerremovelocaluser.md) | Immediately removes a social graph for the specified local user. |  
| [XblSocialManagerSetRichPresencePollingStatus](../reference\live\xsapi-c\social_manager_c\functions/xblsocialmanagersetrichpresencepollingstatus.md) | Sets whether to enable social manager to poll every 30 seconds from the presence service. |  
| [XblSocialManagerUpdateSocialUserGroup](../reference\live\xsapi-c\social_manager_c\functions/xblsocialmanagerupdatesocialusergroup.md) | Updates specified social user group to new group of users. |  
| [XblSocialManagerUserGroupGetFilters](../reference\live\xsapi-c\social_manager_c\structs/xblsocialmanageruser.md) | Gets the filters for a filter group. |  
| [XblSocialManagerUserGroupGetLocalUser](../reference\live\xsapi-c\social_manager_c\structs/xblsocialmanageruser.md) | Gets local user the group is associated with. |  
| [XblSocialManagerUserGroupGetType](../reference\live\xsapi-c\social_manager_c\structs/xblsocialmanageruser.md) | Gets the type of a Social Manager user group. |  
| [XblSocialManagerUserGroupGetUsers](../reference\live\xsapi-c\social_manager_c\structs/xblsocialmanageruser.md) | Gets an XblSocialManagerUserPtrArray of the users tracked by the user group. |  
| [XblSocialManagerUserGroupGetUsersTrackedByGroup](../reference\live\xsapi-c\social_manager_c\structs/xblsocialmanageruser.md) | Gets a pointer to an XSAPI owned array of xuids tracked by the group. |  
  
## Handles  
  
| Handle | Description |  
| --- | --- |  
| [XblSocialManagerUserGroupHandle](../reference\live\xsapi-c\social_manager_c\structs/xblsocialmanageruser.md) | A handle to a social manager user group. |  
  
## Structures  
  
| Structure | Description |  
| --- | --- |  
| [XblPreferredColor](../reference\live\xsapi-c\social_manager_c\structs/xblpreferredcolor.md) | Preferred color for the user. Set via the shell. |  
| [XblSocialManagerEvent](../reference\live\xsapi-c\social_manager_c\enums/xblsocialmanagereventtype.md) | An event that something in the social graph has changed. |  
| [XblSocialManagerPresenceRecord](../reference\live\xsapi-c\social_manager_c\structs/xblsocialmanagerpresencerecord.md) | Social manager presence record. Shows information on users current presence status and stores title records. |  
| [XblSocialManagerPresenceTitleRecord](../reference\live\xsapi-c\social_manager_c\structs/xblsocialmanagerpresencetitlerecord.md) | Social manager version of the presence title record. Gives information about different titles presence information. |  
| [XblSocialManagerUser](../reference\live\xsapi-c\social_manager_c\structs/xblsocialmanageruser.md) | Xbox Social User that contains profile, presence, preferred color, and title history data. |  
| [XblTitleHistory](../reference\live\xsapi-c\social_manager_c\structs/xbltitlehistory.md) | Data about whether the user has played the title. |  




