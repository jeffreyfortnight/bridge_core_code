---
author: joannaleecy
title: "achievements_c (contents)"
description: "Achievements C API"
kindex: achievements_c
ms.topic: article
edited: 00/00/0000
applies-to: pc-gdk
ms.date: '08/01/2022'
permissioned-type: public
---

# achievements_c  



  
## Enumerations  
  
| Enumeration | Description |  
| --- | --- |  
| [XblAchievementMediaAssetType](../reference\live\xsapi-c\achievements_c\enums/xblachievementmediaassettype.md) | Enumeration values that indicate the media asset type associated with the achievement. |  
| [XblAchievementOrderBy](../reference\live\xsapi-c\achievements_c\enums/xblachievementorderby.md) | Enumeration values that indicate the achievement sort order. |  
| [XblAchievementParticipationType](../reference\live\xsapi-c\achievements_c\enums/xblachievementparticipationtype.md) | Enumeration values that indicate the participation type for an achievement. |  
| [XblAchievementProgressState](../reference\live\xsapi-c\achievements_c\enums/xblachievementprogressstate.md) | Enumeration values that indicate the state of a player's progress towards unlocking an achievement. |  
| [XblAchievementRewardType](../reference\live\xsapi-c\achievements_c\enums/xblachievementrewardtype.md) | Enumeration values that indicate the reward type for an achievement. |  
| [XblAchievementType](../reference\live\xsapi-c\achievements_c\enums/xblachievementtype.md) | Enumeration values that indicate the achievement type. |  
| [XblAchievementRarityCategory](../reference\live\xsapi-c\achievements_c\enums/xblachievementraritycategory.md) | Enumeration values that indicate the rarity category for an achievement. |  
  
## Functions  
  
| Function | Description |  
| --- | --- |  
| [XblAchievementsGetAchievementAsync](../reference\live\xsapi-c\achievements_c\functions/xblachievementsgetachievementasync.md) | Gets an achievement for a player with a specific achievement ID. |  
| [XblAchievementsGetAchievementResult](../reference\live\xsapi-c\achievements_c\functions/xblachievementsgetachievementresult.md) | Get the result handle from an XblAchievementsGetAchievementAsync call. |  
| [XblAchievementsGetAchievementsForTitleIdAsync](../reference\live\xsapi-c\achievements_c\functions/xblachievementsgetachievementsfortitleidasync.md) | Gets the first page of achievements for a player of the specified title. |  
| [XblAchievementsGetAchievementsForTitleIdResult](../reference\live\xsapi-c\achievements_c\functions/xblachievementsgetachievementsfortitleidresult.md) | Get XblAchievementsResultHandle from an XblAchievementsGetAchievementsForTitleIdAsync call. |  
| [XblAchievementsResultCloseHandle](../reference\live\xsapi-c\achievements_c\functions/xblachievementsresultclosehandle.md) | Closes the XblAchievementsResultHandle. |  
| [XblAchievementsResultDuplicateHandle](../reference\live\xsapi-c\achievements_c\functions/xblachievementsresultduplicatehandle.md) | Duplicates a XblAchievementsResultHandle. |  
| [XblAchievementsResultGetAchievements](../reference\live\xsapi-c\achievements_c\structs/xblachievement.md) | Get a list of XblAchievement objects. |  
| [XblAchievementsResultGetNextAsync](../reference\live\xsapi-c\achievements_c\functions/xblachievementsresultgetnextasync.md) | Gets the result of next page of achievements for a player of the specified title. |  
| [XblAchievementsResultGetNextResult](../reference\live\xsapi-c\achievements_c\functions/xblachievementsresultgetnextresult.md) | Get XblAchievementsResultHandle from an XblAchievementsResultGetNextAsync call. |  
| [XblAchievementsResultHasNext](../reference\live\xsapi-c\achievements_c\functions/xblachievementsresulthasnext.md) | Checks if there are more pages of achievements to retrieve from the service. |  
| [XblAchievementsUpdateAchievementAsync](../reference\live\xsapi-c\achievements_c\functions/xblachievementsupdateachievementasync.md) | Allow achievement progress to be updated and achievements to be unlocked. |  
| [XblAchievementsUpdateAchievementForTitleIdAsync](../reference\live\xsapi-c\achievements_c\functions/xblachievementsupdateachievementfortitleidasync.md) | Allow achievement progress to be updated and achievements to be unlocked. |  
| [XblAchievementUnlockAddNotificationHandler](../reference\live\xsapi-c\achievements_c\functions/xblachievementunlockaddnotificationhandler.md) | Registers an event handler for achievement unlock notifications. |  
| [XblAchievementUnlockHandler](../reference\live\xsapi-c\achievements_c\structs/xblachievement.md) | Handle for Function handling achievement unlock events. |  
| [XblAchievementUnlockRemoveNotificationHandler](../reference\live\xsapi-c\achievements_c\functions/xblachievementunlockremovenotificationhandler.md) | Unregisters an event handler for achievement unlock notifications. |  
| [XblAchievementsAddAchievementProgressChangeHandler](../reference\live\xsapi-c\achievements_c\functions/xblachievementsaddachievementprogresschangehandler.md) | Registers an event handler for achievement progress change notifications. |  
| [XblAchievementsProgressChangeHandler](../reference\live\xsapi-c\achievements_c\functions/xblachievementsprogresschangehandler.md) | A callback invoked when a progress is made on an achievement. |  
| [XblAchievementsRemoveAchievementProgressChangeHandler](../reference\live\xsapi-c\achievements_c\functions/xblachievementsremoveachievementprogresschangehandler.md) | Removes an event handler for achievement progress change notifications. |  
  
