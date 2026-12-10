---
author: M-Stahl
title: "Dual SKU cross-generation games"
description: "Describes dual SKU cross-generation title development for Xbox One family consoles and Xbox Series consoles."
kindex:
- Cross-Gen Dual SKU
- dual sku
ms.author: bunmiogidan
ms.topic: article
edited: 11/05/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Dual SKU cross-generation games

Use this topic to understand how cross-generation games are developed as separate products. With dual SKU, cross-generation games are sold (or otherwise made available) as separate products. These products individually target the Xbox One family of consoles and the Xbox Series consoles. Users acquire and play each natively on their respective device family.



A dual SKU cross-generation game consists of at least one Xbox One targeted package and at least one Xbox Series X&#124;S targeted package. The Xbox One package can be built either on the GDK (Microsoft Game Development Kit) or as an ERA game based on the older XDK (Xbox One Software Development Kit). We recommend that you use the GDK, if possible, as it is newer and has more features than the XDK.



For more information about the GDK, see [What is the Microsoft Game Development Kit?](../../../gdk-dev/intro/introduction.md) and [Developing a new title with the GDK](../../../gdk-dev/get-started/overviews/developing-new-titles-on-gamecore.md).

For more information about upgrading an existing ERA title to the GDK, see [Microsoft Game Development Kit porting guide for Xbox One](../../../gdk-dev/console-dev/porting/era/porting-guide-for-existing-ERA.md).  

For access to configure and publish documentation for cross-generation gaming, contact your Microsoft representative.

## Enable cross-generation Xbox services functionality

Because dual SKU cross-generation games are separate game products, by default they have separate Xbox services configurations. However, some publishers, who choose to sell each generation's title separately, take the user-friendly steps to keep their user base unified and retain a user's progress across the console generation boundaries.

It's possible for an eligible Xbox One game product and an eligible Xbox Series X&#124;S game product to share a single Xbox services configuration. This results in one Xbox services configuration that's used by two separate games that share the following features.

 * Title ID
 * Official club
 * Achievements
 * Leaderboards
 * Multiplayer
 * Presence

> [!NOTE]
> Although cross-generation multiplayer is shared by default, dual SKU games that enable Xbox services configuration sharing aren't required to support cross-generation multiplayer. However, we recommend instituting cross-generation multiplayer where possible.

Xbox services configuration sharing is enabled at the time of product creation. It's not possible to *merge* Xbox services configurations for multiple products. The following support scenarios highlight how to configure your titles for release.

 * If you have a released Xbox One game, you need to create and enable a *new* Xbox Series X&#124;S product to share the existing Xbox services configuration.
 * If you have a released Xbox Series X&#124;S game, you need to create and enable a *new* Xbox One product to share the existing Xbox services configuration.
 * If you're creating a *new* Xbox One product and a *new* Xbox Series X&#124;S product, both products will share the same Xbox services configurations.

For more information about how to enable Xbox services configuration sharing for your eligible products, contact your Microsoft representative. Xbox services configuration sharing isn't supported for Windows PC titles at this time.
 
 
 
## Backward compatibility of the Xbox One SKU

To develop dual SKU cross-generation games, you need to consider the backward compatibility of the Xbox One SKU when it's played on Xbox Series consoles.

For more information about backward compatibility of Xbox One titles on Xbox Series X&#124;S, see [Backcompat only titles](./cross-gen-backcompat-only.md).

## Create discs for cross-generation bundles
A dual SKU cross-generation game can be packaged as a cross-generation bundle that includes the separate Xbox One and Xbox Series X&#124;S editions in a single purchase. These bundles are sold digitally and on retail discs.

### Best practices

Use the following best practices to properly package your cross-generation bundle to relieve marketplace confusion and user stress. 

* Specify a subset of each package that you want to include on the disc to reduce network installations. Consider which parts of your game are most critical to getting users into your game as quickly as possible. Determine which parts can be downloaded later or in the background. For more information, see [Intelligent Delivery introduction](../../common/packaging/overviews/intelligentdelivery.md).
* Create a [multi-disc](../../common/packaging/packaging-multi-disc.md) package to maximize the amount of content that's available to install directly from disc to minimize network installations.
* Don't create separate Xbox One and Xbox Series X&#124;S discs for the same Amaray case. Instead, use the [multi-disc](../../common/packaging/packaging-multi-disc.md) solution to include additional downloadable content (DLC) discs while gating access to both games through one licensed disc. This constrains the user to a single license even when they're physically purchasing a game bundle. For more information, see [Make package (makepkg.exe)](../../common/packaging/deployment/makepkg.md).
* Don't include stub packages on a disc. This is a violation of XR-003: Title Quality for Submission. If your Xbox One and Xbox Series X&#124;S binaries aren't ready for submission at the time that you want to manufacture discs, you can create a physical bundle retail SKU that contains a generation-specific game disc and a digital code. The user can redeem the code online to access the other generation-specific edition when it becomes available. 

  > [!NOTE] 
  > This grants the user a physical disc license to one edition and a digital license to the other edition.  

### Validation

Prior to manufacturing discs for your cross-generation bundle, validate that your content is appropriately available. 
For more information about building test discs for dual SKU scenarios, see [Creating cross-generation test discs](creating-cross-gen-test-discs.md#ID4Q3R).
 
 
 
## See also 

[Cross-generation gaming overview](cross-gen-overview.md) 

[Upgrading your Xbox One Software Development Kit title on Xbox Series X&#124;S devices](../../../gdk-dev/console-dev/overviews/upgrading-xbox-one-xdk-titles-on-scarlett.md)

