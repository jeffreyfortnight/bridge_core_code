---
author: sdgmiller
title: "Raytracing hardware design"
description: "Describes the custom-designed Xbox Series X&#124;S GPU hardware features that implement raytracing."
kindex:
- DXR, Hardware Design
- Raytracing, Hardware Design
- XDXR, Hardware Design
ms.author: adamile
ms.topic: article
edited: 02/21/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Raytracing hardware design

Built directly into every Workgroup Processor (WGP) on the Xbox Series consoles is powerful fixed-function hardware designed to accelerate the process of performing ray traversal through bounding volume hierarchy (BVH) acceleration structures.

Each texture data block (TD) is capable of performing four ray/axis-aligned bounding box (AABB) intersection tests per clock or one ray/triangle intersection test per clock. The number of TD blocks for the Xbox Series consoles is 20 (for Xbox Series S)and 56 (for Xbox Series X). This corresponds to the following "peak" rates of intersection testing as shown in the following tables.

| Console | Peak ray/AABB intersection test rate |
|---|---|
| Xbox Series S | 1563 MHz &#215; 10 WGPs &#215; 2 TDs per WGP &#215; 4 AABBs per query = *125.0 gigaray/AABB tests per second* |
| Xbox Series X | 1825MHz &#215; 26 WGPs &#215; 2 TDs per WGP &#215; 4 AABBs per query = *379.6 gigaray/AABB tests per second* |

| Console | Peak ray/triangle intersection test rate |
|---|---|
| Xbox Series S | 1563 MHz &#215; 10 WGPs &#215; 2 TDs per WGP &#215; 1 triangle per query = *31.26 gigaray/triangle tests per second* |
| Xbox Series X | 1825 MHz &#215; 26 WGPs &#215; 2 TDs per WGP &#215; 1 triangle per query = *94.9 gigaray/triangle tests per second* |

Access to the TD's raytracing functionality is very similar to the means by which texture sampling and filtering is performed today.

Two new instructions have been added to the GPU's instruction set.

1. image_bvh_intersect_ray
2. image_bvh64_intersect_ray

These instructions differ only in the width of the address taken as input&mdash;32 bit in the case of image_bvh_intersect_ray and 64 bit for image_bvh64_intersect_ray. The 32-bit version of the instruction can address BVHs up to 32 GB in size, so in most cases, it's unlikely that the "bvh64" version will need to be used.

The inputs to the image_bvh_intersect_ray instruction are as follows: image_bvh_intersect_ray vgpr_output[4], vgpr_input[11], and sgpr_resource[4].

The 11 Vector General-Purpose Registers (VGPRs) as input are as shown in the following table.

| VGPR index | Data | Description |
|---|---|
| 0 | node_pointer (u32) | Bits 2:0 specify which type of ray-intersection test is being requested (see the following). Bits 31:3 are a 29-bit address, which is 64-byte aligned; for example, 0 = 0x0, 1 = 0x40, and 2 = 0x80, relative to the BVH base address. |
| 1 | ray_extent (f32) | The maximum distance (usually called "t") that hits are allowed to occur at. Any potential intersections at a distance greater than ray_extent isn't considered a hit, and a "miss" is returned instead. |
| 2 | ray_origin.x (f32) | The x-coordinate of the ray's starting position. |
| 3 | ray_origin.y (f32) | The y-coordinate of the ray's starting position. |
| 4 | ray_origin.z (f32) | The z-coordinate of the ray's starting position. |
| 5 | ray_direction.x (f32) | The x-component of the ray's direction. |
| 6 | ray_direction.y (f32) | The y-component of the ray's direction. |
| 7 | ray_direction.z (f32) | The z-component of the ray's direction. |
| 8 | ray_inverse_direction.x (f32) | The inverse of the x-component of the ray's direction. Infinities are valid if the directional component in that axis is 0.0f. |
| 9 | ray_inverse_direction.y (f32) | The inverse of the y-component of the ray's direction. Infinities are valid if the directional component in that axis is 0.0f. |
| 10 | ray_inverse_direction.z (f32) | The inverse of the z-component of the ray's direction. Infinities are valid if the directional component in that axis is 0.0f. |

Because the 29-bit address in node_pointer is effectively in multiples of 64-bytes, this is why the 32-bit version of image_bvh_intersect_ray can address BVHs up to 32 GB in size.

An alternative "A16" encoding is also available where ray_direction and ray_inverse_direction are encoded as float16. This can be accessed by passing ray_direction and ray_inverse_direction as float16_t3 to the image_bvh_intersect_ray or image_bvh64_intersect_ray intrinsics. We have not found this to be a performance improvement in our traversal implementation.

The purpose of the four output VGPRs is discussed as follows and varies, depending on which node type is being queried.

