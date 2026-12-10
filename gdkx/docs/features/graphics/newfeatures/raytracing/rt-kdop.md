---
author: jstanard
title: "XDXR k-DOP Optimization"
description: "XDXR implements a scalable technique called an \"apex point map\" to mitigate the performance impact of rotating instances."
kindex:
- XDXR k-DOP Optimization
- k-DOP optimization, XDXR
- optimization, XDXR k-DOP
ms.topic: article
permissioned-type: private
ms.date: 11/07/2023
---

# XDXR k-DOP Support for Tighter Instance AABBs  

## Introduction  

Every bottom level acceleration structure (BLAS) has an AABB stored in the root that bounds the entire BLAS. This AABB is in the same space as the geometry, i.e. object-space. When inserting an instance of a BLAS into a top level acceleration structure (TLAS), the bounds of the instance must be determined in world-space. The naïve approach is to transform the object-space AABB corners to world-space and form a new AABB. If there is any rotation in the transform, this will inflate the AABB in world-space, increasing its surface area, resulting in more false positive intersections. The ground truth world-space AABB would require transforming every vertex contained in the BLAS to world-space and bounding that. This is not practical, especially at runtime.

There is a compromise that can improve the fit of the world-space AABB without nearly as much runtime cost as the ground truth approach. It requires pre-constructing a convex hull-a lattice of points-that bounds the BLAS. Rather than rotating an AABB from object-space to world-space, we can rotate this lattice and find its bounds in world-space. The more refined is the lattice, the closer to ground truth we can make the instance's world-space AABB.

## k-DOP  

A k-DOP is a 'k' dimensional discrete oriented polytope. This is a generalized bounding volume with 'k' bounding planes. Axis-aligned bounding boxes (AABBs) and oriented bounding boxes (OBBs) are examples of 6-DOPs, formed by three bounding slabs (pairs of bounding planes). An icosahedron (20-sided die) is an example of a 20-DOP.

## Apex Point Map  

If the k-DOP represents the flat sides of a bounding mesh, the apex points are its vertices. The apex point map refers to a method for looking up the apex point in any given direction. It is called an "apex" point because it is an extreme point on the bounding volume. 

## Implementation  

We will apply the concepts of the k-DOP and Apex Point Map to generate a tightly fitting convex hull to act as a bounding volume. Rather than transforming all the hull vertices to world-space, we will project the basis vectors into the apex point map to get the extreme points in those directions. We only need to transform these six points because they are the most extreme points in the X, Y, and Z axes of world space.

XDXR first builds the k-DOP in scratch memory. This is similar to forming an AABB. For each plane in the k-DOP, every vertex is projected onto its normal, and the maximum distance from the origin is computed. The normal and the distance define the bounding plane. The k-DOP plane normals should ideally be evenly distributed on the unit sphere, but for convenience and for ease of generating a lookup table, instead we take points on the surface of a cube to form normal vectors. The cube faces are tessellated into NxN square cells, where N is the tessellation factor. (Note that N=1 is equivalent to an AABB.) The size of the k-DOP (as of June 2022 GDK) can be computed from the tessellation factor. The number of vertices on one side of the tessellated cube is (N+1)<sup>2</sup>.

`SizeOfKDOP = (N + 1) * (N + 1) * 6 * sizeof(float)`

Once the k-DOP has been constructed, we can form the apex points for the regions bounded by three plane normals. Remember that the k-DOP planes are like the sides of a polyhedron, and the apex points are its vertices. To find each apex point, we intersect three planes. Each square tessellated region has four planes and, therefore, two apex points. Each side of the tessellated cube has 2*N<sup>2</sup> apex points.

`SizeOfAPM = (2 * N * N) * 6 * sizeof(float3)`

Note:  Only the apex point map is retained in the final BLAS. The k-DOP is not needed by the runtime.

## Summary  

World-space instance AABBs may be overly conservative when rotation is applied by the instance transform. This will increase the surface area of the AABB relative to the ground truth. This, in turn, has a negative performance impact by increasing false positive ray intersections. XDXR implements a scalable technique called an "apex point map" to mitigate the performance impact of rotating instances. It works by precomputing apex points in various directions that can be used to generate tighter rotated bounds. While the apex point map requires additional BVH storage, it can scale with the complexity of the BLAS, increasing memory by a relatively small amount of the total.

It is apparent that increasing the tessellation factor is a tradeoff for more precise bounds at an increase in memory size. It is also notable that the cost to build the k-DOP goes up with tessellation and is O(n<sup>2</sup>). This non-trivial cost must be paid at runtime when updating the BLAS. It might be recommended to use a small N for updateable BLASes or omit the apex point map altogether. For large, static, offline-built BLASes, a tessellation factor proportional to the complexity of the geometry could be useful. An initial guess would suggest values between 2 and 8. The upper limit is 15.

## References  
[https://research.nvidia.com/publication/2015-06_apex-point-map-constant-time-bounding-plane-approximation](https://research.nvidia.com/publication/2015-06_apex-point-map-constant-time-bounding-plane-approximation)