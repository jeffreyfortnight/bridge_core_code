---
author: M-Stahl
title: "Activating your development kit"
description: "Before your dev kit can be used for development, you must let Xbox services know that the kit was received by the party who ordered it."
kindex:
- Provisioning your development kit
- Activating your development kit
- Xbox services, Activating your development kit
- Xbox services, activation scenarios
- Xbox services, dev kit
ms.author: cpick
ms.topic: article
edited: 02/04/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Activating your development kit
   
 
<a id="ID4EIB"></a>

When you purchase a dev kit, it's enabled as a dev kit-capable device through the [Entertainment Developer Store](https://gamedevstore.partners.extranet.microsoft.com/) (EDS). After you complete the order, the entitlement will be automatically associated with your publisher account on the Dev Center website. When the dev kit arrives, you must let Xbox services know that it was received by the party who ordered it.

> [!NOTE]
> Usually, the following procedure is performed only by the asset manager of your department and is performed before the first time a new dev kit is turned on. If you're receiving a dev kit from your asset manager and this process has already been completed, you can go directly to the next topic: [Hardware items included with your development kit](../xbox-one-devkit/whats-in-the-box.md).

  
<a id="ID4ETB"></a>

  
Dev kits may be activated by specifying an approved IP range. Xbox services will attempt to authenticate any dev kit connecting within that range and, if successful, will activate that dev kit. IP ranges are managed in [Partner Center](https://partner.microsoft.com/dashboard/home)

To go to the [Manage Xbox devices](https://partner.microsoft.com/xboxconfig/devices/index) page

1. Select **Apps and Games** from the home page.<br/>
    ![Apps and Games ](appsandgames.jpg)
1. Select **Xbox development consoles** from the left hand navigation <br/>
    ![Xbox Development Consoles](home_xbox_development_consoles.png)
1. Select the actions **+** sign and then **Manage IP Ranges**
    ![Manage IP Ranges Screenshot](actions.jpg)
1. Enter the IPv4 or IPv6 IP ranges that contain the development console, which needs an entitlement, as well as a description of the IP range.
1. Select **Create new IP range** as shown in the following screenshot.<br/>
    ![Create new IP Range for Dev Kit screenshot](create_new_ip_range_screenshot.png)

    > [!NOTE] 
    > The IP range shouldn't overlap with a previously configured IP range. 

  
> [!NOTE]
> If a dev kit was already turned on before the activation process was completed, restart the dev kit. After restarting, the dev kit is ready for testing and development.  
 
<a id="ID4EKCAC"></a>

   
If your dev kit is in Retail Mode and you need to change it back to Developer mode, ensure that it was activated by following the previous steps and see [Changing from Retail Mode to Developer Mode](../settings/change-dev-kit-mode.md).   
  
## Alternate activation scenarios

If you don't have a dedicated asset manager, you might need to activate your dev kit individually. You can do this by scanning the QR code on your dev kit. For more information, see [Activating your dev kit by using a QR code](./activating-dev-kit.md).

