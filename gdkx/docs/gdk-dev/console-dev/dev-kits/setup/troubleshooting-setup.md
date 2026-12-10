---
author: M-Stahl
title: "Troubleshooting your dev kit setup"
description: "Describes common issues during the set up of your Xbox One&nbsp;X or Xbox Series X Dev Kit."
kindex:
- Troubleshooting dev kit setup
- Xbox services, Troubleshooting your dev kit setup
- Xbox services, Troubleshooting dev kit setup
- Xbox services, activation
- Xbox services, Retail Mode
ms.author: bunmiogidan
ms.topic: article
edited: 02/06/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Troubleshooting your dev kit setup

## Error message during activation

If you get an error message that says it can't activate the Development Kit and asks if you want to start in Retail Mode, your dev kit couldn't be activated. There are several possible reasons for this.

> [!NOTE]
> If possible, you shouldn't select the option to start in Retail Mode. Instead, turn off your dev kit and ensure that all the proper setup steps have been followed.

1. Most likely, the dev kit wasn't properly activated. If your studio has an asset manager, contact them to get your dev kit activated. If you don't have an asset manager or you're the asset manager, you can try [Activating your dev kit by using a QR code](./activating-dev-kit.md).

2. If the dev kit doesn't have an internet connection that can reach Xbox services, it won't be able to renew the certificate when it expires. To fix this, ensure that your dev kit can connect to Xbox services over the internet and restart the dev kit.

## Dev kit starts in Retail Mode

If your dev kit starts in Retail Mode instead of Developer Mode, you can follow the steps for [Changing your development kit from Retail Mode to Developer Mode](../settings/change-dev-kit-mode.md). This step requires that your dev kit be properly activated, so you might need to activate your dev kit if you haven't already done so.

## Video output isn't displaying properly on the attached display

Xbox One consoles are designed for the 1080p output format. More specifically, 1920 &#215; 1080p 60 Hz progressive timing (148.5 MHz VIC=16), 24 bpp YCbCr color, and that stereo and audio are enabled at startup. This video mode is the one most commonly supported by TVs that advertise 1080p support. HDCP isn't enabled. We strongly recommend that you use an HDMI cable and not an HDMI-to-DVI cable or converter.

If you want to test your title that's running in 4K and/or HDR, you need a monitor or TV that supports it.

