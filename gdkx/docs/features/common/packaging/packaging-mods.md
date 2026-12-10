---
title: "Mods support for PC GDK titles"
description: "Describes how mods are supported for PC GDK titles."
kindex: Mods
author: M-Stahl
ms.topic: article
edited: 05/04/2022
ms.date: '08/01/2022'
permissioned-type: public
---

# Mods support for PC GDK titles

Starting with the March 2022 Microsoft Game Development Kit (GDK) and [Gaming Runtime Services (GRTS)](../../../gdk-dev/intro/gaming-runtime-glossary.md) releases, modification of game resources is now enabled by default and no longer requires any configuration steps to enable directly. This change is aimed to reduce the steps involved and confusion around modding for PC Microsoft Game Development Kit (GDK) titles. After your title is installed, your game files will now live in a subfolder under the `[drive]:\XboxGames` folder and all game resources, outside of the game executable, will be fully modifiable.

## DRM Recommendations

We strongly recommend that you use the [XStoreQueryGameLicenseAsync](../../../reference/system/xstore/functions/xstorequerygamelicenseasync.md) API to verify ownership of the title as described in the [basic DRM and license checks](../../../store/commerce/pc-specific-considerations/xstore-basic-drm-and-license-checks.md) page.

## Reference API documentation

- [XStore (API contents)](../../../reference/system/xstore/xstore_members.md)
  - Functions
    - [XStoreQueryGameLicenseAsync](../../../reference/system/xstore/functions/xstorequerygamelicenseasync.md)
