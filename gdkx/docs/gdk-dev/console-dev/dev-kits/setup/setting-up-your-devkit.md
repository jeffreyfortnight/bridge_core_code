---
author: M-Stahl
title: "Xbox Series X Dev Kit setup overview"
description: "Describes the steps that are required to set up your Xbox Series X Dev Kit."
kindex:
- Setting up your Xbox Series X Dev Kit
- OOBE, Xbox Series X Dev Kit Setup
- Xbox services, OOBE
- Xbox services, Xbox Series X Dev Kit setup overview
- Xbox services, set up Xbox Series X Dev Kit
ms.author: bunmiogidan
ms.topic: article
edited: 02/06/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Setting up your Xbox Series X Dev Kit  

Before anyone can use a dev kit, it must be activated in Partner Center. This is typically done by the asset manager of a studio, but it can also be done individually. If you're an asset manager who needs to activate multiple dev kits, or if you're a developer who needs to activate your own dev kit, follow the steps for [Activating your dev kit](./provisioning-role.md).

If you have a dev kit and you're not sure if it has been activated, see [How do I know if my dev kit is activated?](provisioning-role.md#how-do-i-know-if-my-dev-kit-is-activated)

You can also see commonly asked questions at [Frequently asked questions (FAQ)](./devkit-faq.md).

## Quickstart to set up the Xbox Series X Dev Kit

If your dev kit has been properly activated, you can follow these instructions for setting up your Xbox Series X Dev Kit and get started building Microsoft Game Development Kit (GDK) games.

- [Setting up your Xbox Series X Dev Kit](#setting-up-your-xbox-series-x-dev-kit)
  - [Quickstart to set up the Xbox Series X Dev Kit](#quickstart-to-set-up-the-xbox-series-x-dev-kit)
    - [Step 1. Make sure you have all the hardware](#step-1-make-sure-you-have-all-the-hardware)
    - [Step 2. Connect the Xbox Series X Dev Kit hardware](#step-2-connect-the-xbox-series-x-dev-kit-hardware)
    - [Step 3. Turn on the dev kit and start in developer mode](#step-3-turn-on-the-dev-kit-and-start-in-developer-mode)
    - [Step 4. Set up your development PC for Xbox development](#step-4-set-up-your-development-pc-for-xbox-development)
  - [Troubleshooting](#troubleshooting)

These instruction apply to the Xbox Series X Dev Kit. If you need to set up an Xbox One dev kit, see [Setting up your Xbox One Development Kit](../xbox-one-devkit/xbox-one-devkit-toc.md).

<a id="step-1"></a>
### Step 1. Make sure you have all the hardware

First, make sure that your Xbox Series X Dev Kit contains everything it's supposed to. For a list of what is included, see the [Xbox Development and Test Kit Overview](../gdk-dev\console-dev\dev-kits/devkit-contents.md) topic.
  
You also need some additional hardware that isn't included with the dev kit.

* A monitor or TV that supports a resolution of 1080p or 4K and is equipped with HDMI input for video and audio.  
* A gigabit Ethernet (GbE) switch or, optionally, a 10 GbE switch and 10 GbE PC network interface card (NIC) to make use of the 10 GbE support on the dev kit.  
* A Windows-based development system (for specifications, see [Development PC hardware and software requirements for developing Xbox titles](../../../get-started/overviews/set-up-dev-pc.md)).  
* Optionally, a standard USB keyboard. Mouse input isn't supported.

<a id="step-2"></a>
### Step 2. Connect the Xbox Series X Dev Kit hardware

Connect peripheral devices to the Xbox Series X Dev Kit by using the following steps and as shown in the following connection diagram.  
> [!NOTE]
> The Xbox Series X Dev Kit does not include S/PDIF input as indicated in the image below.  

![Dev kit connection diagram](devkit-connections.png)

1. Connect a display device that's capable of 1080p or 4K resolution to the HDMI OUT port.  
1. Connect a standard Ethernet network cable to the Ethernet port closest to the power cable.
   > [!NOTE] 
   > You must use the standard 1 GbE port for activation. The 10 GbE port isn't enabled to connect to Xbox services. Attempting to use it for activation causes activation to fail. On the final hardware, the Ethernet ports are labeled 1 GbE for the standard Ethernet port and 10 GbE for the debug port. In addition, the standard Ethernet port can be identified by the single raised line over it. The debug port has two raised lines over it.  The standard 1GbE port is used for title traffic, deployment, tools, and debugging. To ensure normal operations, this port must always be connected. Xbox One Manager on PC uses the IP address for this port by default, and the IP address can be configured directly or through DHCP.  The 10 GbE debug network port is optional and can be used for faster deployments and title traffic disconnect scenarios. To prevent issues with the game/default network port, the IP of this port can be assigned only by DHCP and is otherwise not configurable.

1. Attach the power cable.
1. Attach the wired Xbox controller to one of the three USB ports on the front of the console. All the USB ports have the same USB 3.0 specification.  

<a id="step-3"></a>
### Step 3. Turn on the dev kit and start in developer mode

Every time you turn on your dev kit, it tries to access Xbox services to verify that the dev kit is allowed to be activated as a development kit. If it's allowed, the dev kit downloads a time-based certificate that enables to dev kit to start in developer mode.

> [!NOTE]
> If your dev kit is kept offline for several days, the certificate expires. The dev kit needs to be reconnected to Xbox services to download a fresh certificate. If the certificate has expired, the dev kit starts in retail mode instead of developer mode.

When you turn on your dev kit, it goes through the following three steps.

1. **Network:** The dev kit checks for a valid internet connection. If it can't find one, you need to select a connection. If you select a wired connection, make sure that your network cable is connected to the port closest to the power cable on the back of the dev kit.

2. **Update:** Next, the dev kit checks online to see if there's an OS update that needs to be applied. If there is, the dev kit attempts to download and update the OS as shown in the following screenshot. The dev kit may restart several times during this process.

    ![Dev kit update screen](devkit-update.png)

3. **Dev kit:** Finally, the dev kit attempts to activate developer mode by contacting Xbox services to see if the console was activated as a dev kit. If this process is successful, your dev kit starts in developer mode, which looks similar to the following screenshot.

    ![Developer mode screenshot](dev-mode.png)

After you make it to this screen, you can use your dev kit to develop games with the Microsoft Game Development Kit (GDK).

<a id="step-4"></a>
### Step 4. Set up your development PC for Xbox development

If your dev kit has successfully started in developer mode, set up your development PC by following the instructions at [Set up your developer environment](../../../get-started/dev-pc-setup.md).

You should now be all set up for developing games with the Microsoft Game Development Kit (GDK). It's a good idea to try deploying and running some of the Microsoft samples to verify everything. For more information, see [Running samples](../../../get-started/running-samples/running-samples.md).

## Troubleshooting

If you ran into issues while setting up your dev kit, see [Troubleshooting dev kit setup](./troubleshooting-setup.md).


