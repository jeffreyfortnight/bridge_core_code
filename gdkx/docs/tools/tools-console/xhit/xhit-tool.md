---
author: aablackm
title: "Xbox Hang Investigation Tool (XHIT)"
description: "The Xbox Hang Investigation Tool (XHIT) is used for offline analysis of GPU hang dumps."
ms.assetid: d2d79238-0b0c-5f48-5bf3-851f5bf35491
kindex:
- Xbox Hang Investigation Tool (XHIT)
- XHIT, tool
- XHIT, files
- Hang Investigation Tool (XHIT)
ms.author: copritch
ms.topic: article
edited: '08/22/2019'
ms.date: '08/01/2022'
permissioned-type: private
---

# Xbox Hang Investigation Tool (XHIT)

The Xbox Hang Investigation Tool (XHIT) is used for offline analysis of GPU hang dumps on the Xbox One family of devices.

Hang Investigation for Xbox ([HIX](../hix/hix.md)) is used for offline analysis of GPU hang dumps on the Xbox Series X|S consoles.

If the console GPU hangs, a debug dump is written to an .xhit file. This file is stored on the console on the xd:\ drive. By default, the dump files are named with the date and Coordinated Universal Time (Greenwich Mean Time). Following is an example.   

```
gpuhang-2014-05-13-22-11-33.xhit
gpuhang-2014-05-13-22-16-44.xhit
gpuhang-2014-05-13-22-34-05.xhit  
```


For clarity, you can rename these files.   


To analyze the dump, run XHIT from the Xbox One command-prompt window, as follows.   

<table>
<tr><td><code>xhit [/?] [/help] [/index] [/disasm] [/fulldisasm] [/detailed] [filename]</code>



</td></tr>
</table>




<table>
<tr><th>

Option</th><th>

Description</th></tr>

<tr><td><b>/?</b></td><td> Displays help for the tool. </td></tr>

<tr><td><b>/help</b></td><td> Displays help for the tool. </td></tr>

<tr><td><b>/index</b></td><td> Displays the file index. </td></tr>

<tr><td><b>/disasm</b></td><td> Disassembles all the command buffers. </td></tr>

<tr><td><b>/fulldisasm</b></td><td> Disassembles all the command buffers, including disassembly of all fields within packets and registers.  </td></tr>

<tr><td><b>/detailed</b></td><td> Displays additional details. </td></tr>

<tr><td><b>filename</b></td><td> Specifies the location (on the local PC) of the .xhit file containing the GPU hang dump to be analyzed. The path is fully specified as a console-local path. Following is an example. <code>d:\gpuhang-2014-05-13-22-11-33.xhit</code>  </td></tr>
</table>


<a id="remarks"></a>



## Remarks  


XHIT displays the same output as the runtime GPU crash analysis performed by the Direct3D graphics driver at the time of the crash.   


To turn off the writing of the dump file, see [ID3D12Device::SetHangCallbacksX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_sethangcallbacksx). The return value from the callback determines the setting: 1 indicates that a dump file should be written out, and 0 indicates that a dump file shouldn't be written out.   


The hang analysis consists of several sections, described as follows.   

<a id="ID4ECE"></a>



### Fence hang debugging  


If a GPU fence deadlock or other synchronization hang is detected, specific information regarding the hang is displayed, such as the following example.   

```
The Title command processor Micro-Engine (ME) was waiting in an infinite loop for a memory location to
change value. The location is 0x01c0000400, and the wait was until the 64-bit value
at that location was >= the reference value (0xfffffffffffffffe)
AND the mask (0xffffffffffffffff).
The current value at that memory location is 0x386.
This could be caused by a fence deadlock, memory corruption, usage of the
InsertWaitOnMemory/Wait64BitValueX/Wait32BitValueX APIs, or a driver bug.

The fence memory location 0x01c0000400 corresponds to the ID3D12Fence object
(0x000001D6BBB14290 "Frame Progress Fence").
```

The first paragraph describes the hang itself&mdash;in this case, the ME of the GPU command processor is stuck in an infinite loop, waiting for the value at a graphics address (0x1c0000400) to be greater than or equal to a reference value.

The second paragraph identifies what that graphics address represents. In this case, that address belongs to an ID3D12Fence object, and that fence has a name, "Frame Progress Fence". It also has an associated API object pointer. With this contextual information, it should be easier to find and fix the problem within the title code.

All graphics synchronization objects, including ID3D12Fence objects and raw graphics memory addresses used for custom synchronization, can be labeled with a name to assist fence hang debugging with XHIT. To name an ID3D12Fence object, use the base class [ID3D12Object::SetName](/windows/desktop/api/d3d12/nf-d3d12-id3d12object-setname) method. To name a memory address that's used with custom synchronization (for example, [ID3D12GraphicsCommandList::Wait64BitValueX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_wait64bitvaluex)), use the [ID3D12Device::RegisterCustomFenceLocationX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_registercustomfencelocationx) API.

<a id="ID4ERE"></a>



### GPU register state summary  


A list of GPU blocks that are hung is listed in the GPU register state summary section. It's primarily for advanced debugging scenarios. Many hang types that are detectable from registers are summarized later in the high-level summary section.   

<a id="ID4EYE"></a>



### PIX event stack  


The GPU command buffers are parsed in the vicinity of the GPU command processor's current read pointer (RPTR) position. The command buffers are parsed for PIX events and draw calls. The event tree is printed, along with an arrow pointing toward the spot where the GPU has stopped. Deferred command lists (also known as IB2s) are parsed as well as immediate commands (IB1s) from the graphics immediate context.   


> [!NOTE]
> PIX events must be manually inserted by the title by using **PIXBeginEvent** and **PIXEndEvent** calls. PIX events aren't present in retail builds of Direct3D. For more information, see the [PIX3](../../../reference/tools/pix3/pix3_members.md) API reference.

<a id="ID4EIF"></a>



### Hang summary  


The hang analysis concludes with plain-English descriptions of issues that are detected during GPU hang analysis, including areas of investigation for follow-up.   

<a id="ID4EQF"></a>



## Reference API documentation

- [Pix3 (API contents)](../../../reference/tools/pix3/pix3_members.md)
## See also
  [HIX](../hix/hix.md)

  [Tools](../_content/TOC.md)

  [PIX](../pix/pix.md)

