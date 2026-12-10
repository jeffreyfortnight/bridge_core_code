---
author: joannaleecy
title: "user_statistics_c (contents)"
description: "User Statistics C API"
kindex: user_statistics_c
ms.topic: article
edited: 00/00/0000
applies-to: pc-gdk
ms.date: '08/01/2022'
permissioned-type: public
---

# user_statistics_c  



  
## Functions  
  
| Function | Description |  
| --- | --- |  
| functions/./functions/xblstatisticchangedhandler.md | Event handler for statistic change notifications. |  
| functions/./functions/xbluserstatisticsaddstatisticchangedhandler.md | Registers an event handler for statistic change notifications. Event handlers receive a XblStatisticChangeEventArgs object. |  
| functions/./functions/xbluserstatisticsgetmultipleuserstatisticsasync.md | Get statistics for multiple users. |  
| functions/./functions/xbluserstatisticsgetmultipleuserstatisticsformultipleserviceconfigurationsasync.md | Get statistics for users across different Service configurations. |  
| functions/./functions/xbluserstatisticsgetmultipleuserstatisticsformultipleserviceconfigurationsresult.md | Get the result for an XblUserStatisticsGetMultipleUserStatisticsAsync call. |  
| functions/./functions/xbluserstatisticsgetmultipleuserstatisticsformultipleserviceconfigurationsresultsize.md | Get the result size for an XblUserStatisticsGetMultipleUserStatisticsAsync call. |  
| functions/./functions/xbluserstatisticsgetmultipleuserstatisticsresult.md | Get the result for an XblUserStatisticsGetMultipleUserStatisticsAsync call. |  
| functions/./functions/xbluserstatisticsgetmultipleuserstatisticsresultsize.md | Get the result size for an XblUserStatisticsGetMultipleUserStatisticsAsync call. |  
| functions/./functions/xbluserstatisticsgetsingleuserstatisticasync.md | Get a specified statistic for a specified user. |  
| functions/./functions/xbluserstatisticsgetsingleuserstatisticresult.md | Get the result for an XblUserStatisticsGetSingleUserStatisticAsync call. |  
| functions/./functions/xbluserstatisticsgetsingleuserstatisticresultsize.md | Get the result size for an XblUserStatisticsGetSingleUserStatisticsAsync call. |  
| functions/./functions/xbluserstatisticsgetsingleuserstatisticsasync.md | Get specified statistics for a single user. |  
| functions/./functions/xbluserstatisticsgetsingleuserstatisticsresult.md | Get the result for an XblUserStatisticsGetSingleUserStatisticsAsync call. |  
| functions/./functions/xbluserstatisticsgetsingleuserstatisticsresultsize.md | Get the result size for an XblUserStatisticsGetSingleUserStatisticsAsync call. |  
| functions/./functions/xbluserstatisticsremovestatisticchangedhandler.md | Unregisters an event handler for statistic change notifications. |  
| functions/./functions/xbluserstatisticsstoptrackingstatistics.md | Configures the set of stats that will be tracked real-time. Updates will no longer be received for the provided stats and users. |  
| functions/./functions/xbluserstatisticsstoptrackingusers.md | Configures the set of stats that will be tracked real-time. The API will cancel all real-time stat updates for the provided users. |  
| functions/./functions/xbluserstatisticstrackstatistics.md | Configures the set of stats that will be tracked real-time. This call will have no affect on stats that were already being tracked. |  
  
## Structures  
  
| Structure | Description |  
| --- | --- |  
| functions/./structs/xblrequestedstatistics.md | Represents the results of a user statistic query. |  
| functions/./structs/xblserviceconfigurationstatistic.md | Contains statistical information from a service configuration. |  
| functions/./structs/xblstatistic.md | Contains information about a user statistic. |  
| functions/./structs/xblstatisticchangeeventargs.md | Contains information about a change to a subscribed statistic. |  
| functions/./structs/xbluserstatisticsresult.md | Represents the results of a user statistic query. |  


