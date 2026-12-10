---
author: jergup
title: "Activate a retail console as a dev kit"
description: "How managed partners can convert a retail XBOX console into a limited-functionality dev kit to build, debug, and test games."
kindex:
- Activate a retail console as a dev kit
- Retail console to dev kit conversion
- XBOX Dev Mode
- XBOX services, activate retail console
ms.author: jgup
ms.topic: how-to
edited: 08/25/2026
ms.date: '08/25/2026'
permissioned-type: private
---

# Activate a retail console as a dev kit

As a partner who has signed the **Hardware Addendum to the Microsoft Game Development Kit License Agreement**, you can convert a retail XBOX console into a limited-functionality development kit, enabling you to build, debug, and test your pre-release games on retail XBOX consoles without requiring dedicated dev kit hardware.

To use this option, you will use your own retail XBOX consoles you have purchased through your own local or regional retail channels. A converted retail console doesn't include the specialized capabilities of a dedicated dev kit. For details, see [Limitations](#limitations).

> [!IMPORTANT]
> Only run the **XBOX Dev Mode** app on retail consoles that you intend to convert. Don't run it on XBOX development hardware acquired through a managed program, because doing so can introduce errors and delays while developing your game.

## Before you begin

Before you convert a retail console, make sure that you have the following:

- Membership in the [ID@XBOX](https://xbox.com/id) program.
- A registered Microsoft Partner Center account, along with the Microsoft account (MSA) that's associated with it. If your Partner Center account isn't fully registered, activation won't succeed.
- A retail XBOX console that you purchased and want to convert.

## Convert a retail console to a dev kit

1. Connect the retail console to your network by using a wired Ethernet connection. Wireless (Wi-Fi) connections don't work with the GDK tooling, so a wired connection is required before you begin.

1. On the retail console, open the **Store** and search for the **XBOX Dev Mode** application, which is published by **Microsoft Corporation**.

1. Install the **XBOX Dev Mode** application, and then launch it. The application guides you through the setup process. 

1. When prompted, go to [https://aka.ms/activatexbox](https://aka.ms/activatexbox) on a separate device.

1. Sign in to Microsoft Partner Center with the Microsoft account (MSA) that's associated with your Partner Center account. You're automatically redirected to the **Account Settings | Manage XBOX devices** page.
   - If you aren't redirected automatically, go to the **Apps & Games** workspace, and then select **XBOX development consoles**.

1. Select the **+** in the upper-right corner, and then select **Enter activation code**.

1. Enter the activation code, and then submit it. You can activate at most four devices by using this approach.

1. When prompted, choose **Switch and Reboot**.

1. Wait for the console to reboot. The reboot can take a few minutes, so be patient. When it finishes, the console starts in **Dev Home** and you can begin development.

## Limitations

Converting a retail console to a dev kit provides a more limited dev kit experience. While the kit should be sufficient for many development scenarios, be aware of the following limitations:

- **Wired network required.** Wireless (Wi-Fi) network connections don't work with any of the GDK tooling. You must connect your retail dev kit by using a wired Ethernet connection.
- **Device count.** You can convert at most four retail devices to dev kits at any one time. Manage your devices in Partner Center, where you can decommission a console to return it to retail and free up an activation.
- **No extra tooling memory.** There's no additional memory reserved for tools. If your game uses a significant amount of the available memory, this can affect tools such as PIX.
- **PIX GPU captures.** PIX GPU captures will not work correctly on retail dev kits. Do not try taking PIX GPU captures on a retail dev kit.
- **No console modes.** Console modes will not work correctly on retail dev kits. For example, you can't emulate an XBOX Series S console by using a converted XBOX Series X retail device. Do not attempt to change console mode on retail dev kits. Attempting to enable a console mode can leave the console in a bad state that is difficult to recover from.

If you find yourself needing these capabilities, you may contact XBOX to acquire an XBOX Development Kit.

## Troubleshooting

### I'm unable to access the Manage XBOX devices page to activate my console
If you're unable to access **Account Settings | Manage XBOX devices** in Partner Center:
 - Confirm that you're signed in with an MSA associated with your Partner Center account. This might be the MSA you used to register as an XBOX partner, which is typically the owner of your Partner Center account, or an account provided by your studio's Microsoft Entra ID administrator.
 - Confirm that your user account has permission to manage dev kits in Partner Center. **Read/write** permission for **XBOX devices**, or the **Manager** role, is required to activate a console for development. For more information, see [Overview of roles and custom permissions for account users](/windows/apps/publish/partner-center/overview-of-roles-and-permissions-for-account-users).
Â 
### I've activated my console for development, but I can't connect to it using XBOX development tools
If you're unable to connect to your converted console:
 - Confirm that your development PC and converted console are on the same network and connected using wired Ethernet.
 - Confirm that your converted console is in **Developer mode** and has the correct **Certificate type**.
   1. On your console, open **Developer Settings**.
   2. Confirm that **Developer mode** is enabled.
   3. Confirm that **Certificate type** is **ERA Devkit**.
Â 
If your console has a **UWA Devkit** certificate, you won't be able to connect to it using XBOX development tools or use it for game development with the GDK. This can occur if the console was activated for development before your Partner Center account had the required permissions for XBOX development hardware. Deactivate and then reactivate Developer mode on your console to refresh its certificate. If the console still doesn't acquire an **ERA Devkit** certificate, contact your XBOX team for support.

## See also
 - [XBOX Manager](../tools\tools-console\xbom/xbom.md)


