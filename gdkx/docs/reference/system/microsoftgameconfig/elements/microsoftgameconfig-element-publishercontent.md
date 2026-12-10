---
author: elroyc
title: "PublisherContent Element (MicrosoftGame.config)"
description: "MicrosoftGame.config Reference for PublisherContent Element."
kindex: PublisherContent
ms.author: elroyc
ms.topic: reference
edited: 07/22/2026
ms.date: '07/22/2026'
permissioned-type: public
---

# MicrosoftGame.config Element - PublisherContent

Declares that this base game supports a publisher-hosted content package. When present, the platform reads the JSON manifest at the URL you specify in the child [ManifestUrl](./microsoftgameconfig-element-manifesturl.md) element and installs the publisher-hosted content package alongside the base game. For more information, see [Publisher Content packages](../features\common\packaging/packaging-publisher-content.md).

## Parent
This element's parent is the Game element.

## Requirement
This element is optional. Include it only when your base game ships a publisher-hosted content package.

## Platform
This element pertains to PC and Console.

## Behavior
* No attributes.
* No default value.
* Requires a single child [ManifestUrl](./microsoftgameconfig-element-manifesturl.md) element.

## See Also
[MicrosoftGame.config Reference - Table of Contents](gc-microsoftgameconfig-toc.md)  
[ManifestUrl Element (MicrosoftGame.config)](./microsoftgameconfig-element-manifesturl.md)  



