---
author: elroyc
title: "ManifestUrl Element (MicrosoftGame.config)"
description: "MicrosoftGame.config Reference for ManifestUrl Element."
kindex: ManifestUrl
ms.author: elroyc
ms.topic: reference
edited: 07/22/2026
ms.date: '07/22/2026'
permissioned-type: public
---

# MicrosoftGame.config Element - ManifestUrl

Specifies the URL of the JSON manifest that identifies the current publisher-hosted content package for this base game.

## Parent
This element's parent is the [PublisherContent](./microsoftgameconfig-element-publishercontentbaseproduct.md) element.

## Requirement
This element is required whenever a [PublisherContent](./microsoftgameconfig-element-publishercontentbaseproduct.md) element is declared.

## Platform
This element pertains to PC and Console.

## Behavior
* No attributes.
* No default value.
* Allowed value is a HTTPS URL that returns a JSON document which contains a `url` field pointing to the Publisher Content package on your CDN.

## Remarks

## See Also
[MicrosoftGame.config Reference - Table of Contents](gc-microsoftgameconfig-toc.md)  
[PublisherContent Element (MicrosoftGame.config)](./microsoftgameconfig-element-publishercontentbaseproduct.md)  


