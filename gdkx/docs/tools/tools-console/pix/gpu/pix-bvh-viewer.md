---
author: nicom1
title: "PIX BVH viewer"
description: "Closer look at the PIX BVH viewer."
kindex:
- PIX, BVH Viewer
- PIX, BVH Viewing
ms.author: nicomay
ms.topic: article
edited: 02/13/2023
ms.date: 02/13/2023
permissioned-type: private
---

# PIX BVH viewer

PIX allows visualization of the bounding-volume-hierarchy (BVH) structures used during raytracing workloads. This includes `DispatchRays` events, as well as `Dispatch` or `Draw` events using the standalone traversal header: [XDXR Standalone Traversal](../features\graphics\newfeatures\raytracing/rt-standalone.md).

![PIX BVH viewer](pix_bvh_viewer.png)

## Controls

* Click the right mouse button and drag to align the camera.
* Use WASD + QE keyboard keys to navigate the scene.
* Hold CTRL while navigating to decrease the camera speed and SHIFT to increase camera speed.
* If the camera movement is too slow or too fast, use '+' or '-' inside the viewer.
* Click the left mouse button to select instances in the BVH.
* Select ![PIX GPU Recenter mesh icon](pix_gpu_recenter_mesh.png) to **Recenter view**.
* Cameras can be saved and restored from the drop down in the top UI bar by typing a name and pressing ENTER; this is useful to set bookmarks in a large world.
* Camera position can be viewed and altered in the top UI bar.
* Toggles next to the camera position fields allow setting Y-Up or Z-Up and Left or Right-Handedness behavior to match your scene orientation.
* The PIX settings menu also allows setting default values for the camera orientation that are shared between all captures; this is for users often looking at captures of the same engine.

## Features of the BVH viewer

You can toggle between buffer memory view and BVH visualization using the "Buffer/BVH" toggle.

The Info panel shows the properties of the TLAS and selected BLAS and instance. Clicking on the Address link opens the Memory Viewer which displays the native BVH header.

The XDXR Options panel controls the rendering of the scene and performance visualizations.

The `Leaves` panel provides various modes for coloring the rendered geometry:

* Color By
  * `Quads`: color triangles which are included in a "quad". Quads allow more compact geometry representations in memory and can improve performance. A valid quad is displayed as two shades of one non-grey color, while lone triangles are displayed in grey. If significant amounts of geometry are rendered in grey, you may wish to run an index buffer optimizer, or ensure that your vertex re-use is as-expected in input buffers. The October 2023 GDK introduced a new type of leaf quadding. Historically, all quadded leaf nodes would trace against both triangles when reached during traversal. This is no longer the case as we can now share two triangles to a leaf but have separate references from the internal nodes into these specific triangles within the leaf. These nodes are shaded with a dot pattern to differentiate.
  * `Depth`: color triangles by their depth in the BVH hierarchy. This may show areas of high density or poorly-balanced trees.
  * `Opaque`: color triangles by their opacity settings. Instances in grey do not have opacity flags set. Instances with `D3D12_RAYTRACING_INSTANCE_FLAG_FORCE_NON_OPAQUE` are marked in red. Instances with `D3D12_RAYTRACING_INSTANCE_FLAG_FORCE_OPAQUE` are marked in green, `D3D12_RAYTRACING_GEOMETRY_FLAG_OPAQUE` in blue, with both flags being marked as green+blue.
  * `Geometry Index`: color triangles randomly per-D3D12_RAYTRACING_GEOMETRY_DESC. This helps show how many components a BLAS was built from.
  * `BLAS`: color triangles randomly per-BLAS. This helps to show where unique geometry is being effectively re-used via instancing.
  * `Instance Mask`: color triangles by their instance mask value. Color depends on the bitmask set for this instance.
  * `Instance`: color triangles randomly per-instance. This helps to show when large objects are overlapping and should be split into multiple instances.
  * `SAH Cost`: color BLAS instances by their computed Surface-Area-Heuristic cost. This is a commonly-used heuristic for BVH traversal performance. In general, high values of SAH indicate slower-to-traverse BLASes and low values of SAH indicate faster-to-traverse BLASes. This should be used as a rough view of object complexity, however it may under or over-report the true cost of traversing a BLAS.
  * `BLAS Branch`: color triangles by the "Branch" of the BLAS they are contained in. The `Branch Root Level` slider alters the level of the hierarchy to consider as the root. For instance, setting `Branch Root Level` to `1` will show the BLAS in (up to) 4 colors, each indicating a child branch of the root node. Selecting a triangle will highlight the branch it is contained within, and draw it on top of other branches. This mode is useful for investigating BLAS refit behavior. If significant overlap is visible between branches of a BLAS, it is possible that the refit positions have diverged too far from the origin positions, and the traversal performance will be degraded.
  * `TLAS Branch`: color instances by the "Branch" of the TLAS they are contained in. Behavior matches `BLAS Branch` mode. This mode is useful for understanding performance cliffs in your raytracing. If upper levels of the TLAS have significant overlap between branches, you may see large performance changes when crossing branch boundaries. Consider splitting or removing large instances which impact branch bounds, or alter TLAS build flags and extended parameter options.
