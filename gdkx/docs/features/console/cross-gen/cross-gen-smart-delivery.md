---
author: M-Stahl
title: "Smart Delivery"
description: "Describes Smart Delivery-cross-generation title development for Xbox One family consoles and Xbox Series consoles."
kindex:
- Smart Delivery
- Cross-gen Smart Delivery
ms.author: bunmiogidan
ms.topic: article
edited: 11/06/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Smart Delivery

Use this topic to understand how to package your title by using Smart Delivery configurations. Smart Delivery is a user-facing feature that allows them to purchase a game once and receive the "best" version that's available on Xbox One family consoles and Xbox Series consoles. Smart Delivery doesn't require the user to take additional action or spend additional money. 

A Smart Delivery game is configured as a base game product that contains both an Xbox One base package and an Xbox Series X&#124;S base package. The Xbox One package can be built on the GDK (Microsoft Game Development Kit) or Xbox One ERA (Xbox One Software Development Kit). We recommend that you use the Microsoft Game Development Kit (GDK), if possible, as it is newer and has more features than the XDK.

For access to Smart Delivery configuring and publishing documentation, contact your Microsoft representative.

## Enable Smart Delivery for new games

You can support a new game that hasn't shipped on Xbox One family consoles and Xbox Series consoles by using Smart Delivery. Building a Smart Delivery title is like building a single generation title. To build a Smart Delivery title, create an Xbox One base package and an Xbox Series X&#124;S base package. For more information, see [Getting started packaging for Xbox consoles](../../common/packaging/overviews/packaging-getting-started-for-console.md).

The GDK is required for Xbox Series X&#124;S. We recommend that you use the GDK to build for Xbox One as well. For more information, see [Developing a new title with the GDK](../../../gdk-dev/get-started/overviews/developing-new-titles-on-gamecore.md).

### Best practices
Use [Intelligent Delivery](../../common/packaging/overviews/intelligentdelivery.md) to define which portions of your title's content can be selectively installed based on console generation, language, or custom tags such as game modes and maps. This reduces the size of game downloads and installations, and it saves users' time and storage space so that they can get into the game as quickly as possible.

For more information about targeting portions of your title for specific console generations, see [Intelligent Delivery: devices specifiers](../../common/packaging/intelligentdelivery-device.md).

For more information about building test discs for Smart Delivery scenarios, see [Creating cross-generation test discs](../../common/packaging/creating-cross-gen-test-discs.md).
 
 
 
## Enable Smart Delivery for released Xbox One games

You can support an existing Xbox One game that's already been released by using Smart Delivery. Enabling Smart Delivery on an existing Xbox One game requires adding an Xbox Series X&#124;S package onto the existing game product. Users can then see the game as one purchasable title. After purchase, the Xbox console can intuitively download and install the appropriate content to the user's device.

> [!NOTE]
> Smart Delivery can't be used for a released Xbox One title under the following conditions.
> * An Xbox Series X&#124;S version of the game has already been released.
> * A cross-generation bundle has already been released that contains Xbox One and Xbox Series X&#124;S versions of the game.

Xbox One games that are currently only playable on Xbox Series X&#124;S due to backward compatibility are eligible for Smart Delivery support. The GDK Game OS is required for Xbox Series X&#124;S. We recommend enabling Smart Delivery for Xbox One titles that are built by using ERA and then porting the ERA to the GDK. 

For more information, see [Microsoft Game Development Kit porting guide for Xbox One](../../../gdk-dev/console-dev/porting/era/porting-guide-for-existing-ERA.md).
 
 
 
## Create discs for Smart Delivery games

Smart Delivery supports publishing discs for your title for single and [dual SKU-cross-generation](./cross-gen-dual-sku.md) compatibility. 

### Best practices

Use the following best practices to properly package an Xbox One and an Xbox Series X&#124;S title that are both available. 

 * Include both packages on the disc. This provides the best possible experience for users to install and play offline on either console generation.
 * Specify a subset of each package that you want to include on the disc to reduce network installations. Consider which parts of your game are most critical to getting users into your game as quickly as possible. Determine which parts can be downloaded later or in the background. For more information, see [Intelligent Delivery introduction](../../common/packaging/overviews/intelligentdelivery.md).
 * Don't create separate Xbox One and Xbox Series X&#124;S discs for the same Amaray case. Instead, use the [multi-disc](../../common/packaging/packaging-multi-disc.md) solution to include additional downloadable content (DLC) discs while gating access to both games through one licensed disc. This constrains the user to a single license even when they're physically purchasing a game bundle. For more information, see [Make package (makepkg.exe)](../../common/packaging/deployment/makepkg.md).

If your title only exists on Xbox One, include the Xbox One package on the disc. When staggering the game's release (publishing the title on Xbox One first, and then publishing the Xbox Series X&#124;S binary later), you can create discs that only include the Xbox One package in support of the initial game release. Later, when the Xbox Series X&#124;S package is released, users can download, install, and play the optimized game on the Xbox Series X&#124;S console by using the same disc.

> [!NOTE]
> Smart Delivery game discs that only contain Xbox Series X&#124;S content isn't a supported scenario. If a disc contains only Xbox Series X&#124;S content, it's treated as an Xbox Series X&#124;S-exclusive title.

### Validation

As part of the end-to-end validation of your Smart Delivery title, it's important to validate the disc experience that users will encounter. For more information about how to create Smart Delivery test discs, see [Creating cross-generation test discs](creating-cross-gen-test-discs.md#ID5RX). 
 
 
 
## See also 

[Cross-generation gaming overview](cross-gen-overview.md) 

[Upgrading your Xbox One Software Development Kit title on Xbox Series X&#124;S devices](../../../gdk-dev/console-dev/overviews/upgrading-xbox-one-xdk-titles-on-scarlett.md)

