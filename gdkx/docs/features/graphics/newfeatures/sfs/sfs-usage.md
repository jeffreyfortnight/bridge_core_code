---
author: sdgmiller
title: "Sampler Feedback for Streaming (SFS) usage example"
description: "Provides a sample project demonstration for using Sampler Feedback for Streaming (SFS)."
kindex:
- SFS, Usage Example
- Sampler Feedback, Usage Example
ms.author: mattlee
ms.topic: article
edited: 05/13/2024
ms.date: '08/01/2022'
permissioned-type: private
---

# Sampler Feedback for Streaming (SFS) usage example

A sample project entitled [Streaming](../gdk-dev\development-downloads/gdk-samples-list.md) demonstrates the usage of Sampler Feedback APIs for texture streaming. It uses Direct3D 12 standard and extension APIs to create MinMip feedback map resources and unordered access views, and MinMip map resources, shader resource views, and samplers.

The sample includes two builds for different platforms: Microsoft Game Development Kit (GDK) for Xbox Series X&#124;S and a desktop Windows build. Only the Xbox Series X&#124;S build uses the new Sampler Feedback Direct3D 12 APIs. The other platforms emulate Sampler Feedback by using existing Direct3D 12 functionality. A future release of the sample will support the new Sampler Feedback APIs present in the spring 2020 release of Windows.

A content generation tool is also present, and it must be built and executed on a desktop PC to generate the tiled texture data files used in the sample.

For the initial release, the content generation tool (ContentTool) must be run on a desktop PC with a Direct3D feature level 12_0 GPU present. In a future release, this will be relaxed to feature level 11_0. The desktop build of the Streaming sample requires a feature level 11_0 GPU with tiled resources tier 2 support.

### Building the streaming sample and content tool

To build the sample, ensure that you have an updated Visual Studio 2017 development environment, have the 1911 GDK installed, and have the 17134 or newer Windows SDK installed. All the required Visual Studio features will request to install automatically upon opening the solution if they aren't already present.
Open the solution (Streaming\Streaming.sln) and rebuild the solution. The release and profile builds are much faster than the debug builds, but the debug build allows for Direct3D 12 API validation by using the debug layer.

### Creating and deploying texture content

Build the release build of ContentTool. Run it with the following command line:

contenttool.exe 64 8192 c:\temp

The "c:\temp" parameter can be replaced with any other suitable temp directory location. These options will generate 64 diffuse-normal-specular sets of 8192 &#215; 8192 mipmapped tiled textures, adding up to approximately 10 GB of content. ContentTool will consume a large amount of memory during texture creation. We recommend running on a system with at least 16 GB of memory.

Copy the texture content generated from ContentTool (.trimg and .trdata files) to a "streamingtextures" subdirectory within the layout of the Streaming sample, and deploy.

For the Universal Windows Platform (UWP) build of the Streaming devtest, the texture files must be deployed to a temp directory location for the package. Deploy the UWP build of the Streaming app without content and run it once. The sample will start up and display a message about missing texture content and open a File Explorer window to a location within the app's temp directory. Copy the texture data files to a "streamingtextures" subdirectory of that temp directory.

After the content is successfully deployed, the sample should start up to show a grid of colored cubes, similar to the following image.

![Screenshot of the UWP build of the Streaming sample, displaying texture content generated from ContentTool](sf-streaming-screenshot.png)

### Controls and usage

The sample was designed for use with an Xbox controller. For the desktop build of the sample, we recommend attaching an Xbox controller to your development PC. If that isn't possible, there are also keyboard and mouse controls available as detailed in the following table.

<table>
<tr><th>Action</th><th>Xbox controller</th><th>Keyboard and mouse</th></tr>
<tr><td>Rotate camera angle</td><td>Right stick</td><td>Hold left mouse button and move the mouse</td></tr>
<tr><td>Move camera</td><td>Left stick</td><td>W, A, S, D</td></tr>
<tr><td>Move camera faster (hold)</td><td>Right bumper</td><td>Left shift</td></tr>
<tr><td>Navigate settings menu</td><td>Directional pad up/down</td><td>Arrow keys up/down</td></tr>
<tr><td>Change settings in menu and navigate to submenus</td><td>Directional pad left/right, A</td><td>Arrow keys left/right, A</td></tr>
<tr><td>Cycle camera between predefined positions</td><td>Y</td><td>Y</td></tr>
<tr><td>Toggle automatic camera movement along a repeating path through the scene</td><td>B</td><td>B</td></tr>
<tr><td>Toggle between 0.7 percent and 100 percent feedback stochastic fraction</td><td>X</td><td>X</td></tr>
<tr><td>Reload all tiles</td><td>Menu</td><td>Home</td></tr>
<tr><td>Terminate app</td><td>View</td><td>Esc</td></tr>
</table>

