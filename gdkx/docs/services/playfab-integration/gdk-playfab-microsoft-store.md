---
author: joannaleecy
title: "Microsoft Store in-app purchase set up"
description: "Describes how to use PlayFab for in-app purchase items."
kindex: PlayFab, GDK, store, in-app purchase, Xbox services
ms.topic: article
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# Microsoft Store in-app purchase set up

This topic provides an overview of steps to set up Microsoft Store in-app purchase for GDK titles using PlayFab economy. 

Using PlayFab, you can have a single management portal to balance your in-game economy. It gives you the ability to manage both virtual and in-app purchase items that players can buy through platforms like Apple Store, Google Play Store, PayPal, and Microsoft Store. 

To view the full list of supported platforms, sign in to your [PlayFab developer account](https://developer.playfab.com/). Go to your title and then select __Build__>__Add-ons__. 

## In-app purchase flow via the Microsoft Store

PlayFab in-app purchase works using the _entitlement method_ (explained below). This requires your players to be signed into their Xbox account before they're able to buy in-app items.

Your game will first complete the Microsoft Store transaction on the device, then notifies PlayFab that a purchase has been made. 

In terms of development, this means that you'll need to provide a way for players to sign in to their Xbox accounts in your GDK title. 

To learn more, see [Xbox/PlayFab user accounts and sign in concepts](./gdk-playfab-player-sign-in-concepts.md).

### Entitlement method

PlayFab retrieves the player's entitlement record from the Microsoft Store by using [ConsumeMicrosoftStoreEntitlements](/rest/api/playfab/client/platform-specific-methods/consume-microsoft-store-entitlements) and passing the Xbox token provided upon sign in. Then it syncs records for player's inventory; granting any new items.

## Set up your game in Partner Center

**Prerequisites**
* Developer in the [Xbox Creators program](https://www.xbox.com/developers/creators-program) or Managed Partners
* Publisher identity information for Microsoft Partner Center account set up. Get this information from your Microsoft representative.
* Game concept approval to start using Xbox services. Email your Microsoft representative in order to start the process.

### Create a Partner Center account for your studio

* Go to [Microsoft Partner Center](https://partner.microsoft.com/) and create an account for your studio. Make sure that your account's Publisher ID has the same GUID as your Xbox business partner information. It is in the format aaaaaaaa-bbbb-cccc-dddd-eeeeeeeeeeee.
* Once you have a studio account, sign in to Partner Center. Under __Windows & Xbox__, select __Create a new game__
* Go to __Game setup__ > __Xbox services__, select __Use full Xbox services feature set (requires concept approval)__ or __Use Xbox Creators Program__. This enables your title to use Xbox services.

### How to verify your account's Publisher ID

* Select the settings icon > __Account settings__
* On the left pane, select __Organization profile__> __Legal__ to display the developer account information.

### Create items in Partner Center

**Note:** PlayFab's Microsoft Store add-on currently does not support store-managed consumables in Partner Center. You can only create developer-managed consumables.

* Sign in to [Microsoft Partner Center](https://partner.microsoft.com/)
* Go to your title and select __Add-ons__ from the left pane
* Select __Create a new...__ and then the item that you want. For more configuration instructions, see [Setting up the in-app purchase in the Microsoft Store](/windows/uwp/publish/add-on-submissions)
* Input a unique __Product ID__. Take note this value as it's used as an identifier in the syncing process. 

**Simple example**
* Select __Create a new Consumable (Developer-managed)__ to create an item
* For __Product ID__, input __MyItem_001__ 

Next, you have to create a matching item in the PlayFab portal to complete configuration.

### Create matching item in PlayFab portal

* Sign in to your PlayFab account
* The Microsoft Store add-on is enabled by default in your PlayFab account. This means you can just start using it.
* Go to your PlayFab title, select __Engage__ > __Economy__.
* Select __New catalog__ and give it a name. You can skip this step if you already have one.
* Create a matching item in PlayFab portal. In the __Item ID__ field, input the matching item's __Product ID__ (in Partner Center). The IDs must be the same in both Partner Center and PlayFab.

In example above, you would have created a __Consumable (Developer-managed)__ in Partner Center with __MyItem_001__ as the __Product ID__. To create a matching item, follow the steps below in PlayFab portal.

* Select __Engage__ > __Economy__> __New item__ to start configuring the item
* For __Properties__ > __Item ID__, input __MyItem_001__.
* Under __Consumable__, select __Consumable__
* Select __Save item__

**Important:** For GDK titles, use PlayFab's Microsoft Store add-on and [ConsumeMicrosoftStoreEntitlements](/rest/api/playfab/client/platform-specific-methods/consume-microsoft-store-entitlements) API. For XDK titles, use Xbox add-on and [ConsumeXboxEntitlements](/rest/api/playfab/client/platform-specific-methods/consume-xbox-entitlements) API. Universal Windows Platform add-on is now deprecated. Use GDK for Windows and Xbox console titles.

## PlayFab and Partner Center terminology

Corresponding matching terms in both systems.

| Term/description | Displayed text in PlayFab developer portal | Displayed text in Partner Center/Microsoft Store |
|--------------------------------|---------|------------|
| Unique identifier for the item | Item ID | Product ID |
| Consumable                     | Consumable | Consumable (Developer-managed) |
| Durable                        | Durable    | Durable or Durable with packages |
| Virtual in-game store          | Store      | N/A     |

## Catalogs and Stores

In PlayFab, you can define multiple Catalogs per game title. 

Within a Catalog, items are either Consumables or Durables. You can also create Stores. Stores are effectively groups of Consumables or Durables defined by you.

For Microsoft Store entitlement to work properly, make sure that there is only a single match for the __Item ID__ in PlayFab and the __Product ID__ in the Microsoft Store across all Catalog versions in PlayFab. 

This means that if the same identifier for PlayFab's __Item ID__ is used in a different Catalog, it would cause an error. You must have only 1 matching item set only in PlayFab and the Microsoft Store. 

### Example 1: Incorrect set up for multiple catalogs

Three items are using the same ID, __MyItem_001__, across different PlayFab Catalogs.

#### PlayFab configuration

| Catalog version | Item ID | Item type |
|-----------------|---------|-----------|
| MyCatalog_001   | MyItem_001 | Consumable |
| MyCatalog_001   | MyItem_002 | Durable    |
| MyCatalog_002   | MyItem_001 | Consumable |
| MyCatalog_003   | MyItem_001 | Durable |

#### Microsoft Store/Partner Center configuration

| Product ID | Item type |
|------------|-----------|
| MyItem_001 | Consumable |
| MyItem_002 | Durable |

### Example 2: Proper set up for multiple Catalogs and Stores

Use unique Item IDs across the different PlayFab Catalogs. Stores can have different combinations of items.

#### PlayFab configuration

**Item definition across all the Catalogs**

| Catalog version | Item ID | Item type |
|-----------------|---------|-----------|
| MyCatalog_001   | MyItem_001 | Consumable |
| MyCatalog_001   | MyItem_002 | Durable    |
| MyCatalog_002   | MyItem_003 | Consumable |
| MyCatalog_003   | MyItem_004 | Durable |

**Store configuration for MyCatalog_001**

| Catalog version | Store ID   | Item ID    |
|-----------------|------------|------------|
| MyCatalog_001   | MyStore_001| MyItem_001 |
| MyCatalog_001   | MyStore_001| MyItem_002 |
| MyCatalog_001   | MyStore_002| MyItem_001 |
| MyCatalog_001   | MyStore_003| MyItem_002 |
| MyCatalog_001   | MyStore_003| MyItem_003 |
| MyCatalog_001   | MyStore_003| MyItem_004 |

#### Microsoft Store/Partner Center configuration

| Product ID | Item type |
|------------|-----------|
| MyItem_001 | Consumable |
| MyItem_002 | Durable |
| MyItem_003 | Consumable |
| MyItem_004 | Durable |

## See also

* [Authentication for GDK PlayFab titles](./gdk-playfab-player-sign-in-concepts.md)
* [ConsumeMicrosoftStoreEntitlements](/rest/api/playfab/client/platform-specific-methods/consume-microsoft-store-entitlements)


