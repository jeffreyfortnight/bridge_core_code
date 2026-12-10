---
title: "XF22: A tour of the new PIX Checklist"
description: "Introduces the PIX Checklist view and describes seven example use cases."
kindex:
- Xfest summaries
- Xfest 2022
- A tour of the new PIX Checklist
- GPU Performance Made Easy
- PIX
- PIX Checklist view
- GPU performance
- GPU optimization
ms.topic: article
permissioned-type: private
ms.date: 02/05/2025
---

# A tour of the new PIX Checklist: GPU performance made easy

Performance Investigator for Xbox (PIX) is a performance analysis and debugging tool for game developers who are building DirectX 12 titles. 
This topic introduces the PIX Checklist view (Demos one and two) and describes five example use cases (Demos three through seven).

The new PIX Checklist feature is your one-stop shop for GPU optimization. 
It's a curated list of best practices, with all violations marked right inside the capture. 
Learn how PIX has automated many of the performance checks that most commonly lead to optimizations and improvements in routine GPU performance reviews for games.

> [!NOTE]
> This information was current as of April 2022. Several features have changed or been updated since then. 
<!---
## In this topic

* [Introducing the PIX Checklist](#introducing-the-pix-checklist)
* [Demo one: Locating and navigating the PIX Checklist](#demo-17-locating-and-navigating-the-pix-checklist)
* [Demo two: Filtering the Checklist view](#demo-27-filtering-the-checklist-view)
* [Demo three: Unnecessary depth decompress](#demo-37-unnecessary-depth-decompress)
* [Demo four: Delta color compression](#demo-47-delta-color-compression)
* [Demo five: Unbound render target](#demo-57-unbound-render-target)
* [Demo six: Unused VS exports](#demo-67-unused-vs-exports)
* [Demo seven: Nearly empty wave64](#demo-77-nearly-empty-wave64)
* [Wrap up](#wrap-up)
* [Next steps](#next-steps)
* [See also](#see-also)
--->
<a id="introducing-the-pix-checklist"></a>

## Introducing the PIX Checklist

The PIX Checklist provides automated advice for GPU performance and correctness. 
The profiling data that's captured by PIX can be used to analyze GPU, CPU, memory, and file IO performance issues. 
PIX Checklist shipped in the April 2021 Microsoft Game Development Kit with Xbox Extensions (GDKX) and has improved in the subsequent releases. 
If you're still on the April 2021 GDK release, please update right away. 

PIX Checklist is only available on Xbox Series X&#124;S. Xbox One X wasn't included because it would have taken engineering time away from Xbox Series X&#124;S. 
However, performance advice is often the same for both platforms. 

### Benefits of automation

Automation can catch the following:

* Issues that you don't check for
* Small issues that occur many times
* Issues that require knowledge of the entire capture

PIX can catch things that you don't check for. 
Some of these things seem so unlikely that you might not think to check for them. 
For example, on Xbox Series X, there are two kinds of GPU memory&mdash;optimal and standard. 
There is a tendency to assume that anything in a GPU capture is in optimal memory, but there are times when it isn't. 
You might not check this, but PIX can do it for you.

PIX can check for small things that occur many times. 
Individually, these things don't do much. 
However, knowing that they occur so many times might be important. 
Recently, ATG noticed two cases where a title reset the stencil reference value on every draw. 
If you see it in one draw, it's okay. 
If you see it in every draw, it becomes a problem. 
PIX detects this kind of repetition.

PIX can catch things that you wouldn't know about until you'd seen the entire capture. 
For example, you might have created a resource as a render target but never bound it as a render target. 
You'd have to look at every draw in the capture to verify this, but PIX can do it for you.

<a id="demo-17-locating-and-navigating-the-pix-checklist"></a>

## Demo one: Locating and navigating the PIX Checklist

This section describes the Checklist view.

**Figure 1. PIX overview window.**

![PIX overview screen](gr01-n01.png)

Figure 1 shows the location of the checklist in the default layout when PIX is opened in the March 2022 GDK. 

**Figure 2. PIX Checklist view.**

![PIX Checklist view](gr01-n03.png)

Figure 2 shows the PIX Checklist view. A green checkmark indicates that the item passed the check. Red, orange, or yellow icons mean that the check has failed.  

Because it's a checklist, it has items or checks that ATG recommends that you review. 
For example, the *Use Async Compute Queue* item. 
Figure 2 shows that this was done and has a green check mark, so the check passed. 

**Figure 3. PIX Collected when running analysis tooltip example.**

![PIX tooltip example](gr01-n04.png)

Anything other than a green check mark means that the issue needs your attention. A red, orange, or yellow icon warns you that the checklist item has failed. An hourglass means the check requires an action you haven't done yet. Tooltips tell you what to do. In figure 3, the tooltip is **Collected when running analysis**. 
This indicates that you need to run an analysis. 

**Figure 4. PIX Collected when opening the Resources tab tooltip example.**

![Another PIX tooltip example](gr01-n05.png)

Figure 4 shows the **Collected when opening the Resources tab** tooltip. 

**Figure 5. PIX Events view.**

![PIX Events view](gr01-f04.png)

Items that fail can be opened. Depending on the item, PIX provides helpful information and links. 
Figure 5 shows a Checklist item with a link that references Global ID 4477.  Selecting the link connects you to an event in the Events viewer for Global ID 4477. 
There's a component of the Checklist that's built into the Events view. 
Here, the leftmost **Queue ID** column has the same red icon that appears in the Checklist view. 
The items in the Events view also have links. 
When you select a red icon in the Events view, the item appears in the Checklist view. 

<a id="history-of-attempts"></a>

### Why automation attempts fail

In order to do the right thing, we need you to understand what went wrong with the previous attempts. 
The most obvious one is false positives. 
If the checklist tells you you're doing something wrong, and you're not, it's a bug that must be fixed.

However, sometimes subtle issues aren't false positives but are related to them. 
These are cases of true positives, where the checklist is correct, there is a failure, but for one reason or another you can't or won't fix it. 
We call these issues *Yes but*s. 

Examples include:

* Checklist says *Prefer GPU Optimal Memory for Graphics Resources*. 
Yes but&mdash;You ran out of GPU Optimal memory and PIX Checklist is telling you to fix the impossible. 
* Checklist says *Avoid consecutive calls to ResourceBarrier*. 
Yes but&mdash;There were only a few instances. 
It's not worth making the fix because it won't save you anything substantial. 
* Checklist says *Use the 2nd hardware display plane*. 
Yes but&mdash;you don't want to fork code for PC, Xbox One X, and Xbox Series X&#124;S. 

One way to address these kinds of issues is with robust filtering. You won't see them if they're not needed.

Automation failures also occur because of feedback and iteration. 
The survival of the checklist feature isn't assured. 
There have been some good results so far, but there is still over-reporting of unimportant issues. 

<a id="demo-27-filtering-the-checklist-view"></a>

## Demo two: Filtering the Checklist view

This section describes how to filter in the Checklist view.

**Figure 6. PIX filtering by pass/fail status in the Checklist view.**

![PIX filtering by pass/fail status in the Checklist view](gr01-n07.png)

Figure 6 shows that the checklist filtered on pass/fail status after the green **Hide rules with no violations** button was selected. 
The rules are ordered by their severity. 
ATG assigns a severity rating of 1 to 4 for each rule. 

**Figure 7. PIX filtering by severity in Checklist view.**

![PIX filtering by severity in Checklist view](gr01-n06.png)

If you want to see only the most serious warnings, you can limit the checklist to Severity 1 or Severity 2. 
Figure 7 shows the checklist filtered on Severity 1 rules.

**Figure 8. PIX manually disabling a rule in the Checklist view.**

![PIX manually disabling a rule in the Checklist view](gr01-n08.png)

If there is a rule you don't want to see, right-click the rule and then select **Disable this rule**. 
Figure 8 shows filtering the checklist by disabling a rule. 

**Figure 9. PIX unfiltered Checklist view.**

![PIX unfiltered Checklist view](gr01-n09.png)

You can also select **Show disabled rules** to the left of the green **Hide rules with no violations** icon. 
Everything you previously disabled is enabled and visible.
Figure 9 shows the unfiltered checklist.

**Figure 10. PIX filtering on text in the Checklist view.**

![PIX filtering on text in the Checklist view](gr01-n10.png)

If you want to find a warning, and know some of its text, type the text into the checklist's search box. 
The checklist displays the rules that match the text in the title of the warning or in the long description.

Figure 10 shows the checklist filtered by text.

The examples in the following sections show warnings that you might see in the checklist. 
They are based on a sample size of eight titles. 
These titles have already shipped and are optimized. 
It's much harder to find anything wrong with them.
The checklist works best at the beginning of production when there are still issues that you need to find. 

<a id="demo-37-unnecessary-depth-decompress"></a>

## Demo three: Unnecessary depth decompress

This section describes the **Use Texture Compatibility on Compressed Resources** warning and uses an unnecessary depth decompression in the example.

**Figure 11. PIX Checklist view with the Use Texture Compatibility on Compressed Resources warning.**

![PIX Checklist view with Use Texture Compatibility on Compressed Resources warning](gr01-f06.png)

In the first example, figure 11 displays a **Use Texture Compatibility on Compressed Resources** warning. 
Note you can read the description at the bottom of the window for additional details on the warning.
Select the Global ID #337 link to continue investigating the issue. 

**Figure 12. PIX Events view with depth decompress.**

![PIX Events view with depth decompress](gr01-f07.png)

Selecting the link takes you to the Events view and a ResourceBarrier call, as shown in figure 12.
Depth Decompress is below the ResourceBarrier call.
However, on Xbox Series X&#124;S, there is a texture compatibility feature that allows you to skip a Depth Decompress and natively read the compressed format.
Depth decompressors don't usually appear at this point. 
You don't expect to see a Depth Decompress. 
And it takes 0.116 milliseconds.
The checklist tells you where there's been a violation. 

**Figure 13. PIX API Objects view and the texture compatibility flag.**

![PIX API Objects view and the texture compatibility flag](gr01-f08.png)

Investigating this further takes you to the API Objects view and to the object shown. 
Figure 13 confirms that object #35073 was created as a depth stencil buffer, but it didn't specify texture compatibility. 

This warning surfaced in both of the sample titles.
For one of them it's, a good catch.
The other said *yes but*, this was tried, and it wasn't important. 
Therefore, it was reasonable to ignore the Depth Decompress, despite losing performance elsewhere. 

<a id="demo-47-delta-color-compression"></a>

## Demo four: Delta color compression (DCC)

This section describes the **Use Delta Color Compression for Pre-cleared Color Textures** warning. 

**Figure 14. PIX Delta Color Compression.**

![PIX Delta Color Compression](gr01-n14.png)

Figure 14 shows the **Use Delta Color Compression for Pre-cleared Color Textures** warning. 
Most render targets on Xbox Series X&#124;S use DCC. 
It supports texture compatibility, so this warning is linked with the example in Demo three.
Selecting the Global ID #1311 link takes you to a selected event. 

**Figure 15. PIX Fast Clear Eliminate warning.**

![PIX Fast Clear Eliminate warning](gr01-n15.png)

Figure 15 shows a **Fast Clear Eliminate** warning after the link is selected in the Checklist view. 
This is unusual because DCC doesn't have **Fast Clear Eliminate**. 
Usually, you wouldn't expect this type of warning in an Xbox Series X&#124;S capture. 
**Fast Clear Eliminate** is the type of compression used in Xbox One. 
A warning trigger on **Fast Clear Eliminate** indicates *cmask compression* was used instead of DCC. 
When you use DCC, you'll see **DCC Eliminate**. 
When you use DCC and texture compatibility, you'll see nothing here and you'll save the cost of the DCC Eliminate. 

**Figure 16. PIX Velocity Buffer.**

![PIX Velocity Buffer](gr01-n16.png)

The texture might be a good candidate for DCC. 
Figure 16 shows the render target as a Velocity Buffer, which is frequently compressible. 
In this instance, the render target is almost entirely black, and the remaining parts are almost the same color of gray. 
In one title, two of the developers said that this warning might be a mistake. 
Early in development, they experienced bugs with DCC. 
In another title, the team also turned off DCC in some cases because of unsolved bugs. 
Other titles also reported encountering the Fast Clear Eliminate warning. 
Some of these instances were wins, although others weren't. 
This might be something ATG needs to investigate further, or it might have been fixed since the decisions were first made.

<a id="demo-57-unbound-render-target"></a>

## Demo five: Unbound render target

This section describes the **Remove Unbound RTVs from Shader/PSO** warning and an unbound render target.  

**Figure 17. PIX unbound render target.**

![PIX unbound render target](gr01-n17.png)

Figure 17 shows the **Remove Unbound RTVs from Shader/PSO** warning. 
Selecting the Global ID #4474 link goes to the linked event that triggered the warning.

**Figure 18. PIX linked event in the Pipeline view.**

![PIX linked event in the Pipeline view](gr01-n18.png)

Figure 18 shows the Pipeline view for the linked event. 
There are two render targets&mdash;RTV 0 and RTV 1. 
RTV 0 is black, indicating that the check passed.
However, RTV 1 is red, indicating that there was a problem.

**Figure 19. PIX line export to mrt1.**

![PIX line export to mrt1](gr01-n19.png)

Figure 19 shows the line of code which exports to mrt1 at the bottom of the window. 

The capture didn't have symbols, so only the GPU instructions are available for the pixel shader (PS).
By tracing the register back, you can see how the export to RTV 1 was calculated.
The expectation was that RTV 1 was bound, but it wasn't. 

**Figure 20. PIX syntax highlighting.**

![PIX syntax highlighting](gr01-n20.png)

By using syntax highlighting in PIX, you can see how expensive the calculation for that export is in figure 20. 

There are two things wrong in this scenario.

* Exporting something that isn't necessary and its related performance cost. 
* The calculation to compute the exported value is a wasted cost. 

Both sample titles had a Remove Unbound RTVs from Shader/PSO warning. 
One title said it was worth fixing. The other one said it wasn't. 
It wasn't fixed because of  a combination of two factors.

* It only happened briefly. 
* To fix it requires a new PS which adds memory and complexity. 

Both reactions were reasonable. 


<a id="demo-67-unused-vs-exports"></a>

## Demo six: Unused VS exports
 
This section describes **The VS Exports Only Parameters which are Needed by the PS** warning.

**Figure 21. PIX unused VS exports warning.**

![PIX unused VS exports warning](gr01-n21.png)

Figure 21 shows the **The VS Exports Only Parameters which are Needed by the PS** warning.

This warning is complementary to the **Remove Unbound RTVs from Shader/PSO** warning. 
In it, the PS exported things that weren't necessary. 
In the **The VS Exports Only Parameters which are Needed by the PS** warning, the vertex shader (VS) also exported things that weren't necessary. 
The selected instance in figure 22 says that the VS has two parameters, but the PS imported zero. 

You can select the link to see why the PS only imported 0. 

**Figure 22. PIX draw calls in the Pipeline view.**

![PIX draw calls in the Pipeline view](gr01-n22.png)

Figure 22 shows the *draw calls* in the Pipeline view. 

Selecting the link takes you to draw calls in the Pipeline view. 

**Figure 23. PIX unbound pixel shader.**

![PIX unbound pixel shader](gr01-n23.png)

Figure 23 shows that the PS isn't bound, and that this event is depth only. 

The last things in the VS are exports to parameter 0 and parameter 1. 

Anything except for the position that's written by the VS is wasted because there's no PS to pick it up. 
If you trace these exports back, you'll see that there are substantial calculations behind them. 
They aren't exporting a constant. 
There are two issues with the scenario. 

* Exporting parameters that don't need to be exported takes up room in the parameter cache. 
* The exported parameters were the result of a potentially long calculation that is also wasted. 

In one case, the team wanted to fix this because it was a depth-only rendering. 
The team reported that they fixed this on PC, and it worked well for them. 
They want to try this on Xbox. 

Another team had a different instance where it wasn't rendering. 
They thought fixing this issue wouldn't be worthwhile. 
And that's reasonable because it involves forking the VS, having more instances of the VS, and their associated expenses. 
Other titles also get this warning, and the performance consequences vary.

<a id="demo-77-nearly-empty-wave64"></a>

## Demo seven: Nearly empty wave64

This section describes the **Use Wave32 for threadgroups of size 32 or less** warning and a nearly empty wave64. 

> [!NOTE]
> This warning has since been expanded to encompass more cases, and its name has changed accordingly.

**Figure 24. PIX nearly empty wave64.**

![PIX nearly empty wave64](gr01-n24.png)

Figure 24 shows the **Use Wave32 for threadgroups of size 32 or less** warning. 

**Figure 25. PIX Dispatch inside a pass.**

![PIX Dispatch inside a pass](gr01-n25.png)

Figure 25 shows that selecting one of the instances in the Checklist view takes you to a dispatch inside a pass.  
However, something odd occurs. 
According to the columns for counters, this pass has 123 threadgroups, 123 waves, and 123 threads. 
And everything in it is a dispatch(1,1,1). 
This pass has only dispatches of one threadgroup, containing one wave, containing one thread. 
All the other threads are wasted. 
The warning tells you that rather than wasting 63 out of every 64 threads in a Wave64, you might want to waste only 31 out of every 32 threads.
While you can do that, it won't make it any less awful than it already is. 
The warning is still valuable because it tells you you're doing something strange. 

<a id="wrap-up"></a>

## Wrap up

### PIX Checklist is under active development

The PIX team is actively developing PIX Checklist. 
Your feedback is important. 
The ATG team uses the PIX Checklist when they do performance reviews,
watching for false-positives and learning where the trouble spots are. 
The PIX team still updates the Checklist and continues to suggest new warnings. 
You're encouraged to continue using it.

### Our requests for you

The development of PIX Checklist is influenced by your feedback. 

1. Run the PIX Checklist on your captures. 
1. Send us feedback on both helpful and unhelpful features via the PIX feedback button, the forums, or your Microsoft contacts. Developers are most likely to give feedback when things go wrong. The PIX teams also needs feedback on what's working well so they know what to continue working on. 
1. Request new tests. Now that you've seen what kinds of tests are possible, send your ideas for additional useful tests.

### Future plans

Here are some features that the PIX team has considered for the future. 

* **User-configurable warning thresholds**: For example, if you have a warning, it might only be helpful if there are 100 instances of it. 
However, another developer might need a threshold warning for only five instances. 
* **Expand the Checklist view to other types of captures**: 
For example, a System Monitor warning that detects when you're below your target frame rate for a certain number of frames. 
This would create a GPU Capture.
* **Timing Capture Checklist view: 
It would provide warnings that indicate failures in a PIX Timing Capture. 

<a id="next-steps"></a>

## Next steps

To review information from the presentation materials related to this overview, download the following files from [Xbox Developer Download Secure Data Storage (SDS)](https://www.microsoft.com/en-us/software-download/gdk).

* Slide deck: GR01_A Tour of the New PIX Checklist - GPU Performance Made Easy.pptx in Xfest 2022 Graphics Track PowerPoints (Xfest2022GfxPPTs.ZIP)
* Video presentation: GR01.mp4 in Xfest 2022 Graphics Track Videos (Xfest2022GfxVids.ZIP)

### Download the Microsoft PowerPoint presentations and videos 

1. Go to [Game Development Kit (GDK) downloads](https://www.microsoft.com/en-us/software-download/gdk).

1. Under <b>Select file type</b>, select **Conference Materials**, and then select **Confirm**.

1. Under <b>Select build/version number</b>, choose one of the following graphics presentations.

   * Xfest 2022 Graphics Track PowerPoints

   * Xfest 2022 Graphics Track Videos

1. Select <b>Download Now</b>, and then wait for the .zip file to finish downloading.

1. Go to your local Downloads folder, and then unzip (extract) the files from the compressed folder.

<a id="see-also"></a>

## See also

[PIX](../tools\tools-console\pix/pix.md)