### Debug options and views

1. The render modes can be cycled with the first menu option. The scene shader complexity can be increased from one layer (diffuse-normal-specular) to three layers (three each of diffuse-normal-specular). Additionally, the MinMip map can be overlaid on the scene geometry.
2. The streaming statistics are enabled by default and can be switched in the Streaming Debug Views menu. Streaming statistics include real-time counters of the number of tiles in flight, the total virtual size of all textures, the capacity and occupancy of the tile pool, latency statistics, bottlenecks, and per-mip residency/ever-accessed statistics.
3. Individual streaming textures can be examined, including the primary (tiled resource) texture and its associated MinMip and MinMip feedback maps. Simply enable Debug Texture Mode in the Streaming Debug Views menu, and use the camera controls to aim the targeting reticle at a scene object. Its texture is shown and is selectable between first layer diffuse, normal, or specular maps.
4. The CPU timings for the various streaming subsystems can be enabled in the Streaming Debug Views menu.

### Overview of the streaming engine

The texture streaming engine in the Streaming sample is designed for streaming of individual 64 KB tiles. The tiles are stored in memory in a single tile pool (an ID3D12Heap object) with a size of 512 MB by default. Any number of tiled textures can be instantiated in the texture streaming engine, only limited by the maximum size of the descriptor heaps that track the shader resource views and unordered access views of the tiled texture resources and their associated MinMip and MinMip feedback maps.

The following diagram represents the cycle of operations for an individual tiled texture in the texture streaming engine.

![A flowchart that represents the cycle of operations, grouped by GPU and CPU work, performed for an individual tiled texture in the texture streaming engine](sf-streaming-dataflow.png)

The cycle of operations repeats every frame. However, for any individual tile, completing the cycle takes more than one frame.
Also note that the streaming engine's implementation is primarily single threaded, apart from the asynchronous file IO to load tile data from the hard drive. This approach maximizes readability and flexibility of the system. More aggressive threading and optimization would greatly reduce latency but makes the code harder to understand.

#### Tiled texture creation and scene graph setup

When a tiled texture is created in the streaming engine, the following three resources are created.

1. The tiled texture itself, via the `ID3D12Device::CreateReservedResource` API.
2. A small MinMip map, created by using the dimensions of the tiled texture divided by the dimensions of a single 64 KB tile in that format. For example, an 8192 &#215; 8192 tiled texture with the BC1 format would result in a MinMip map with 16 &#215; 32 texels, because a 64 KB tile in BC1 has 512 &#215; 256 dimensions.
3. A small MinMip feedback map, with the same dimensions as the MinMip map.

Shader resource view (SRV) descriptors are created for the tiled texture and MinMip map, and an unordered access view (UAV) descriptor is created for the MinMip feedback map by using the `ID3D12Device8::CreateSamplerFeedbackUnorderedAccessViewX` API.

For efficiency, the MinMip feedback maps aren't created as individual resources. Instead, they're created as suballocated slices of a larger Texture2DArray opaque resource created via the `ID3D12Device8::CreatePlacedResource1` API. This strategy is possible because many MinMip feedback maps share the same dimensions. Creating them as a larger texture array ensures the most efficient memory packing layout for the hardware, and additionally ensures that the MinMip feedback maps are contiguous in memory, allowing for very efficient bulk clearing and transcoding.

The scene graph holds the GPU-visible descriptors, which are arranged in per-object ordering. When scene objects are instantiated along with their associated materials (selections of tiled textures), the descriptors are copied from the streaming engine's descriptor heap into the scene graph's GPU-visible descriptor heap.

At tiled-texture creation time, the packed mip tail (all mip levels smaller than the 64 KB tile size) is loaded from the hard drive, mapped into the tiled texture, and the MinMip map is cleared with the value of the first packed mip level.

#### Scene rendering and sampler feedback

Before the scene is rendered, all feedback maps in the system are bulk cleared to the maximum possible value in a feedback map&mdash;a binary value of 0xFF, or 31.875 in the 5.3 unsigned fixed encoding.

During scene rendering, the MinMip map is sampled to produce a level of detail (LOD) clamp value, and then the tiled texture is sampled with that clamp value applied. Separately, sampler feedback is gathered against the tiled texture and written to the MinMip feedback map, without the LOD clamp applied. Sampler feedback is performed by using a high-level shader language (HLSL) function, `FeedbackTexture2D::WriteSamplerFeedback`.