### BVH descriptor

The BVH texture descriptor is 128 bits and is laid out as shown in the following table.

| Field | Bits | Size | Data |
|---|---|
| BVH base address | 39:0 | 40 | Base address of the BVH: 256-byte&ndash;aligned. For example, 0 = 0x0, 1 = 0x100, and 2 = 0x200. |
| Unused | 54:40 | 15 | Must be zero. |
| Box growing amount | 62:55 | 8 | Number of ULPs to be added during a ray-box test, encoded as an unsigned integer. |
| Box sorting enabled | 63 | 1 | Whether the ray/AABB test results need to be sorted. |
| Size | 105:64 | 42 | Number of BVH nodes minus 1 in the BVH. Enforces bounds checking on access. |
| Unused | 119:106 | 17 | Must be zero. |
| Triangle Return Mode | 120 | 1 | 0: Triangle Return Mode 0. 1: Triangle Return Mode 1. More information in later section. |
| Unused | 122:121 | 2 | Must be zero. |
| Big pages | 123 | 1 | Indicates that all memory pages used are less than or equal to 64 KB. Because the Xbox driver doesn't support page sizes less than 64 KB for GPU access, this must always be 1. |
| Type | 127:124 | 4 | Must be set to 0x8. |

## BVH node types

The ray-intersection instruction previously described doesn't take the geometry (AABBs or triangles) as an input via VGPRs. Instead, a 32-bit address ("node_pointer") specifies which node in the BVH to perform intersection testing against. The benefit of this approach is that the memory operation and the intersection testing can be fused together in one operation by the TD. With the largest node being 128 bytes in size, the alternative approach would have been to load, store, and transmit 32 VGPRs worth of additional "geometry" payload along with the 11 VGPRs already used for ray data. Occupancy would have been severely affected by needing up to 43 VGPRs worth of input to an image_bvh_intersect_ray instruction.

Consequently, there are three prescribed formats of BVH node natively understood by the hardware. 

1. FP16 AABB node (storing 4 AABBs): 64 bytes
2. FP32 AABB node (storing 4 AABBs): 128 bytes
3. Triangle node (storing up to 4 triangles): 64 bytes

All three node types must be 64-byte&ndash;aligned.

### Triangle Node format (node type 0, 1, 2 and 3)

> [!NOTE]
> The following section is accurate to the hardware support, however a decision was made in XDXR to only make use of two triangles per leaf node, and store metadata in the remaining entries._

The Triangle Node format stores five vertices that are implicitly connected to form up to 4 triangles. The implicit connectivity between V0, V1, V2, V3, and V4 is non-configurable and is as follows.

1. Triangle 0: { V0, V1, V2 }
2. Triangle 1: { V1, V3, V2 }
3. Triangle 2: { V2, V3, V4 }
4. Triangle 3: { V2, V4, V0 }

![Diagram of a Triangle Node, showing five vertices implicitly connected to form four triangles.](rt-trianglenode.png)

| Bytes | Data |
|---|---|
| 11:0 | V0.xyz (3xfloat32) |
| 23:12 | V1.xyz (3xfloat32) |
| 35:24 | V2.xyz (3xfloat32) |
| 47:36 | V3.xyz (3xfloat32) |
| 59:48 | V4.xyz (3xfloat32) |
| 63:60 | Triangle ID (u32) |

The TD will perform a ray/triangle intersection test against only one of the four triangles stored within the node&mdash;this differs from the behavior of ray/AABB testing where all four AABBs are tested. Which of the four triangles to be intersection-tested against is specified by the lowest 3 bits of the "node_pointer" when invoking image_bvh_intersect_ray. Those values are shown in the following table.

| Value | Node Type |
|---|---|
| 0 | Ray/triangle intersection test against triangle 0 |
| 1 | Ray/triangle intersection test against triangle 1 |
| 2 | Ray/triangle intersection test against triangle 2 |
| 3 | Ray/triangle intersection test against triangle 3 |
| 4 | Ray/AABB intersection test against four FP16 AABBs |
| 5 | Ray/AABB intersection test against four FP32 AABBs |
| 6 | Reserved |
| 7 | Reserved |

#### Intersection return data

When "Triangle Return Mode" in the BVH descriptor is set to 0, the four VGPRs returned contain the data as shown in the following table.

| VGPR | Data | Description |
| ---- | ---- | ----------- |
| 0 | t_num (f32) | The numerator for the "t" distance to the intersection. |
| 1 | t_denom (f32) | The denominator for the "t" distance to the intersection. The hit distance is calculated as t_num/t_denom. |
| 2 | triangle_id (u32) | Returns the triangle ID from the node (63:60) plus the index of the triangle being tested (0-3). |
| 3 | hit_status (u32) | Returns a Boolean, indicating whether the ray hit the triangle. 0 = Miss, 1 = Hit. |