* Show Only:
  * These options allow filtering the visible geometry to some subset of the scene, based on various properties. Most of the modes do not have additional options, however `High SAH Cost Instances` uses the `Minimum SAH` slider to adjust the threshold at which to show instances based on their BLAS SAH, and `Selected TLAS Branch` shares the `Branch Root Level` slider with the `Branch` coloring modes, to adjust the root level of branches.

Note that selecting an instance with left-click will highlight other instances of the same object in the scene.

The `Screen-Space Heatmap` panel provides options for viewing scene complexity as a heatmap. Note that in each case, the heatmap is rendered with a blue->green->orange->red range for low->high costs.

* `Mode`: switch between various modes for rendering the heatmap overlay
  * `Recomputed Opaque Iteration Count`: render a screen space overlay showing the number of iterations taken by rays being fired from the perspective of the camera in the BVH viewer. The iteration counts are computed by PIX, by treating all geometry as opaque and re-executing traversal code. This may underestimate iteration counts due to not executing alpha-testing in situations such as foliage content.
  * `Maximum Non-Opaque Hit Count`: render a screen space overlay showing the number of non-opaque hits encountered prior to the first opaque geometry. This gives an estimation of "alpha complexity" for raytraced content. In areas where this heatmap is hot, it's possible for a ray to need to execute many Any Hit Shader invocations before finding a real hit. Consider many overlapping foliage instances where a ray might continually hit transparent sections of leaf geometry.
* `Visibility`: this slider adjusts the opacity of the screenspace overlay, at 0% the overlay is disabled, at 100% only the overlay is fully opaque and the leaf geometry is no longer visible.
* `Isolate to Selected`: this option allows isolating the screen-space heatmap to display only costs associated with the selected instance, and cropping the heatmap to its bounds. This is useful to visualize the cost of a single instance without seeing the costs of other enountered instances or parent TLAS nodes.

The `Visualize Hierarchy` panel provides options for rendering the BVH node hierarchy surrounding the leaf geometry.

* `Mode`: switch between modes of hierarchy rendering.
  * `BLAS Hierarchy with Instance Bounds`: render the internal bounding boxes making up the BLAS structure of the selected instance. Additionally, render the instance bounds of the selected instance, within the TLAS. Instance bounds can be inflated beyond the geometry vertices due to instance transforms, or poor alignment with the TLAS orientation. Consider enabling k-DOP in the extended build parameters: [XDXR BVH Builders](../features\graphics\newfeatures\raytracing/rt-bvhbuilders.md).
  * `TLAS Hierarchy`: render the bounding boxes making up the TLAS structure.
  * `Off`: render only leaf geometry, without visualizing node hierarchy.

* `Level`: This slider modifies how many levels of hierarchy to display.
  * In the `TLAS Hierarchy` mode, this is the depth below the root node of the TLAS.
  * In the `BLAS Hierarchy` mode, this is the depth below the root of the currently selected BLAS hierarchy.

The `Ray Path Heatmap` panel provides options for displaying ray paths taken during the raytracing event which this TLAS is bound to.

* `Draw Rays`: This button enables rendering of ray path data within the viewer. This is only available in limited cases.
  * Within a `DispatchRays` event, this option will be available, and does not require any changes to a title prior to PIX capture.
  * Within a `Dispatch` using [XDXR Standalone Traversal](../features\graphics\newfeatures\raytracing/rt-standalone.md), this option is available for titles using a version of the standalone traversal header from March 2023 or later, but requires a small modification to the title.
    * `#define XDXR_ENABLE_INLINE_RAYLOG 1` must be set prior to inclusion of the standalone traversal header. This will impact raytracing performance and should only be enabled when specifically examining raytracing performance. Instead of setting this permanently in your title, you can generate PDBs for your raytracing pass, and use PIX edit-and-continue to add this flag to the compiler options while viewing the raytracing event in PIX.
  * Within `Draw` events using [XDXR Standalone Traversal](../features\graphics\newfeatures\raytracing/rt-standalone.md), this option is not currently available. Prefer compute shaders if possible.
