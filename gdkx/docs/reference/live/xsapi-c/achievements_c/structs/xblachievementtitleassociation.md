---
author: joannaleecy
title: "XblAchievementTitleAssociation"
description: "Represents the association between a title and achievements."
kindex: XblAchievementTitleAssociation
ms.topic: reference
edited: 00/00/0000
quality: good
applies-to: pc-gdk
ms.date: '08/01/2022'
permissioned-type: public
---

# XblAchievementTitleAssociation  

Represents the association between a title and achievements.  

## Syntax  
  
```cpp
typedef struct XblAchievementTitleAssociation {  
    const char* name;  
    uint32_t titleId;  
} XblAchievementTitleAssociation  
```
  
### Members  
  
*name*  
Type: const char*  
  
The UTF-8 encoded localized name of the title.
  
*titleId*  
Type: uint32_t  
  
The title ID.
  
## Member of
  
[XblAchievement](../reference\live\xsapi-c\achievements_manager_c\functions/xblachievementsmanagerresultgetachievements.md)
  
## Requirements  
  
**Header:** achievements_c.h
  
## See also  
[achievements_c](../reference\live\xsapi-c\achievements_c/achievements_c_members.md)  
  
  