When "Triangle Return Mode" in the BVH descriptor is set to 1, the four VGPRs returned contain the data as shown in the following table.

| VGPR | Data | Description |
| ---- | ---- | ----------- |
| 0 | t_num (f32) | The numerator for the "t" distance to the intersection. |
| 1 | t_denom (f32) | The denominator for the "t" distance to the intersection. The hit distance is calculated as t_num/t_denom. |
| 2 | i_num (u32) | The numerator for the "I" value needed for barycentric interpolation. Must be divided by t_denom to compute the actual "I" value. |
| 3 | j_num (u32) | The numerator for the "J" value needed for barycentric interpolation. Must be divided by t_denom to compute the actual "J" value. |

Hit status can be inferred by calculating whether (t_num/t_denom) is less than the ray_extent.

In Triangle Return Mode 1, the "triangle_id" field of the BVH node is used to remap the order of the vertices as they were stored in the triangle node versus the order they were provided to the BVH builder. For example, given the following index buffer, this four-triangle/five-vertex sequence is compatible with being stored in a single triangle node (where 0 = V0, 1 = V1, 2 = V2, 3 = V3, and 4 = V4). 

{ 0, 1, 2 },
{ 3, 2, 1 },
{ 4, 2, 3 },
{ 2, 4, 0 },

However, the second and third triangles are rotations of the implicit ordering that's defined by the hardware. The common vertex (V2) is the 3rd vertex in triangle 1 as defined by the hardware (V1,V3,V2) but is specified second in the input index buffer. The consequence is that the "I" and "J" barycentric coordinates must be relative to the input in the index buffer {3, 2, 1}, not the implicit ordering for triangle 1 in the hardware {1, 3, 2}. 

To mitigate this problem, bytes 63:60 in the triangle node instead define 4 sets of "remap" bits that tells the hardware which of the 3 vertices in the triangle the I and J barycentric coordinates should be relative to. The interpretation of bytes 63:60 for this purpose is shown in the following table.

| Field | Bits | Size | Data |
|---|---|
| Triangle 0, "I" source vertex | 1:0 | 2 | 0: "I" is the barycentric weight of *V0*. 1: "I" is the barycentric weight of *V1*. 2: "I" is the barycentric weight of *V2*. 3: Unused. |
| Triangle 0, "J" source vertex | 3:2 | 2 | 0: "J" is the barycentric weight of *V0*. 1: "J" is the barycentric weight of *V1*. 2: "J" is the barycentric weight of *V2*. 3: Unused. |
| Unused | 7:4 | 4 | 4 bits of free space. Can be used for any purpose, it doesn't need any specific value. |
| Triangle 1, "I" source vertex | 9:8 | 2 | 0: "I" is the barycentric weight of *V1*. 1: "I" is the barycentric weight of *V3*. 2: "I" is the barycentric weight of *V2*. 3: Unused. |
| Triangle 1, "J" source vertex | 11:10 | 2 | 0: "J" is the barycentric weight of *V1*. 1: "J" is the barycentric weight of *V3*. 2: "J" is the barycentric weight of *V2*. 3: Unused. |
| Unused | 15:12 | 4 | 4 bits of free space. Can be used for any purpose, it doesn't need any specific value. |
| Triangle 2, "I" source vertex | 17:16 | 2 | 0: "I" is the barycentric weight of *V2*. 1: "I" is the barycentric weight of *V3*. 2: "I" is the barycentric weight of *V4*. 3: Unused. |
| Triangle 2, "J" source vertex | 19:18 | 2 | 0: "J" is the barycentric weight of *V2*. 1: "J" is the barycentric weight of *V3*. 2: "J" is the barycentric weight of *V4*. 3: Unused. |
| Unused | 23:20 | 4 | 4 bits of free space. Can be used for any purpose, it doesn't need any specific value. |
| Triangle 3, "I" source vertex | 25:24 | 2 | 0: "I" is the barycentric weight of *V2*. 1: "I" is the barycentric weight of *V4*. 2: "I" is the barycentric weight of *V0*. 3: Unused. |
| Triangle 3, "J" source vertex | 27:26 | 2 | 0: "J" is the barycentric weight of *V2*. 1: "J" is the barycentric weight of *V4*. 2: "J" is the barycentric weight of *V0*. 3: Unused. |
| Unused | 31:28 | 4 | 4 bits of free space. Can be used for any purpose, it doesn't need any specific value. |

