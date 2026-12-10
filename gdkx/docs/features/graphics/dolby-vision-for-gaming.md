---
author: sdgmiller
title: "Dolby Vision for Gen9 Xbox Gaming"
description: "Overview of how Dolby Vision for gaming is supported on Xbox Series X&#124;S."
kindex:
- Dolby Vision
- High Dynamic Range (HDR)
- HDR (High Dynamic Range)
ms.author: cmarais
ms.topic: article
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# Dolby Vision for Gen9 Xbox Gaming

## Overview  

Dolby Vision is the name of a high dynamic range (HDR) video format, created by Dolby, which boasts richer color depths and visual appearance over HDR10. Dolby Vision (DV) for games running on Xbox Series consoles allows the content creators and game developers both greater freedom and control over the visual look of their games by displaying the image with more accurate color gamut representation across multiple displays, while also guaranteeing the accuracy of this enhanced look within a controlled TV and display ecosystem.  

## Challenge  

Creating visually stunning games is a challenge for game developers, especially to preserve the look of the mastered images. Say, for example, a game creator hides a piece of rare loot in a dark alleyway. Since most HDR TVs do their own version of display mapping and calibration on the image, this alleyway may look completely black to some users, who may not be able to find the loot. Games are starting to overcome this issue with in-game calibration screens at the beginning of gameplay, but this is less than ideal and not a perfect solution.  Dolby Vision helps with their certified ecosystem of displays which create a consistent canvas for the creative intent, and therefore customers are getting a truer experience of the game.  

## Customer Impact  

Dolby Vison is ultimately a feature which benefits both developers and also Xbox gamers. By utilizing the Dolby's technology, developers can spend less time and money tweaking their HDR display mapper, and instead leverage the DV display mapper for both DV and HDR content. This comes with greater control over the visualization within their game, and also a guarantee of preserving the artistic intent during gameplay.  

For consumers who have a Dolby Vision supported TV, they have a guarantee that the images and gameplay on their screen matches the same visuals the artistic creators intended. This allows users to have richer experiences during the game, with stunning visual effects and no limitations of visibility.  

## Implementation  

For Gen9 titles, there are two options for implementation:  

  1. Xbox Platform Solution - title develops for HDR10, and the console is put into Dolby Vision Low Latency (DVLL) output signaling. The title does not have any awareness of Dolby Vision, and the platform applies Dolby's static 3D LUT for display mapping.  

  2. Dolby's Licensed SIDK - title integrates native support of the Dolby SIDK. This allows for the greatest flexibility when developing a display mapper, and also uses some GPU resources.  

## Option 1: Xbox Platform Solution  

This option enables a title to support Dolby Vision without any additional work on the title in terms of support or development cost. Here, the developer is responsible for creating an HDR10 game, and then the platform applies a static Dolby Vision display mapper to the game and signals DVLL output mode for the TV. This option requires no additional work from the developer, but also provides no control over individual scenes throughout gameplay. When the game is played on an HDR or SDR only TV, it will not be affected.  

Starting with the April 2021 GDK, this feature will be enabled as default on as there are benefits with both the display mapper and putting the console/TV into DVLL output mode. If a developer chooses to opt-out of this feature, they can do so by reaching out to their Xbox developer representative, and will be able to opt-out in a future GDK with a manifest bit.  

Encoded content for sharing, for example screenshots and GameDVR, is in SDR or HDR, depending on the user's console settings and setup. Encoded content will not be in Dolby Vision.  

## Option 2: Dolby's Licensed SIDK

This option for Dolby Vision support allows for the greatest control and flexibility for artistic developers to create their games, while potentially trading off GPU resources from the title for setting and using a static or dynamic display mapping. It is the developer's responsibility to work with and integrate the Dolby SIDK through the Title OS, as the shipping vehicle for utilizing the Dolby Vision display mapper. Please reach out to Dolby for more information on the SIDK by setting up an account and using this form: [https://professional.dolby.com/gaming/dolby-vision-for-developers/](https://professional.dolby.com/gaming/dolby-vision-for-developers/).  

Encoded content for sharing, for example screenshots and GameDVR, is in SDR or HDR, depending on the user's console settings and setup. Encoded content will not be in Dolby Vision.  

The following diagram shows how the Dolby SIDK is integrated with the title and the Xbox graphics driver.  

![In this diagram, the Dolby software integration developer kit is part of the title code, which then outputs the signal to the Xbox platform graphics driver. This processed signal is in turn relayed to the user via either a TV output in DVLL or a GameDVR broadcast in HDR.](dolby-vision-for-gaming.png)  