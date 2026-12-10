---
author: M-Stahl
title: "Xbox dev kit setup frequently asked questions (FAQ)"
description: "Provides answers to commonly asked questions about Xbox dev kit setup."
kindex: devkit-faq
ms.author: bunmiogidan
ms.topic: article
ms.date: 12/02/2019
edited: 02/04/2020
permissioned-type: private
---

# Xbox dev kit setup frequently asked questions (FAQ)

This topic covers questions that are commonly asked by developers about Xbox One Development Kit setup.

1. **I didn't receive all the items that are supposed to be in the box. What should I do?**

    Check the [Xbox Dev forum - Microsoft Game Development Kit (GDK)](https://aka.ms/GDKDevForum) to see if there's already an announcement about this. If not, email your account manager to work out a solution for you.

1. **There are two Ethernet ports. Which one do I use for activation?**

    You need to use the 1 gigabit Ethernet (GbE) port for activation (the port with a single raised line above it, the one closest to the power cable).

1. **There are two methods for activating dev kits. Which one should I use?**

    It depends on how many dev kits you need to activate.

    The IP range method is designed to help you automatically activate a large number of dev kits. This method is useful when you're trying to activate dev kits on behalf for your team or studio. For more information, see [Activating your development kit](./activating-dev-kit.md).

    The QR code method activates one dev kit at a time. It can also be used if you don't know the IP address that your dev kit is connected to. You also need the sign-in information to your studio's Partner Center account. For more information, see [Activating your dev kit by using a QR code](./activating-dev-kit.md).

1. **I can't sign in to Partner Center. What sign-in information for Partner Center should I use during activation?**

    Check with your leads to find out which credentials or information you need to use. Dev kits received are associated to your studio's Partner Center account. Someone from your studio has access to this account.

1. **We want to limit access to our Partner Center account sign-in information. How can I get all the dev kits activated?**

    If you don't want to broadly share your studio's Partner Center sign-in access information, talk to your network administrator or asset manager. Request that they use the IP range method to automatically activate all your dev kits.

1. **What should I do if the screen shows that activation has failed and gives me the option to continue to Retail Mode?**

    * Select **Cancel**, and then turn off your dev kit.
    * Go through the activation process. For details, see [Activating your dev kit by using a QR code](./activating-dev-kit.md).

1. **When I started up my dev kit, I noticed that activation had failed. I selected to continue in Retail Mode. Is there a problem?**

    Yes. This means that the activation process has failed. Your dev kit is now in Retail Mode. You need activate your dev kit first, and then follow the instructions for [Changing your development kit from Retail Mode to Developer Mode](../settings/change-dev-kit-mode.md).

1. **Can I connect a keyboard to the dev kit and use it?**

    Yes. You can optionally attach a keyboard to the one standard USB port on the back of the console. However, the Caps Lock and Num Lock (the numeric keypad) keys aren't currently supported for USB keyboards. Titles can use USB keyboards during development, such as for shortcuts to debug and for diagnostic functionality. However, the Caps Lock and Num Lock keys aren't supported for exclusive applications in current releases. With USB keyboards, Caps Lock and Num Lock can't be set physically or programmatically.

1. **What displays can I use with the dev kit?**

    Xbox One consoles are designed for the 1080p output format. More specifically, 1920 &#215; 1080p 60 Hz progressive timing (148.5 MHz VIC=16), 24 bpp YCbCr color, and stereo and audio are enabled at startup. This video mode is the one most commonly supported by TVs that advertise 1080p support. HDCP isn't enabled. We strongly recommend that you use an HDMI cable and not an HDMI-to-DVI cable or converter.

    If you want to test your title running in 4K and/or HDR, you need a monitor or TV that supports it.

1. **How do I convert my dev kit from Retail Mode to Developer Mode?**

    Follow the instructions at [Changing your development kit from Retail Mode to Developer Mode](../settings/change-dev-kit-mode.md).

1. **During activation, it says that my dev kit is already activated. When I turn on my dev kit, it shows the retail home page. What does this mean?**

    Your dev kit must periodically renew the activation certificate. This process usually happens automatically. However, if your dev kit is kept offline, you might run into this scenario. In this case, you need to connect your dev kit to the internet and restart the dev kit. Follow the directions for [Changing your development kit from Retail Mode to Developer Mode](../settings/change-dev-kit-mode.md).

    If you can't change into Developer Mode, it's possible that the dev kit isn't properly activated. You can contact your asset manager, or try [Activating your dev kit by using a QR code](./activating-dev-kit.md).

    If you are still having difficulties, drop us a message on the [Xbox Dev forum - Microsoft Game Development Kit (GDK)](https://aka.ms/GDKDevForum).

1. **I'm able to activate the dev kit. I have other questions about configuration and other steps beyond it. What should I do?**

    Go to [Xbox game development](/gaming/xbox/) to get links to resources that can help you after dev kit activation.

    Also, you can browse questions and answers posted by other developers on the [Microsoft Game Development Kit (GDK)](https://aka.ms/GDKDevForum) tab on the [Xbox Dev forum](https://forums.xboxlive.com). This forum is a place for you to post your questions. You can rely on the Xbox team and our developer community to help you out.

1. **The issue that I'm experiencing isn't listed here. What should I do?**

    Use the resources in the previous answer. Check the [Xbox Dev forum - Microsoft Game Development Kit (GDK)](https://aka.ms/GDKDevForum) for the latest announcements about current issues and workarounds.

1. **What happens if I'm still unable to activate my dev kit after following all the instructions here?**

    Contact your account manager, and provide them with the serial number on your dev kit.

1. **I can't access the Xbox Dev forum or any other secured sites. How do I get access?**

    Check that your studio has permissions set up for you. Contact your account manager to make sure that access has been properly set up.