With the triangle_id bits used for the purposes of remapping barycentric coordinates to the required vertices, triangle_id bits can no longer be used to store a base triangle ID. Because having an available triangle ID is often necessary for further shading calculations (for example, fetching vertex/primitive data such as Texture Coordinates (UVs) and Normals), this data will need to be stored in a separate structure and fetched manually.

### FP16 AABB node format (node type 4)

| Bytes | Data |
|---|---|
| 3:0 | Child node pointer 0 (u32) |
| 7:4 | Child node pointer 1 (u32) |
| 11:8 | Child node pointer 2 (u32) |
| 15:12 | Child node pointer 3 (u32) |
| 21:16 | Bounding box 0 - minimum xyz (3xfloat16) |
| 27:22 | Bounding box 0 - maximum xyz (3xfloat16) |
| 33:28 | Bounding box 1 - minimum xyz (3xfloat16) |
| 39:34 | Bounding box 1 - maximum xyz (3xfloat16) |
| 45:40 | Bounding box 2 - minimum xyz (3xfloat16) |
| 51:46 | Bounding box 2 - maximum xyz (3xfloat16) |
| 57:52 | Bounding box 3 - minimum xyz (3xfloat16) |
| 63:58 | Bounding box 3 - maximum xyz (3xfloat16) |

### FP32 AABB node format (node type 5)

| Bytes | Data |
|---|---|
| 3:0 | Child node pointer 0 (u32) |
| 7:4 | Child node pointer 1 (u32) |
| 11:8 | Child node pointer 2 (u32) |
| 15:12 | Child node pointer 3 (u32) |
| 27:16 | Bounding box 0 - minimum xyz (3xfloat32) |
| 39:28 | Bounding box 0 - maximum xyz (3xfloat32) |
| 51:40 | Bounding box 1 - minimum xyz (3xfloat32) |
| 63:52 | Bounding box 1 - maximum xyz (3xfloat32) |
| 75:64 | Bounding box 2 - minimum xyz (3xfloat32) |
| 87:76 | Bounding box 2 - maximum xyz (3xfloat32) |
| 99:88 | Bounding box 3 - minimum xyz (3xfloat32) |
| 111:100 | Bounding box 3 - maximum xyz (3xfloat32) |
| 127:112 | 16 bytes of free space. Can be used for any purpose, it doesn't need any specific value. |

#### FP16 and FP32 AABB intersection return data

If "Box Sorting Enabled" in the BVH descriptor is set to 0, the following table describes the 4 VGPRs returned and their purpose.

| VGPR | Data | Description |
| ---- | ---- | ----------- |
| 0 | Child node pointer 0 (u32) | Returns child node pointer 0 if hit. Returns 0xFFFFFFFF if missed. |
| 1 | Child node pointer 1 (u32) | Returns child node pointer 1 if hit. Returns 0xFFFFFFFF if missed. |
| 2 | Child node pointer 2 (u32) | Returns child node pointer 2 if hit. Returns 0xFFFFFFFF if missed. |
| 3 | Child node pointer 3 (u32) | Returns child node pointer 3 if hit. Returns 0xFFFFFFFF if missed. |

If "Box Sorting Enabled" in the BVH descriptor is set to 1, the following table describes the 4 VGPRs returned and their purpose.

| VGPR | Data | Description |
| ---- | ---- | ----------- |
| 0 | Closest child node pointer hit (u32) | Returns the child node pointer corresponding to the closest of the four boxes hit. Returns 0xFFFFFFFF if all four boxes were missed. |
| 1 | Second closest child node pointer hit (u32) | Returns the child node pointer corresponding to the second closest of the four boxes hit. Returns 0xFFFFFFFF if less than or equal to one box was hit.  |
| 2 | Third closest child node pointer hit (u32) | Returns the child node pointer corresponding to the third closest of the four boxes hit. Returns 0xFFFFFFFF if less than or equal to two boxes were hit. |
| 3 | Fourth closest child node pointer hit (u32) | Returns the child node pointer corresponding to the fourth closest of the four boxes hit. Returns 0xFFFFFFFF if less than or equal to three boxes were hit. |

## Additional information

* There is *no* requirement that all active threads in a wave request either the same node address or the same node type for intersection. Some threads can request ray/triangle intersection testing, while others do FP16 or FP32 AABB intersection testing in the same instruction.
* All operations performed within the TD are done by using single-precision floating point.
* All ray/AABB and ray/triangle intersection testing is watertight.
* Inactive lanes can largely be considered "free" and don't cost cycles within the TD. A lane can be made inactive by doing the following:
  * Using the exec mask (that is, flow control)
  * Setting any component of the following to NaN: ray direction, ray inverse direction, ray origin, and ray extent
  * Setting any component of the following to Inf: ray origin

## See also

[Raytracing (and DXR) overview](rt-overview.md)