---
author: M-Stahl
title: "Debugging your title without a network connection"
description: "The ability to test and debug your title in an environment without a connection to the internet or to the Xbox network (also known as Xbox Live) is critical when ensuring that your title will function correctly when these network-down situations occur in the real world."
ms.assetid: 71bc2534-7bff-1101-bc18-76aaf815e2d3
kindex:
- Debugging your title without a network connection
- property pages, Xbox One (Durango)
- command-line arguments, passing to an application through Visual Studio
- Xbox network, Debugging your title without a network connection
- Xbox network, xbstress
- Xbox services, Debugging your title without a network connection
- Xbox services, xbstress
ms.topic: article
edited: 12/18/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# Debugging your title without a network connection
The ability to test and debug your title in an environment without a connection to the internet or to the Xbox network (also known as Xbox Live) is critical when ensuring that your title will function correctly when these network-down situations occur in the real world.   

The [xbstress](../tools\tools-console\commandlinetools/xbstress.md) tool allows your Development Kit to simulate a situation where it's unplugged or otherwise unable to connect to the internet. This eliminates the need to physically set up a network that isn't connected to the internet or use a development PC with multiple network cards to simulate a no-connectivity situation.   


#### To simulate an unplugged console  

   1. Run [xbstress simulate](../tools\tools-console\commandlinetools/xbstress.md) and specify `network=broken`.   
      ```
      xbstress simulate network=broken  
      ```

   1. Run and debug your code as usual. [xbstress](../tools\tools-console\commandlinetools/xbstress.md) doesn't affect all the traffic coming from Xbox One. Traffic that's associated with tools is exempted from network simulation to ensure that those tools work properly while you're debugging the issues that arise when you're challenging your network code with a simulated connection.   
   1. When you're done testing, turn the network simulation off by using `xbstress stop`.  



For more information about using [xbstress](../tools\tools-console\commandlinetools/xbstress.md), see [Xbox One Network stress](../features\console\networking\tools/netstress-networking.md).  

<a id="ID4E3B"></a>



## See also  
 [Debugging Xbox One projects using Visual Studio](../tools\tools-console\visualstudio/debugging-with-visualstudio.md)


