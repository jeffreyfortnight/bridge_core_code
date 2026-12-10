---
author: M-Stahl
title: "Simulating gamepad input"
description: "Describes how to simulate gamepad input to an Xbox One development console for use in an automated test harness or standalone tool."
ms.assetid: 36fbf7af-fa53-b1b6-168b-feceff40b8ad
kindex:
- Simulating gamepad input
- Gamepad, simulating input
- Controller, simulating input
ms.topic: article
edited: 12/18/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# Simulating gamepad input


When testing an Xbox One title, it's not always efficient to have a human use a physical gamepad to interact with the development console. You can automate unit tests, stress tests, long-haul tests, and user tests by programmatically simulating gamepad input by using Xbox Tools Framework (XTF) and the Xbox Test Toolkit on a computer. It's possible to simulate gamepad input for several consoles at the same time to test online multiplayer scenarios.   


To simulate gamepad input, add `XtfInput.lib` to **Configuration Properties** > **Linker** > **Input** > **Additional Dependencies** and include `XtfInput.h` in the source files of your test harness or standalone tool.

- `XtfInput.lib` is located in `<GDK Install Path>\toolKit\lib\amd64`
- `XtfInput.h` is located in `<GDK Install Path>\toolKit\include`

> [!NOTE]
> Xtf applications can't target 32-bit systems. You must ensure that your build options are targeting a 64-bit system. Use the following steps to set your project to target 64-bit.   
   > 1. Open the **BUILD** menu on the top context bar, and then select **Configuration Manager**.  
   > 1. Select the **Active solution platform:** drop-down list (which is most likely set to Win32), and then select **&lt;New..>**.  
   > 1. Select the **Type or select the new platform:** drop-down list, and then select **x64**. Copy the settings from your preferred configuration (most likely Win32).  
   > 1. Select **OK** to add the new configuration.  
>
>    


#### To simulate gamepad input  

   1. Call [XtfCreateInputClient](../reference\tools\xtf\xtfinput\methods/xtfcreateinputclient-xtfinput-xbox-windows-m.md), specifying the target console's address to create an instance of [IXtfInputClient](../reference\tools\xtf\xtfinput\classes\IXtfInputClient/ixtfinputclient-xtfinput-xbox-windows-t.md).  
   1. Call [IXtfInputClient::ConnectGamepad](../reference\tools\xtf\xtfinput\classes\IXtfInputClient\methods/connectgamepad-ixtfinputclient-xtfinput-xbox-windows-m.md) to create a virtual controller.  
   1. Set a [GAMEPAD_REPORT](../reference\tools\xtf\xtfinput\structures/GAMEPAD_REPORT-xtfinput-xbox-windows-t.md) structure to contain the gamepad state you want. For example, to simulate the **A** button being pressed, you would use `gamepadReport.Buttons = A;`.  
   1. Call [IXtfInputClient::SendGamepadReport](../reference\tools\xtf\xtfinput\classes\IXtfInputClient\methods/sendgamepadreport-ixtfinputclient-xtfinput-xbox-windows-m.md) with the controller ID returned by [ConnectGamepad](../reference\tools\xtf\xtfinput\classes\IXtfInputClient\methods/connectgamepad-ixtfinputclient-xtfinput-xbox-windows-m.md) and the [GAMEPAD_REPORT](../reference\tools\xtf\xtfinput\structures/GAMEPAD_REPORT-xtfinput-xbox-windows-t.md) from the previous step.  
   1. Wait at least 16 ms, and then call [IXtfInputClient::SendGamepadReport](../reference\tools\xtf\xtfinput\classes\IXtfInputClient\methods/sendgamepadreport-ixtfinputclient-xtfinput-xbox-windows-m.md) again to reset the controller state if needed. For example, to simulate the **A** button being released, you would use `gamepadReport.Buttons = NONE`.  
   1. Repeat steps 3 to 5 to send additional button presses.  
   1. Call [DisconnectGamepad](../reference\tools\xtf\xtfinput\classes\IXtfInputClient\methods/disconnectgamepad-ixtfinputclient-xtfinput-xbox-windows-m.md) when you're done to ensure that the resources allocated for the virtual controller are freed.  



The following code example demonstrates how to programmatically simulate controller input.   


**C++**  
```cpp
#include "XtfInput.h"  

...  

IXtfInputClient * inputClient;
UINT64 controllerID;
GAMEPAD_REPORT gamepadReport = {};

// replace with the IP address of your devkit
XtfCreateInputClient(L"1.2.3.4", IID_PPV_ARGS(&inputClient));
inputClient->ConnectGamepad(&controllerID);

// give time for the connection to settle before sending input reports
Sleep(250);

gamepadReport.Buttons = A;
inputClient->SendGamepadReport(controllerID, gamepadReport);

Sleep(16);

gamepadReport.Buttons = NONE;
inputClient->SendGamepadReport(controllerID, gamepadReport);

...

inputClient->DisconnectGamepad(controllerID);  
```

<a id="ID4EPE"></a>



## See also  

<a id="ID4ERE"></a>



##### Reference  
 [XtfInput](../reference\tools\xtf\xtfinput/xtfinput-xbox-microsoft-n.md)


