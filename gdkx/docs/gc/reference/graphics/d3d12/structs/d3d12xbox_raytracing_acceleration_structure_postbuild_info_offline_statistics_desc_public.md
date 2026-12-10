---
author: nicom1
title: "D3D12XBOX_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_OFFLINE_STATISTICS_DESC (Xbox Series consoles)"
description: "Describes statistics related to an offline BLAS build."
kindex: D3D12XBOX_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_OFFLINE_STATISTICS_DESC
ms.author: nicomay
ms.topic: reference
edited: 00/00/0000
permissioned-type: secret
---

# D3D12XBOX_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_OFFLINE_STATISTICS_DESC (Xbox Series consoles)  

Describes statistics related to an offline BLAS build.

## Syntax

```cpp
typedef struct D3D12XBOX_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_OFFLINE_STATISTICS_DESC
{
    UINT NumTriangles;
    UINT NumGeometries;
    UINT NumLeaves;
    UINT NumLeafBounds;
    UINT NumFP16Nodes;
    UINT NumFP32Nodes;
    FLOAT TreeSAH;
} D3D12XBOX_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_OFFLINE_STATISTICS_DESC
```

### Members

*NumTriangles*  
Type: UINT

The number of valid source triangles which were built into the BLAS. Inactive or discarded triangles are skipped. Triangles which were split by the offline builder are still counted as a single triangle. Equivalent to summing up the number of unique PrimitiveIndex() values for each GeometryIndex().

*NumGeometries*  
Type: UINT

The number of `D3D12_RAYTRACING_GEOMETRY_DESC`s which were built into the BLAS. Equivalent to the number of unique GeometryIndex() values in the BLAS.

*NumLeaves*  
Type: UINT

The number of leaf nodes. These leaves store up to 2 triangles, sharing 4 vertex positions. A source triangle may be duplicated in more than one leaf node in some cases of triangle splitting. Other cases will affect only *NumLeafBounds*.

*NumLeafBounds*  
Type: UINT

The number of parent node links to leaf nodes. Each parent contains an AABB for the child leaf. This may be higher than *NumLeaves*, as most forms of triangle-splitting convert a source triangle into a single leaf node with multiple parents.

*NumFP16Nodes*  
Type: UINT

The number of interior nodes using 16-bit floating point bounds.

*NumFP32Nodes*  
Type: UINT

The number of interior nodes using 32-bit floating point bounds.

*TreeSAH*  
Type: FLOAT

The computed Surface-Area-Heuristic cost of the BLAS. This is a commonly-used heuristic for BVH traversal performance. SAH attempts to score BVHs by the expected number and type of nodes encountered by a random ray entering and leaving the BVH. In general, high values of SAH indicate slower-to-traverse BLASes and low values of SAH indicate faster-to-traverse BLASes. This should be used as a rough view of object complexity, however it may under or over-report the true cost of traversing a BLAS.

## Remarks

These statistics are intended to be used in content pipelines. On submission of a new mesh by an artist, the content pipeline could run an offline BLAS build, and check statistics against a set of reasonable thresholds. Content which is flagged by this system could be checked by an artist or engineer before being accepted or rejected for inclusion in a game build. This avoids building a large library of content that may require late-in-development changes for raytracing performance.

The *TreeSAH* member gives a rough view of traversal performance, however reasonable thresholds will depend on the complexity of a game's content. SAH values can be visualized in PIX to get a rough view of current min/max SAH values in your scene, and correlated to problematic performance areas. See [PIX BVH Viewer](https://learn.microsoft.com/gaming/gdk/_content/gc/tools-console/xbox-tools-and-apis/pix/gpu/pix-bvh-viewer).

For other fields, the ratios may be more useful than raw values. For instance, *NumTriangles* / *NumLeaves* maxes out at 2 triangles per leaf. For ratios approaching 1 triangle per leaf, or less than 1 triangle per leaf, there may be issues with the content's index buffers, or you may need to alter the offline build flags and parameters to more aggressively join triangles into quads. See [BVH Builders](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/rt/rt-bvhbuilders) for more information and related links about altering BVH build parameters.

These statistics can be collected via the postbuild info parameters in the BVH build APIs when building BVHs offline. Additionally, statistics for runtime BVHs, or offline BVHs already present in memory can be gathered via [QueryBVHStatsCPUX](../../d3d12_xs/interfaces/ID3D12Device11/methods/id3d12device11_querybvhstatscpux.md).

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