## Handles  
  
| Handle | Description |  
| --- | --- |  
| [XblAchievementsResultHandle](../reference\live\xsapi-c\achievements_c\handles/xblachievementsresulthandle.md) | A handle to an achievement result. |  
  
## Structures  
  
| Structure | Description |  
| --- | --- |  
| [XblAchievement](../reference\live\xsapi-c\achievements_manager_c\functions/xblachievementsmanagerresultgetachievements.md) | Represents an achievement, a system-wide mechanism for directing and rewarding users' in-game actions consistently across all games. |  
| [XblAchievementMediaAsset](../reference\live\xsapi-c\achievements_c\enums/xblachievementmediaassettype.md) | Represents a media asset for an achievement. |  
| [XblAchievementProgression](../reference\live\xsapi-c\achievements_c\structs/xblachievementprogression.md) | Represents progress details about the achievement, including requirements. |  
| [XblAchievementRequirement](../reference\live\xsapi-c\achievements_c\structs/xblachievementrequirement.md) | Represents requirements for unlocking the achievement. |  
| [XblAchievementReward](../reference\live\xsapi-c\achievements_c\enums/xblachievementrewardtype.md) | Represents a reward that is associated with the achievement. |  
| [XblAchievementTimeWindow](../reference\live\xsapi-c\achievements_c\structs/xblachievementtimewindow.md) | Represents an interval of time during which an achievement can be unlocked. |  
| [XblAchievementTitleAssociation](../reference\live\xsapi-c\achievements_c\structs/xblachievementtitleassociation.md) | Represents the association between a title and achievements. |  
| [XblAchievementUnlockEvent](../reference\live\xsapi-c\achievements_c\structs/xblachievementunlockevent.md) | Represents an Achievement Unlock notification received from the notification service. |  
| [XblAchievementProgressChangeEntry](../reference\live\xsapi-c\achievements_c\structs/xblachievementprogresschangeentry.md) | An entry for XblAchievementProgressChangeEventArgs representing a progress update for a single achievement. |  
| [XblAchievementProgressChangeEventArgs](../reference\live\xsapi-c\achievements_c\structs/xblachievementprogresschangeeventargs.md) | Event arguments for achievement progress changes. |  