* `Mode`: switch between various modes for calculating + displaying the ray heatmap.
  * `Recomputed Opaque Iterations`: color the rays by the number of traversal iterations. The iteration counts are computed by PIX, by treating all geometry as opaque and re-executing traversal code. This may underestimate iteration counts due to not executing alpha-testing in situations such as foliage content.
  * `Recomputed Iterations to Original Hit Point`: color the rays by the number of traversal iterations. The iteration counts are computed by PIX, by re-executing traversal code and continuing until the original hit point is encountered. This may overestimate iteration counts due to not knowing the original MaxT value set during the raytracing pass.
  * `Solid Color`: color the rays in solid pink. May be useful in cases where it is difficult to view the ray paths.
* `Length`: modify the displayed ray length. A value of 100% draws rays to their original end points, reducing the length may help in understanding the path taken by rays.
* `Depth Test`: toggle whether rays are draw on top of or within scene geometry. Disabling this may aid in finding rays within a large scene where rays might be surrounded by geometry.

The `Filter Displayed Rays` panel allows filtering the rays which are rendered in order to examine problematic areas.

* `Origin`: filter rays based on their origin position, these sliders split the scene into buckets which can be filtered on.
* `Dispatch`: filter rays based on their dispatch ID.
* `Selected Instance`: filter rays to show only those rays ending at the selected instance.
* `Iteration Count`: filter rays based on the number of iterations taken during their traversal. This value is recomputed via the same method as the Ray Path Heatmap. Increasing this filter value can aid in finding the most expensive objects or paths taken within your raytracing event.

The `Modify TLAS` panel is experimental and allows removing instances or modifying opacity flags, and rebuilding the TLAS. The modifications in this panel only affect the BVH Viewer, and are not reflected in other PIX components such as the dispatch outputs, or event timings. The `Dispatch(Rays) Time (ms)` section in the `Info` panel on the right side of the BVH Viewer is impacted by these modifications and can be used to profile GPU execution time changes caused by content modifications.

Note that these modifications cannot be used in combination with the `Ray Path Heatmap` system currently.

* `BLAS`:
  * `Delete` Delete all instances of the selected BLAS
  * `Force Opaque` Mark all instances of selected BLAS with *D3D12_RAYTRACING_INSTANCE_FLAG_FORCE_OPAQUE*
  * `Force Non-Opaque` Mark all instances of selected BLAS with *D3D12_RAYTRACING_INSTANCE_FLAG_FORCE_NON_OPAQUE*
* `Instance`:
  * `Delete` Delete selected instance
  * `Force Opaque` Mark selected instance with *D3D12_RAYTRACING_INSTANCE_FLAG_FORCE_OPAQUE*
  * `Force Non-Opaque` Mark selected instance with *D3D12_RAYTRACING_INSTANCE_FLAG_FORCE_NON_OPAQUE*
* `All`:
  * `Force Opaque` Mark all objects in scene with *D3D12_RAYTRACING_INSTANCE_FLAG_FORCE_OPAQUE*
  * `Force Non-Opaque` Mark all objects in scene with *D3D12_RAYTRACING_INSTANCE_FLAG_FORCE_NON_OPAQUE*
* `Apply Modifications`: Rebuild TLAS with modified instances, and update the BVH Viewer and Info panels.
* `Revert Modifications`: Rebuild TLAS with original instances, and update the BVH Viewer and Info panels.

`Display on Console`: Copy the current BVH display to your devkit output device.

## What's next

Look for problematic hot spots in the screen space heatmap or ray visualization. Once found, consider editing content or varying build flags and extended parameters. See [XDXR best practices](../features\graphics\newfeatures\raytracing/rt-xdxrbestpractices.md).

## See also

[PIX](./pix-gpu-resources.md)

[PIX Mesh Viewer](../tools\tools-console\pix/pix.md)

[XDXR Standalone Traversal](../features\graphics\newfeatures\raytracing/rt-standalone.md).

[XDXR best practices](../features\graphics\newfeatures\raytracing/rt-xdxrbestpractices.md)

[XDXR BVH Builders](../features\graphics\newfeatures\raytracing/rt-bvhbuilders.md)

[Xbox console game development (environment and tools)](../_content/TOC.md)



