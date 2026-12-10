---
author: M-Stahl
title: "WASAPI"
description: "Provides information about how client apps can use WASAPI to manage the flow of audio data to an audio endpoint device."
ms.assetid: 4f1f59ac-9d28-4c62-40ed-86a86c301c0d
kindex: WASAPI
ms.author: algren
ms.topic: article
edited: 07/06/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# WASAPI
     

## Overview of WASAPI  
   
  
 Client applications can use the Windows Audio Session API (WASAPI) to manage the flow of audio data between the application and an audio endpoint device.
   

To learn more, see [About WASAPI](/windows/desktop/coreaudio/wasapi).



## Sample code  
   
  
For sample code that demonstrates how to play an in-memory .wav file by using WASAPI, see the source code for the [SimpleWASAPIPlaySound](https://aka.ms/atgsplSimpleWASAPIPlaySoundXDK) sample. 


## Device Invalidations


In the GDK, games are expected to handle audio client device invalidations. Invalidations can occur at any time including
when the device is being activated or initialized. More info can be found in the [XDK to GDK comparison](./comparison-of-xdk-and-gdk-audio-api.md).

