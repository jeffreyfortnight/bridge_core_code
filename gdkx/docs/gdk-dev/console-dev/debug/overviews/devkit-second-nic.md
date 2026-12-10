---
author: M-Stahl
title: "Using the Xbox Development Kit second NIC"
description: "Describes how to enable the Xbox Development Kit Debug NIC, and then use it with tools."
kindex:
- Using the Xbox Dev Kit 2nd NIC
- NIC, using the Xbox Dev Kit second
ms.topic: article
edited: 01/05/2021
ms.date: '08/01/2022'
permissioned-type: private
---

# Using the Xbox Development Kit second NIC
This topic describes how to enable the Xbox Development Kit Debug NIC, and then use it with tools.
* [Enabling the Debug NIC](#ID4EU)
* [Tools that work with the Debug NIC IP](#ID4EQB)

<a id="ID4EU"></a>
## Enabling the Debug NIC

#### To use the Debug NIC to test your title in "Disconnected Network" scenarios

1. Ensure that you've connected Ethernet cables to both of the Xbox Development Kit's NICs.

2. In Developer Home (DevHome), go to the **Advanced Devkit** workspace. Verify that the Debug NIC tool shows that the Debug is connected.

3. Note the IP address that's listed under **Debug IP**. This is the IP address to use with tools. For example, if your Debug IP address is 100.125.31.117, you would use xbconnect 100.125.31.117. This is also the IP address to use with other tools such as Visual Studio and PIX. The IP address allows supported tools to continue to communicate with the Xbox Development Kit, even when the System NIC is disconnected.

4. Select the **Enable Debug NIC proxying** check box. This enables port proxying from the Debug NIC for the supported tools. You can debug your title while it's disconnected from the network.

   > [!IMPORTANT] 
   > When you change this setting, you must restart your console.

5. Unplug the System NIC to validate title behavior, and then debug any issues that you might want to investigate.

   > [!NOTE] 
   > You can enable and disable the Debug network adapter by using `xbconfig`, Xbox Device Portal, and Xbox Manager (see the following screenshot).

![Screenshot that shows the Enable Debug NIC proxying check box  ](devkit_second_nic.png)

<a id="ID4EQB"></a>
## Tools that work with the Debug   NIC's IP address

The following tools work with the Debug NIC's IP address.

* Visual Studio 2019 and Visual Studio 2022
* xb* tools, including deployment
* SMB network shares (for example, *\\\\&lt;DebugNIC IP>\\TitleScratch* and *\\\\DebugNIC IP\\SystemScratch*)
* Xbox Device Portal
* Xbox Manager
* PIX