The sampler feedback data is highly redundant. The screen coverage of any particular 64 KB tile is guaranteed to be rather large for objects that are reasonably close to the camera. Therefore, the scene shader only executes 1/128 (0.7 percent) of the sampler feedback operations by default.

#### Sampler feedback data readback and analysis

Each frame that the CPU reads back sampler feedback data to determines what tiles need to be loaded next. First, the compute shader is used to bulk copy the sampler feedback data from the GPU-writable feedback array texture resources into CPU-readable placed footprints. Next, CPU code iterates through each texel of the MinMip feedback maps. For each texel, the MinMip feedback value is compared against the tile database to determine if the required tile for that location, within that mip level, for that texture is present. If the tile isn't present, a tile tracking entry is created for that tile and added to the "Seen Tiles" queue. If the tile is already present, it's marked with a current timestamp.

After the MinMip feedback maps are processed, the "Seen Tiles" list is sorted by LOD level, and some tiles are queued for loading from the hard drive, starting with the largest LOD levels. Before a tile is loaded, temporary storage for the compressed tile data must be allocated, as well as a destination location within the tile pool. Availability of temporary storage and tile pool storage is the primary gating factor for how many tiles can be loaded at once.

After a tile is queued for loading, an asynchronous Win32 file IO operation is initiated to load the tile. Upon completion, several frames later, the data is decompressed into a decompressed staging location. In parallel to file loading and decompression, the tile is also queued for mapping into the tiled resource on the GPU via the `ID3D12CommandQueue::UpdateTileMappings` API. Tile loading and mapping for any particular tile can take several frames to complete.

#### Tile completion and age out to MinMip Map updates

For each frame, the streaming engine monitors various queues for tile loading and decompression completion, as well as tile mapping completion. Tiles that have completed loading, decompressing, and mapping are placed into a "Complete Tiles" list and are now ready to be exposed to scene rendering via an update to the MinMip map. These updates are queued and performed in a CPU staging copy of each MinMip map, and then transferred to the GPU-readable MinMip maps via a texture copy by using `ID3D12GraphicsCommandList::CopyTextureRegion`.

The "Complete Tiles" list is also sorted by time stamp for each frame. Any tiles with a time stamp older than a certain threshold (two seconds) are considered aged out, and marked for unmapping and deletion. Unmapped tiles also result in updates to the MinMip map, which are queued and processed with the MinMip map updates for newly loaded tiles.

### Features and optimizations not yet implemented

This sample illustrates just one particular approach to using Sampler Feedback for texture streaming. Different tradeoffs of CPU versus GPU computation, computation versus memory footprint, and precision versus perceived visual results would lead to different implementations. The following notes discuss some of these tradeoffs.

#### Feedback analysis by using GPU compute

The current implementation uses CPU readback of feedback data, analyzed against a database of currently known tiles in a hash table, to compute lists of tiles to be streamed in and aged out. This work could also be done on the GPU, by building a GPU-friendly data structure of known tiles. A compute shader would run each frame, diffing the feedback data against the currently loaded set of tiles. The compute shader would generate lists of tiles to load and unload each frame. The CPU would then work only against that greatly reduced set of data, compared to looking at the entire set of feedback data per frame.

#### Feedback map resolution

Feedback map dimensions can be chosen as any power-of-two fraction of the size of the tiled texture (individually chosen per U, V, W dimensions). Currently, the sample uses the dimensions of a 64 KB tile, but this requires the feedback map analysis work to scale with the total number of tiles that can be mapped in all resources, which can quickly reach into the hundreds of thousands of tiles. Choosing the feedback map dimensions to represent 2 &#215; 2 64 KB tiles in mip 0 would reduce the analysis work by 75 percent, and possibly not greatly affect visual results.

#### Feedback map sharing among several tiled textures

The scene rendering shaders use three textures mapped to the same UV coordinates: diffuse, normal, and specular. Sampler feedback captured against one of those textures (that is, just the diffuse map) can easily be extrapolated to make the same streaming decisions against the other textures in the set, even if those other textures have different tile sizes or texture dimensions. Making this change would reduce the feedback map analysis work by 66 percent in this case. Furthermore, hard drive IO operations could be optimized by packing tiles from the set of textures together, so that loading one tile from each of diffuse, normal, and specular at the same time could be done in a single IO request. A future update to the sample will include this optimization.


## See also

[Sampler Feedback overview (preview)](sf-overview.md)

