---
title: "Simulating Network Downtime"
author: vehugh
kindex:
- Network Downtime
- Simulating Network Downtime
- Network Downtime Using Fiddler
ms.author: scotmi
ms.topic: conceptual
description: "Guide to help partners setup Fiddler to manipulate partner hosted services"
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# Simulating Network Downtime  

## *Using Fiddler*

Updated: December 27th, 2022  


## In This Section  

- Introduction
- Content Block Extension
- Setting up Fiddler
- Running the Network Downtime Simulation



## Introduction  

Fiddler is a powerful tool used in Certification to help get a better visual of how a title will perform in the RETAIL environment.  Being able to get an early indicator of how a title will operate under stress or a network outage helps ensure measures are in place to set appropriate expectations for users who may run into these scenarios. This document will help our partners run their own network downtime simulations to set their titles up for success, both while traversing through the Certification process and Retail release.  
  


## Content Block Extension

To enable Fiddler to simulate various scenarios of network downtime, an extension must be acquired. Content Blocking, which can be found [here](https://www.telerik.com/fiddler/add-ons), enables users to pinpoint network hosts that the title is connecting to and disable them at will, allowing one to see how a title performs under these more extreme situations.  
  
Please refer to this [blog post](https://www.telerik.com/blogs/manipulating-traffic-with-fiddler-extensions#:~:text=Using%20ContentBlock%20After%20ContentBlock.dll%20is%20installed%20in%20Fiddler%E2%80%99s,checkbox%20controls%20whether%20the%20extension%20operates%20at%20all.) for more information on what this extension can do.  



## Setting up Fiddler

Preparing for a downtime simulation is simple.  To start, open Fiddler and select **ContentBlock** from the menu bar and click **Enable**. This will enable all Content Blocks.  Next, select **ContentBlock** again and navigate to **Edit Block Host...**. Here is where all non-Microsoft, or title specific, hosts should be entered; each one separated by a semicolon. When finished, select **OK** to save and close the list. Fiddler will now block the supplied non-Microsoft host from the system.  
  
Alternatively, this can also be done by selecting non-Microsoft hosts that have been captured in the Fiddler viewing plane. Launch the title on a Fiddler connected device and navigate all menus and enter gameplay. This will capture any, and all, host the title is connecting to. From the Fiddler viewing plane, locate and right click on a non-Microsoft host and select **Block this Host**. This will automatically add this address to the block list.  
  


## Running the Network Downtime Simulation

Once Fiddler has been setup to simulate Network Downtime, launch the title and attempt to navigate through all menus and game modes.  While doing so, take note of the following:  
  
- The title remains stable in all scenarios where the user can successfully navigate during a title specific network outage.
- Areas which require a connection to the blocked title specific services provide an appropriate error message indicating why they cannot proceed.
- That, under no circumstances, the Xbox Network is being implemented as the cause of the network outage.
  - Note: As this simulation is only blocking title specific hosts, the user will have no trouble connecting to the Xbox Network.
  
This simulation should be ran in all conceivable scenarios to better understand how the title performs in various conditions. In turn, ensuring that the end user experience is of the highest quality should a network outage occur.  