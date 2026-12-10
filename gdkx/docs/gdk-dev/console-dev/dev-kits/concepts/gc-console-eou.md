---
author: dkushmerick
title: "Emergency Offline System Updates for Xbox Devkits"
description: "Describes how to perform an emergency offline system update (EOU) for Xbox Devkits."
kindex:
- EOU
- troubleshooting
- diagnostics
- System Update
- Emergency Offline
ms.author: dmcmahon
ms.topic: article
edited: 02/25/2022
ms.date: '08/01/2022'
permissioned-type: private
---

# Emergency Offline System Updates for Xbox Devkits

An emergency offline system update (EOU) can be used to perform a factory reset without installing a new OS. This can be useful if some console state is preventing the console from booting. To complete an offline system update, perform the following steps across your local PC and affected Xbox Devkit.

## Preparing your USB flash drive on your local PC

To perform an EOU, you will need to get a USB flash drive. From there, do the following:
* Download OSU1.zip from the [Xbox Support website](https://support.xbox.com/en-US/help/hardware-network/console/system-update-solution/offline-system-update).
* Format the USB flash drive (referred to as F:\ ) with NTFS.
* Extract contents of the OSU1.zip to the USB flash drive in F:\.

## Performing an EOU on the Xbox Devkit

Follow the steps below to perform an EOU on the Xbox Devkit.
* Turn the console off by pressing and holding the power button.
  - Pulling the power cord will reboot the console into Retail mode and then factory-reset the Retail side of the console. However, pressing and holding the power button will factory-reset the area of the console where the problem occurred.
* Wait for 30 seconds.
* Plug the flash drive into a USB port on the console.
* Press and hold the **BIND** button on the left side and the **EJECT** button on the front, and then press the Xbox button.
* Continue holding the **BIND** and **EJECT** buttons for 10-15 seconds.
* Listen for two "power-up" tones, which should occur a few seconds apart. Absence of these tones after 15 seconds would mean the operation has failed. Similarly, absence of the chirp-like "power-down" tone would also mean the operation failed.
* You can release the **BIND** and **EJECT** buttons after the second power-up tone.
* When the console restarts, remove the USB drive.
* Once the console has restarted, the update is completed and you should be returned to your experience.
  - The console restart may take several minutes.

## About the buttons and beeps

Pressing the **BIND** and **EJECT** buttons at the same time forces the console to look for a USB drive and perform an update; by default, the console will not look for a USB drive. The requirement to press both buttons to start an update helps decrease the start times for all start-ups where the user does not intend to update the console.

Approximately 10 seconds after a power-up, the first power-up tones will indicate that a USB update has been detected. The second power-up tone will indicate that the update file has been copied and mounted. **This is important** because it confirms that the system update is compatible with your current build. This also informs the system about the build currently installed on the console and whether the update is compatible with that build.

## EOUs on Preview System Updates

If you are using a Preview System Update and need to perform an EOU, please contact your Microsoft Account Manager. The Xbox Support website only provides OSU1.zip for released System Updates.

## See also

[Using the Microsoft Game Development Kit tools to analyze and diagnose errors](../../debug/overviews/inspecting-errors.md)  
