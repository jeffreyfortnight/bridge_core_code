---
author: sdgmiller
title: "Overview of XG Memory"
description: "XG Memory is an auxiliary runtime library for creating specialized memory mappings for Xbox One titles."
ms.assetid: 146abdf1-a8c4-2ca0-f133-8e3b76f40bd8
kindex:
- Overview of XG Memory
- XG Memory, Overview
- ESRAM, Overview
ms.author: mattlee
ms.topic: article
edited: 10/03/2019
ms.date: '08/01/2022'
permissioned-type: private
---




# Overview of XG Memory


XG Memory is an auxiliary runtime library for creating specialized memory mappings for Microsoft Game Development Kit (GDK) titles. It was designed as a successor to several different ESRAM mapping methods introduced with the Direct3D 11.X API from the legacy title operating system. For Direct3D 12.X on Xbox One, we recommend XG Memory to access high-speed ESRAM memory.  


This overview describes the components of XG Memory and how they work together with the system memory mapping APIs. XG Memory is provided in source code form (all inline) in xgmemory.h and xgmemory.inl in the Gaming eXtensions Development Kit (GXDK), so it can be customized if necessary.  


   *  [Design philosophy](#ID4E3)  
   *  [XG Memory API objects](#ID4EXB)  
   *  [XG Memory walkthrough and usage examples](#ID4ETC)  
   *  [Conclusion](#ID4EFH)  


<a id="ID4E3"></a>



## Design philosophy  


Fundamentally, XG Memory is one solution of how to map physical memory pages (both system and ESRAM pages) to a virtual address range. The Microsoft Game Development Kit (GDK) title OS and graphics driver stack provide low-level APIs such as [XMemVirtualAlloc](../../../reference/system/xmem/functions/xmemvirtualalloc.md) and [XMemAllocatePhysicalPages](../../../reference/system/xmem/functions/xmemallocatephysicalpages.md) to perform these operations, but they can be difficult to use effectively. XG Memory is built on top of the low-level APIs, and was designed with the following principles in mind.   

   1. Provide a high-level, easy to use API that all titles can adopt for D3D12.X and even D3D11.X development. At the same time, ship source code so the underlying complexity can be inspected and improved if necessary.   
   1. Design with support for dynamic memory layouts in mind. Modern titles are increasingly adapting dynamic resolution and other techniques that require frequent runtime remapping of memory layouts.  
   1. Design with support for easy memory remapping within the same frame. Efficient ESRAM utilization requires the use of strategies where different resources can share the same memory pages if they're not being used at the same time.   
   1. Ensure that *memory aliasing* and *data aliasing* between resources are better delineated for easier tooling. Memory aliasing is when two resources share the same memory, but data within the memory is never viewed by the two resources simultaneously for reinterpretation. Data aliasing is when two resources share the same memory, but there is an intent to reinterpret the data within in two different ways.   



The legacy ESRAM APIs for Direct3D 11.X always treated ESRAM as a contiguous block of memory, which greatly limited flexibility for sharing ESRAM between two or more resources. The legacy APIs also increased complexity when adjustments had to be made to any resource's ESRAM consumption. Other resources had to be fixed up to match the changes. XG Memory is designed specifically to address these issues, as it operates on pages, not ranges. In addition, it does the math for you to correctly allocate pages where they're needed.   

<a id="ID4EXB"></a>



## XG Memory API objects  


The XG Memory API has three API objects: the engine, the layout, and the mapping.  

   1. The engine ([XGMemoryLayoutEngine](/gaming/xbox-nda-docs/_content/gc/reference/graphics/xgmemory_nr/interfaces/xgmemorylayoutengine/xgmemorylayoutengine) class) is an object that represents your memory budget that you are assigning to one or more memory layouts. It stores a list of ESRAM and/or system memory physical pages that will be mapped to layouts. It's also where layout objects are created.  
   1. The layout ([XGMemoryLayout](/gaming/xbox-nda-docs/_content/gc/reference/graphics/xgmemory_nr/interfaces/xgmemorylayout/xgmemorylayout) class) is an object that represents a single memory layout, consisting of a reserved virtual address range and multiple mappings within. While each engine can create as many layouts as you want, only one layout from each engine should be in use at any given time. Layouts from the same engine share the same physical memory pages.  
   1. The mapping ([XGMemoryLayoutMapping](/gaming/xbox-nda-docs/_content/gc/reference/graphics/xgmemory_nr/structs/xgmemorylayoutmapping) struct) represents a single mapping of a set of physical pages to a virtual address range within a layout. After a mapping is constructed, one or more graphics resources can be created with placement at the virtual address of the mapping.  


<a id="ID4ETC"></a>



## XG Memory walkthrough and usage examples  

<a id="ID4EXC"></a>



### Preparing to use XG Memory  


Before you start using XG Memory, think about your title and where XG Memory would fit in. Do you have just one or two resources that need to use ESRAM? Do you have an entire subsystem that needs to reduce its memory footprint via sharing? Can you configure all your engine's rendertargets in one place? XG Memory becomes more useful as more resources are placed into the same layout, and as more memory sharing opportunities become evident. XG Memory's layout design is also best designed for engines where the rendertarget resources are configured *serially* (as a sequential series of steps on the same thread).   

<a id="ID4E5C"></a>



### Step 1: create an XG Memory layout engine  


To start, create an engine that contains the maximum amount of physical memory that you would like to use for all the resources that will be created using XG Memory. For example, you may want to create an engine with 32 MB (512 pages) of ESRAM and another 64 MB (1024 pages) of system memory. When creating the engine, you can either pass in a preallocated list of physical page numbers from [XMemAllocatePhysicalPages](../../../reference/system/xmem/functions/xmemallocatephysicalpages.md), or you can instruct XG Memory to call [XMemAllocatePhysicalPages](../../../reference/system/xmem/functions/xmemallocatephysicalpages.md) on your behalf. ESRAM page numbers can be trivially generated using indices 0-511 to refer to the 512 64 KB pages that comprise all of ESRAM.   

<a id="ID4EMD"></a>



### Step 2: Create an XG Memory layout  


Next, consider the total virtual size of all the resources you plan to configure, including sharing (that is, double count overlaps). For example, we can create a layout with 128 MB of virtual address space to span approximately 10 1080p 32 bpp targets plus a bit extra. This number can be overestimated with very little penalty, as layout creation simply reserves virtual address space. Virtual address space reservation is very inexpensive, and you have hundreds of GB of virtual address space available. The virtual address reservation is done via calling [XMemVirtualAlloc](../../../reference/system/xmem/functions/xmemvirtualalloc.md) with MEM_RESERVE.   


In addition to reserving virtual address space, the layout contains free lists of physical memory pages obtained from the engine. As mappings are created, pages are taken from the free list in a last in, first out (LIFO) way.   

<a id="ID4EZD"></a>



### Step 3: Create mappings and placement resources  


For each resource you want to configure, determine the resource's size in virtual address space using the XG library, and then round up and divide to obtain a 64 KB page count. The XG Memory layout class has several methods for creating mappings, but they all share a common concept. With each mapping, you specify a number of ESRAM and a number of system memory pages to use when committing physical pages to the mapping. The various map creation APIs differ only in the complexity of the mapping pattern to generate (the specific ordering of ESRAM and system pages across the mapping). Internally, XG Memory uses a combination of XMemMapPhysicalPages and D3DMapEsramPages to commit system and ESRAM pages, respectively, to the reserved virtual address space from the layout.   


After a mapping is created, you can use the MappingBaseAddress member of the [XGMemoryLayoutMapping](/gaming/xbox-nda-docs/_content/gc/reference/graphics/xgmemory_nr/structs/xgmemorylayoutmapping) struct as input to a placement resource creation API, such as [ID3D12Device::CreatePlacedResourceX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_createplacedresourcex). Remember that graphics virtual addresses on Xbox One are uniform between CPU and GPU, so you can cast a UINT64 address value to **void*** or vice versa.   

<a id="ID4ELE"></a>



### Step 4: (optional): relinquish mappings to reuse physical pages  


If you want to share pages between two or more resources, you can *relinquish* one mapping to place its physical pages back on the free list within the layout. Note that the relinquish operation doesn't decommit the memory for the mapping. It allows the pages committed to that mapping to be reassigned to new mappings. As a result, after you relinquish a mapping, you can't use that mapping's memory after the memory associated with subsequent mappings is in use. Relinquish can be thought of as a barrier between one use of memory and another use of the same memory. Relinquish also assists tooling and derivation of intent because memory is only reused at the physical level, and not the virtual level. The two different mappings have unique virtual addresses. If you want to intentionally alias memory (for example, overlaying a color target onto a stencil buffer to fast-fill stencil), you should do that by creating two placement resources using the same virtual address from the same mapping.   

<a id="ID4ESE"></a>



### Scenario pseudocode  


Consider the following sequence of pseudo API calls, assuming a memory layout engine has already been created.  

   1. CreateLayout("Rendertargets", WorstCaseTotalPageCount, &layout)  
   1. CreateMapping("Shadow Map", &mapping1)  
   1. Map(mapping1, ShadowMapPageCount, ShadowMapEsramPageCount)  
   1. CreatePlacedResourceX(mapping1.address, ShadowMapDesc, &pShadowMapResource)  
   1. CreateMapping("Color Target", &mapping2)  
   1. Map(mapping2, ColorTargetPageCount, ColorTargetEsramPageCount)  
   1. CreatePlacedResourceX(mapping2.address, ColorTargetDesc, &pColorTargetResource)  
   1. RelinquishMapping(mapping1)  
   1. CreateMapping("Post Effects Target", &mapping3)  
   1. Map(mapping3, PostEffectsPageCount, PostEffectsEsramPageCount)  
   1. CreatePlacedResourceX(mapping3.address, PostEffectsDesc, &pPostEffectsResource)  



This sequence creates three rendertargets: a shadow map, a color target, and a post-effects target. Using the relinquish feature, the shadow map and the post-effects target share the same memory. Note that there aren't dependent calculations done by the title here. All the allocations are computed by the layout as each mapping is created in order.   


Now let's say that you have done some profiling, and decide that the ESRAM page balance between the resources needs to be updated. The color target needs more ESRAM. All that has to be done is to reduce the ShadowMapEsramPageCount value and increase the ColorTargetEsramPageCount value. XG Memory takes care of the rest&mdash;ESRAM pages are flexibly reallocated from the shadow map and the post-effects target to the color target. Note that at any time while creating the layout, the current counts of free ESRAM pages and free system pages can be obtained.   


The same technique can be used if you need to insert a new rendertarget into the sequence. For example, we can add a fourth mapping (a depth target) into the layout as follows.   

   1. CreateLayout("Rendertargets", WorstCaseTotalPageCount, &layout)  
   1. CreateMapping("Shadow Map", &mapping1)  
   1. Map(mapping1, ShadowMapPageCount, ShadowMapEsramPageCount)  
   1. CreatePlacedResourceX(mapping1.address, ShadowMapDesc, &pShadowMapResource)  
   1. CreateMapping("Color Target", &mapping2)  
   1. Map(mapping2, ColorTargetPageCount, ColorTargetEsramPageCount)  
   1. CreatePlacedResourceX(mapping2.address, ColorTargetDesc, &pColorTargetResource)  
   1. **CreateMapping("Depth Target", &mapping4)**  
   1. **Map(mapping4, DepthTargetPageCount, DepthTargetEsramPageCount)**  
   1. **CreatePlacedResourceX(mapping4.address, DepthTargetDesc, &pDepthTargetResource)**  
   1. RelinquishMapping(mapping1)  
   1. CreateMapping("Post Effects Target", &mapping3)  
   1. Map(mapping3, PostEffectsPageCount, PostEffectsEsramPageCount)  
   1. CreatePlacedResourceX(mapping3.address, PostEffectsDesc, &pPostEffectsResource)  



Note that no changes needed to be made to the surrounding code. When adding a new mapping, you may need to rebalance ESRAM page counts among the other mappings, but you never need to worry about contiguous ranges, virtual address overlaps, or any other dependent calculations.   


Next, let's say that you need to dynamically change the size of the rendertargets for a dynamic resolution change. However, you have already well balanced the ESRAM usage between all the resources, and you don't want to have to rework that balance. This is no problem with XG Memory&mdash;simply adjust the page count variables (ShadowMapPageCount, ColorTargetPageCount, and so on). XG Memory will take care of the rest, keeping your ESRAM allocations intact. All you have to do is ensure the WorstCaseTotalPageCount value is large enough to handle the largest configuration of all your resources.   

<a id="ID4EFH"></a>



## Conclusion  


XG Memory can greatly reduce the complexity of using ESRAM on Xbox One. Additionally, it can prove useful even with memory layouts where page reuse is desirable and yet are 100 percent comprised of system pages.   


Feedback on XG Memory is welcome through Game Developer Support.  

<a id="ID4EOH"></a>



## See also  

 [d3d12_x](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/d3d12_x_members)
