---
author: josrosen
title: "GPU Synchronization on Xbox Series X&#124;S"
description: "Provides an overview of how GPU synchronization works on Xbox Series X&#124;S."
kindex:
- GPU, Barriers
- GPU, Synchronization
- GPU, Hardware
- GPU, Cache
- GPU, Memory
ms.author: josrosen
ms.topic: article
edited: 00/00/0000
ms.date: 02/16/2023
permissioned-type: private
---

# GPU Synchronization on Xbox Series X&#124;S

Two important concepts when talking GPU synchronization are pipelining and cache coherency. In simple terms, the GPU can be seen as a pipeline consisting of many stages, where draw calls and compute dispatches enter from the command processor and retire after finishing execution. This raises the need for mechanisms to guarantee correctness when more than one workload is required to access the same memory. If a producer writes into a memory address and one (or more) consumers attempt to read from it, then we want to ensure the producer is done writing before the consumers begins reading. [Pipelining](#pipelining) describes the many mechanisms used to avoid workloads from overlapping.

Another important detail with the GPU is that different hardware blocks have their own memory caches, and these are not coherent (they don't automatically synchronize or snoop each other). Back to the previous example, if a consumer reads a memory address on one block after a producer wrote into that memory (on a different GPU block), there needs to be a way to make sure the changes to that memory are visible for all consumers. [Cache Coherency](#cache-coherency) shows the mechanisms available to guarantee this.

<a id="Pipelining"></a>

## Pipelining 

To implement the correct and most efficient synchronization, it is important to understand Xbox Series X&#124;S GPU hardware blocks, from the moment it receives a command to initiate an action, to when it finishes executing said action. The Command Processor (CP) is the block in the GPU which receives commands from memory (in simple terms, the commands we push into D3D12CommandLists) in the form of packets (which can be visualized on the PIX command disassembly view). The CP is a complex block with many pieces, but we can simplify it by dividing it into Three:

-   Command Processor Fetcher (CPF), which will fetch packets from memory and send them to the CPG or CPC for further processing.

-   Command Processor Graphics (CPG), which manages and processes commands for the graphics pipe.

-   Command Processor for Compute (CPC), which runs in parallel with the CPG and manages and processes commands for the compute pipe (used by Async Compute).

In the CPG, the Pre-Fetch Parser (PFP) receives the packets and either executes them or sends them to the Micro-Engine (ME) through a FIFO queue. For draws and dispatches, ME will signal the Shader Processing Unit (SPI, unit which handles shader work execution) to initiate the draw/dispatch. After the draw/dispatch completes (meaning last wave is done executing and, for draws specifically, render backend has finished its work), we reach the end of the pipeline.

For CPC, packets will be fetched by the Micro-Engine Compute (MEC), which signals the SPI to initiate the dispatch.

**To help visualize, below is a simplified diagram**

![Graphical user interface, application Description automatically generated](GPUSynchronizationScarlett_01.png)

-   The PFP fetches index buffers data, handles indirect arguments, predication information, and synchronizing with the ME.

-   The ME can trigger flushes, initiate draws/dispatches, and has CPDMA slots to initiate copies.

-   The Constant Engine (CE) is a block inside CPG which has RAM used for storing constants needed by each draw command. It will copy these constants into L2 and then signal the ME when the data is ready (so the ME can stall draw commands until the constants are in place). The ME can also signal the CE when the draws are complete so it can reuse its resources.

-   CP Direct Memory Access (CPDMA) oversees performing copies (from and to memory/registers), and can be triggered by the PFP, ME or MEC. It can copy from and to any virtual memory.

There are also programmable events we can insert that will execute on different parts of the pipeline:

-   End of Shader events (EoS) will run after all waves of the dispatch/draw finish, but won't wait for the render backend to finish (in the fixed pipeline scenario).

-   Bottom of Pipe (BoP) will be when all shader and render backend work is completed but does not give guarantee regarding memory writes.

    -   for compute, Eos and BoP are the same since there is no render backend work.

As stated before, mechanisms are necessary to ensure workloads with memory conflicts do not run in parallel:

-   Fences

    -   Synchronization primitives made of (at least) two packets. The first writes a **reference value** on a memory location. This packet is an event which can either be set to run as an EoS event or as a BoP event. The second packet will be a wait which blocks an engine (either PFP or ME), not allowing subsequent packets to go through, while continuously polling the memory location until the value polled satisfies a compare function. At that point the blocked engine will release and work will be allowed to continue.

-   Partial flush

    -   Partial flushes will make the CP wait until all work related to either vertex, pixel or compute shaders (depending on the packet) is complete. ME will block all subsequent packets until it is signaled by the SPI.

Putting this together in an example: if we wanted to read a resource (on a pixel shader) that was previously written to by a compute dispatch, we can use either mechanism to ensure these operations are done in the correct order (note: we are only dealing with pipelining here, cache coherency is not being examined yet).

-   For the Fence, we would create an EoS fence that writes into memory after the compute work (so the first fence packet would go after the dispatch). And make the second fence packet block on the ME engine until the value in memory is updated (We cannot selectively block stages downstream of the ME, so for this scenario the choice of what engine to block will be either ME or PFP).

-   This can also be handled with a CS partial flush, which will block on ME until it receives the signal that all compute shader work is done before unblocking the engine. The partial flush only requires one packet, vs two for the fence (so it is cheaper in terms of memory operations). But the fence gives more flexibility in terms of what work needs to be waited for while the engine is blocked (since the memory write can happen after a particular dispatch, instead of **all** compute work).

![Shape Description automatically generated](GPUSynchronizationScarlett_02.png) 

The above image shows how work from a producer can overlap with a consumer's if none of these mechanisms is in place.|

### Hardware level synchronization mechanisms available on Xbox Series X&#124;S:

It is useful to know about the packets that are produced by the driver when we use Fences or Partial flushes (or synchronization API like Barriers), since these will show in PIX captures whenever we look into a synchronization event (and more details about each packet bitmask can be seen in the command disassembly tab).

-   **ACQUIRE_MEM**: This packet is used by the driver to ensure a surface is no longer being used (active draw commands) and all caches associated with it are flushed before subsequent operations. It is used by the driver for operations that require both CB and DB draining (all CB/DB work finished) together with cache invalidation for one or more of the following caches (\$K, \$I, L0, L1, L2, LM, CB caches, DB caches), and/or writeback for L2 ([follow this link for caches definitions](#relevant-caches-on-scarlett)). The way it works is first it waits until the memory address in question is no longer referenced by in-flight work, and then it proceeds to flush the caches associated with it. It can block on either PFP or ME (this packet executes at the top of pipe).

-   **RELEASE_MEM**: Allows to insert an event (End of Pipe or End of Shader) on the pipeline. For example, it can be used to update a Fence value, or perform memory operations (cache invalidation/flushes).

-   **WAIT_REG_MEM**: This packet is used to wait until a location in register or memory space satisfies a compare function. It can be used to evaluate fences. The packet allows to define the compare function (for example equal ref checks if the value in memory matches the reference value), and reference is the value we want to compare against. It also defines which engine will wait (PFP, ME or CE), a mask to define which bits to compare, and the poll interval (how often the engine will check the memory/register space, in clock cycles).

-   **EVENT_WRITE**: Allows to insert events into the pipeline. VS, PS and CS partial flushes are of the EVENT_WRITE type.

-   **PFP_SYNC_ME**: Forces the PFP to sync with the ME block. The PFP will forward the packet to the ME and proceed to stall incoming packets until it is released by the ME (ME is done with the work, and the FIFO queue between ME and PFP is empty).

-   **DMA_DATA**: Allows the PFP or ME to tell CP DMA to copy to/from registers or memory (in one atomic packet). The engine asking for the copy (PFP or ME) can optionally wait for results. Can specify if the copy is synchronous or asynchronous.

![A picture](GPUSynchronizationScarlett_03.png) 

The picture above shows the PIX command disassembly view for a Barrier (this view can be added from PIX's layout editor). It is using a RELEASE_MEM packet for doing cache flushes and invalidations (**CACHE_FLUSH_AND_INV_TS_EVENT**), while at the same time writing a 32bit value at the EoP. You can see the address it is writing the value at (**address_lo** and **address_hi**), and the value (**data_lo**, 0x5).

![A picture](GPUSynchronizationScarlett_04.png) 

After this, the following packet is a WAIT_REG_MEM, which will wait until the memory write of the previous packet is done. Expanding it shows the function compare type (**equal_ref**), if its reading into a register or memory (**mem_space,** memory), the value it is expecting (**reference**, 0x5), and the address it is going to read at (**addr_lo** and **addr_hi**). Note these matches with the addresses of the RELEASE_MEM packet.

This Barrier is therefore performing memory operations, followed by a fence to block until those are complete.

<a id="cache-coherency"></a>

## Cache coherency

The above only tells part of the story, since we still need to make sure the memory accesses are being performed correctly. The GPU has a much more complicated memory hierarchy structure than a CPU, given its highly parallel workload. Its many caches are non-coherent, and thus, more needs to be done in terms of synchronization.

Important concepts when discussing caches:

-   Writeback (WB): Operation where a range (or all) the cache lines are written back to main memory (or a cache up the hierarchy).

-   Invalidate: When a cache is invalidated, a range (or all) its cache lines are marked as invalid, and future reads are forwarded to the next cache in the hierarchy to fetch an up-to-date value.

-   Write-through: Writes happen in the cache and are also forwarded to the next level.

-   Dirty bit: If a cache line is marked as dirty, it means the cache has been modified and main memory (and other caches) have an out-of-date copy. A flush (WB) will be needed (and also marking this data as invalid on other caches so they can retrieve the up-to-date value).

The command processor can signal cache flushes at either the top or bottom of the pipe. For example, RELEASE_MEM packets can trigger memory operations (flushes) with a subsequent fence memory write. This guarantees the memory operations are ready before the fence signal occurs. AQUIRE_MEM also triggers memory operations, but these happen at the ToP.

**Below we have a diagram of the caches on Xbox Series X&#124;S GPU**

![Graphical user interface, diagram Description automatically generated](GPUSynchronizationScarlett_05.png)

<a id="relevant-caches-on-scarlett"></a>

### The relevant caches on Xbox Series X&#124;S are

| **Cache Name**  |  **Size**  |  **Where it lives** |  **Description**  |  **Client of** |
|-----------------|------------|---------------------|-------------------|----------------|
| L0/TCP/Vector Cache  |  16KB  |  2 per WGP (Texture Unit)  |  First level cache. Used by vector memory (VMEM) instructions. |  L1  |
| L1  |  128KB  |  1 per Shader Array |  Second level cache.  |  L2 |
| L2  |  5MB (Anaconda) / 2MB (Lockhart) |  1 in GPU  |  Last level of the cache hierarchy.  |  DRAM |
| \$K (constant)  |  16KB  |  1 per WGP  |  Read-only. Used by scalar memory (SMEM) instructions. |  L1 |
| \$I (instruction) |  32KB  |  1 per WGP  |  Read-only cache for shader instructions. |  L1 |
| LM (metadata)  |  8KB per Texture Cache Channel (TCC)  |  L2  |  Metadata cache (read-only). Holds surface metadata. Used for example when reading a compressed surface through a shader. |  L2 |
| CB caches (data/metadata)  |  \~51KB (corresponds to sum of all the cache sizes inside CB) |  2 per Shader Array  |  Holds color info and metadata (CMask, DCC, FMASK).  |  L1 |
| DB caches (data/metadata)  |  \~43KB (corresponds to sum of all the cache sizes inside DB) |  2 per Shader Array  |  Holds depth/stencil data, ZPLanes and metadata (HTILE).  |  L1 |

Also, different caches will have different strategies for when to writeback/invalidate:

| **Caches** |  **Strategy** |
|------------|---------------|
| L0-L1  |  For writes, L0 has a write-through policy. Writes are cached and forwarded to the next cache in the hierarchy. L1 does not cache writes, it forwards them to L2. For reads, due to the non-coherent nature of L0 and L1, and that we don't track resource write history, it is necessary to invalidate L0 and L1 if the previous access **could** have been a write and the next is a read. It's not necessary to invalidate if the transition is read to read. |
| L2  |  For L2 the strategy is to delay flushing as long as possible, which means that we won't WB writes when transitioning out of the cache **if** the access after is going to be using L2. If the prior access (might) not have used L2 and the next access will, it is invalidated.  |
| CB/DB caches  |  CB and DB caches will WB plus Invalidate whenever a resource has stopped using the blocks (transitioning out). For texture copies, we do not know if the copy operation will use CB/DB, so we need to assume the worst case and mark the caches as dirty every access. So, the caches will WB plus invalidate even if there is no transition out. |
| \$K  |  \$K is read-only, so it can't be WB. Invalidated when transitioning from not using the cache to using it. |
| LM  |  LM is read-only, so it can't be WB. Invalidated when transitioning out of a state that could have modified the underlying metadata (CB/DB) or if either access before or after potentially read through it (**only** if the resource has metadata). |

Returning to the example of transitioning from a CS write to a PS read, we can now look at the caches. UAV writes use the L0-L1-L2 and LM caches. SRV also uses the same caches. Since we are transitioning from a write to a read state, L0 and L1 will be invalidated. LM will also be invalidated since the pixel shader could potentially read from it. (LM invalidation will happen **only if** the resource has metadata).