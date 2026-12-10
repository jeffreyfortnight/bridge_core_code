---
author: cmarais
title: "ATG Graphics Engagement Checklist"
description: "Describes how to engage with the Xbox Advanced Technology Group."
kindex:
- ATG Graphics Engagement Checklist
ms.author: cmarais
ms.topic: article
edited: 00/00/0000
ms.date: 06/23/2023
permissioned-type: private
---

# ATG Graphics Engagement Checklist

During title development, there may come a time you might engage with
the Xbox Advanced Technology Group (ATG) to help narrow down
graphics performance issues.
Supplying them with the best information will provide the best feedback.
The hardest part is knowing what information to collect, as there is no
single tool that can capture all of the necessary information. This
paper covers the methods to collect the appropriate information for your
title to assist ATG in their analysis.

* [!NOTE]: Always work with your developer relations contact when you want to engage with
the Xbox Advanced Technology Group (ATG) for help in locating performance issues. Your developer relations contact
will also be able to provide you with a wealth of resources that may help you solve your
issues before escalating.

## Preparing for a GPU Performance Analysis

ATG often provides recommendations for GPU performance improvement
opportunities. In order for us to be the most productive, we recommend
the following:

**1) What to send?**

We can either analyze PIX captures provided by you, or take PIX captures
ourselves using a build of your game. But, we do prefer getting PIX
capture taken by you, since that allows us to start the analysis
immediately rather than first spend time to get the game running, sort
out test accounts, getting familiar with the game and finding places in
the game that shows performance problems. Therefore, we can spend more
time on the actual analysis when using your own PIX captures.

**2) Send PIX captures in advance of the engagement**

Please send PIX captures a few days in advance of the engagement. This
allows us to verify that we have all the data we need and that our very
latest version of PIX is fully compatible with the version of PIX that
was used for taking the captures.

**3) Use the latest version of PIX and OS Recovery (*Recommended*)**

Using the latest version of PIX and the OS Recovery will ensure that you
have access to all the latest improvements in PIX. This can include
improvements in analysis accuracy, stability, iteration times and brand
new features like support for DXR and VRS. It is not required to install
and build your game with the latest version of the GDK, there is a
separate download option for downloading only the latest GDK Tools.

![Latest version of PIX and the OS Recovery](graphics-engagement-GDK.png)

**4) Include Xbox Series S PIX GPU captures (*Recommended*)**

Often when engaging with developers, the focus is on Xbox Series X. We
recommend that you also provide us captures of Xbox Series S so that we
can identify additional performance opportunities that might not be
noticeable on Xbox Series X.

![Capture from Xbox Series S](graphics-engagement-lockhart.png)

**5) Include Shader Symbols in PIX GPU captures (*Recommended*)**

Including shader symbols in GPU captures allows us to do deeper analysis
of the game, identify possible optimizations for your shaders, identify
shader compiler code generation improvements, experiment using PIX's
Shader Edit and Continue feature, etc. We recommend using "Slim PDBs"
which are much faster and smaller to capture. Refer to the documentation
on the shader compiler option "/Zs". There is no need to provide
separate extracted files with PDBs. When taking a GPU capture with the
Symbols Path in PIX Settings setup correctly, saving the capture will
automatically embed the symbols in the capture.

![Shader Symbols](graphics-engagement-shader.png)

**6) GPU Captures of worst-case scenarios (*Required*)**

GPU PIX captures should be representative of scenarios where performance
in the game suffers the most. This way performance challenges are easier
to identify, we don't miss important performance problems and we can
provide a better prioritized list of recommendations.

**7) Disable Dynamic Resolution Scaling (*Required*)**

When taking GPU captures, disable any dynamic resolution scaling.
Captures should be taken at the maximum targeted resolution for all
render passes.

**8) Define PIX Named Events (*Required*)**

We require PIX markers and brackets in captures. ATG will be able to
analyze performance issues much more quickly and effectively.

**9) Use Resource Names (*Optional*)**

It's also useful to name resources using the D3D resource SetName() API.
Meaningful names on resources like render targets, textures, buffers,
etc. can help us better understand the intent of a particular draw call
or dispatch.

![Resource Names](graphics-engagement-names.png)

**10) GPU Trace captures (Recommended)**

GPU Trace Captures are lightweight captures of GPU profiling data that are available on Xbox Series X&#124;S. Since the profiling data is captured while the title is running, it is able to provide title performance information across multiple frames, factoring in various other interactions between system components like CPU, GPU, memory etc. GPU Trace Captures store all the captured data in the capture file, which means that once they are taken they no longer need a devkit to replay the capture and analyze the data, as opposed to GPU Captures which require a connection to a devkit for many analysis features.

**11) Provide a PIX Timing capture (*Optional*)**

A PIX Timing capture might be useful in some cases to understand the
synchronization between the CPU and GPU, present time, frame pacing and
latency.

**12) Capture two GPU frames if async compute spans over two frames
(*Recommended*)**

If the title uses async compute that spans over two frames, e.g. from
the end of one frame to the beginning of the next frame, then include
captures of two continuous GPU frames.

**13) DXR (*Required*)**

Please enable the "Capture All GPU Mapped Memory" option so that the
entire DXR Acceleration Structure is present in the capture. By default
only GPU memory pages that are 'touched' by the GPU are included:

If using a GDK prior to June 2023, then it is required to use the API SetCompileTimeShaderPdbPathX to produce shader PDBs for DXR.

![Capture All GPU Mapped Memory](graphics-engagement-memory.png)

**14) Try using the PIX Checklist for "low hanging fruit"
(*Recommended*)**

PIX includes a Checklist feature that can identify "low hanging fruit"
wrt GPU performance. The goal of the feature is to identify performance
opportunities that ATG commonly find when engaging with developers. By
addressing some of these before engaging with ATG, it will allow us to
spend more time on deeper technical analysis rather that higher level
performance opportunities. Give it a try and feel free to send us
feedback.

![GPU Checklist](graphics-engagement-checklist.png)