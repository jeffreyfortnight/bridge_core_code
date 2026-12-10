---
author: M-Stahl
title: "Accessing debug memory"
description: "Describes debug memory as extra memory that's made available to the exclusive partition for use during title development."
ms.assetid: 387e9d4c-7398-bc03-b971-63b2e7acf2e6
kindex:
- Accessing debug memory
- debug memory, accessing
- memory, accessing debug
ms.author: stevenpr
ms.topic: article
edited: 10/24/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# Accessing debug memory

> [!IMPORTANT]
> The **DebugMemGetRegion** function is deprecated and has been removed.  


Debug memory is extra memory that is made available to the exclusive partition for use during title development. On retail consoles, the exclusive partition is given 5 GB of memory, but more memory is often needed for various development scenarios. For example, a portion of debug memory is used by Microsoft tools, such as PIX or profile-guided optimization (PGO), so the memory used by those tools isn't taken out of the memory available to the title. A portion of debug memory can also be used by the title itself. For example, as space to write data from custom profiling or logging tools, to store data that's needed only on debug builds, and to make more space available so that your title can run better before it's been tuned down to fit into 5 GB.  


The amount of debug memory available on development consoles is 1.25 GB. When debug memory is configured, the 1.25 GB is taken from the shared partition and given to the exclusive partition when the console boots. Because less memory is available to the shared partition, not all scenarios that require that partition are expected to work when using debug memory. For example, you can still use the tools you'll need for development, including the NUI and Speech tools and PIX. The Home, Settings and Party applications can also be used. Other scenarios, including snapping an application, might cause the system to run out of memory.  

<a id="ID4EBB"></a>



## Configuring debug memory  


Debug memory is divided into two regions: a 512-MB region that's usable either by PIX or by PGI (the runtime used when gathering training data for profile-guided optimization), and a 768-MB region that can be used by the title itself. Three steps are required to configure debug memory. First, the **ProfilingMode** setting must be set to On by using [xbConfig](../tools\tools-console\commandlinetools/xbconfig.md), the [Xbox Manager](../tools\tools-console\xbom/xbom.md), or the Developer settings page. Second, the **DebugMemoryMode** setting must be set. It can be set by using [xbConfig](../tools\tools-console\commandlinetools/xbconfig.md) or the [Xbox Manager](../tools\tools-console\xbom/xbom.md). Finally, the console must be rebooted for the settings to take effect.  


As described, debug memory is partitioned into a 512-MB region and a 768-MB region as shown in the following figure. The **DebugMemoryMode** setting is used to specify the owner of the first region and to describe how the memory in the second region will be accessed.  
 ![Debug memory partition regions](debug_memory.png)   

The valid values for the owners of the 512-MB region are PIX and PGI. The second region is owned by the title. The **DebugMemoryMode** setting for this region describes how the title will access that memory. The first option is "Tool". In this mode, the title obtains the debug memory via a call to **DebugMemGetRegion**. In this scenario, a pointer is returned to the 768-MB region of memory. The second option is "Title". When "Title" is specified, the 768-MB region appears as an extension to the amount of memory a title can access through typical means. The title can use the same memory allocation routines it always has, but it has access to 5.75 GB of memory instead of 5 GB.  


The **DebugMemoryMode** setting is used to configure both regions simultaneously. The following table shows the valid values.  


| Value in xbConfig| Value in Xbox Manager| Meaning|
| --- | --- | --- |
| PIX| PIX only| The 512-MB region is available to PIX. The 768-MB region isn't available. Calls to <b>DebugMemGetRegion</b> return null and a 0 (zero) size.|
| PIX_Tool| PIX and Tool| This is the default. The 512-MB region is available to PIX. The 768-MB region is available to titles by calling <b>DebugMemGetRegion</b>.|
| PIX_Title| PIX and Title| The 512-MB region is available to PIX. The 768-MB region appears as extra memory in the title space. The title has access to 5.75 GB of memory by using standard memory allocation routines, including XMemAlloc.|
| PGI| PGI only| The 512-MB region is available to PGI instead of PIX. The 768-MB region isn't available. Calls to <b>DebugMemGetRegion</b> return null and a 0 (zero) size.|
| PGI_Tool| PGI and Tool| The 512-MB region is available to PGI instead of PIX. The 768-MB region is available to titles by calling <b>DebugMemGetRegion</b>.|
| PGI_Title| PGI and Title| The 512-MB region is available to PGI instead of PIX. The 768-MB region appears as extra memory in the title space. The title has access to 5.75 GB of memory by using standard memory allocation routines, including XMemAlloc.|


<a id="ID4E6D"></a>



## Debug memory scenarios  


Different phases of the development cycle are likely to require different configurations for debug memory. For example, while the title is under active development, you're likely to want to take advantage of both regions of debug memory. Use this configuration to use Microsoft tools and have access to the 768-MB region for the additional memory needs of your title.  


As you get closer to release, you'll want to test in an environment in which the title has access to only 5 GB of memory to match what will be available to the title on a retail console. You can turn off access to the 768-MB region by setting **DebugMemoryMode** to either PIX or PGI. In this mode, you can still run the Microsoft tools, but your title will only be able to access 5 GB of memory, not the 5.75 GB that's available if the system is configured to provide access to the maximum amount of debug memory.  


The following table summarizes these options.  


| DebugMemoryMode setting| Owner of 512-MB region| Access mode for 768 MB-region| Memory available to title| Memory taken from system|
| --- | --- | --- | --- | --- | --- | --- | --- |
| PIX_Tool| PIX| <b>DebugMemGetRegion</b> API| 5.75 GB| 1.25 GB|
| PIX_Title| PIX| Directly in address space| 5.75 GB| 1.25 GB|
| PGI_Tool| PGI| <b>DebugMemGetRegion</b> API| 5.75 GB| 1.25 GB|
| PGI_Title| PGI| Directly in address space| 5.75 GB| 1.25 GB|
| PIX| PIX| Not available| 5 GB| 1.25 GB|
| PGI| PGI| Not available| 5 GB| 1.25 GB|



Note that even in the scenarios in the previous table in which the title has access to the same amount of memory it will have on a retail console (5 GB), the shared partition will still have much less memory than it will at retail. If you need to test your title in a memory configuration that exactly matches retail, you'll need to turn **ProfilingMode** off and reboot your console. This configuration would be important if your title has any interaction with the shared partition, such as would be the case if you have a system companion app, for example.  

<a id="ID4EKG"></a>



## See also  
 [Xbox console game development (environment and tools)](../_content/TOC.md)


