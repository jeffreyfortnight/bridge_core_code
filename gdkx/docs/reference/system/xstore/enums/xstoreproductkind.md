---
author: M-Stahl
title: "XStoreProductKind"
description: "Indicates the product type."
kindex: XStoreProductKind
ms.author: shanede
ms.topic: reference
edited: 03/13/2026
quality: good
applies-to: pc-gdk
ms.date: '08/01/2022'
permissioned-type: public
---

# XStoreProductKind  

Indicates the product type.  

## Syntax  
  
```cpp
enum class XStoreProductKind  : uint32_t  
{  
    None = 0x00,  
    Consumable = 0x01,  
    Durable = 0x02,  
    Game = 0x04,  
    Pass = 0x08,  
    UnmanagedConsumable = 0x10,  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| None | No product type. |  
| Consumable | A Store-managed consumable product (has a quantity). |  
| Durable | Durable product. |  
| Game | A base game product. |  
| Pass | A Store-managed subscription such as Xbox Game Pass. |  
| UnmanagedConsumable | A dev managed consumable product (requires fulfillment before re-purchase) |

## Remarks

**XStoreProductKind** is used as a filter for many XStore queries to acquire information about products of a certain type.
**XStoreProductKind** is also a member of the [XStoreProduct](../structs/xstoreproduct.md) struct, which describes a store product.
**XStoreProductKind** is a flag enum and its values can be combined to represent multiple types of product at once.

Add-on bundles are of type `Durable`, but Game bundles (the ones that are created at the same level as a game, are type `Game`)

`Pass` refers to a Store-managed subscription, which is created and managed through your Developer Partner Manager or Microsoft representative.
A Store-managed subscription is different than an Add-on subscription.
Add-on subscriptions are configured in Partner Center under a game's Add-ons page.

## Requirements  
  
**Header:** XStore.h (included in XGameRuntime.h)
  
**Supported platforms:** Windows, Xbox One consoles, and Xbox Series consoles  
  
## See also

[XStore](../reference\system\xstore/xstore_members.md)  
[XStoreQueryAssociatedProductsAsync](../functions/xstorequeryassociatedproductsasync.md)  
[XStoreQueryEntitledProductsAsync](../functions/xstorequeryentitledproductsasync.md)  
[XStoreQueryProductForPackageAsync](../functions/xstorequeryproductforpackageasync.md)  
[XStoreQueryProductsAsync](../functions/xstorequeryproductsasync.md)  
[XStoreProduct](../structs/xstoreproduct.md)


