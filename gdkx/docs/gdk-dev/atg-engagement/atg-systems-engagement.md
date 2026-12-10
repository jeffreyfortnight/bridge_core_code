---
author: Andrew-Farrier
title: "ATG Systems Engagement Checklist"
description: "Describes how to engage with the Xbox Advanced Technology Group."
kindex:
- ATG Systems Engagement Checklist
ms.author: afarrier
ms.topic: article
edited: 00/00/0000
ms.date: 06/23/2023
permissioned-type: private
---

# ATG Systems Engagement Checklist

During title development, there may come a time you might engage with
the Xbox Advanced Technology Group (ATG) to help narrow down
CPU/Systems/Memory/Loading/etc. non-graphics performance issues.
Supplying them with the best information will provide the best feedback.
The hardest part is knowing what information to collect, as there is no
single tool that can capture all of the necessary information. This
paper covers the methods to collect the appropriate information for your
title to assist ATG in their analysis.

* [!NOTE]: Always work with your developer relations contact when you want to engage with
the Xbox Advanced Technology Group (ATG) for help in locating performance issues. Your developer relations contact
will also be able to provide you with a wealth of resources that may help you solve your
issues before escalating.


## Introduction

This paper covers the methods to collect the appropriate information for
your title to assist the Xbox Advanced Technology Group (ATG) in their
analysis of non-graphics performance issues.

One of the primary areas of investigation is the utilization of the CPU
resources by the title. Following the steps in the [**Finding threading issues**](../gdk-dev\console-dev\overviews\threads/finding-threading-issues-toc.md)
documentation is useful, but not required, as a precursor to engaging
ATG. These are the same initial steps ATG would perform at the start of
an engagement. If this work can be done by your team, then it's always
preferable; you know your code and how it should react, and trouble
spots should become apparent.

The next step in starting any engagement with ATG is to work with your
Developer Partner Manager (DPM). They will be able to determine the
appropriate level of support based on your needs and will serve as your
liaison and champion throughout the entire engagement. When in doubt,
always check with your DPM.

## Ideal Information

Different areas of a title require different tools to collect
information. Because of this the ideal situation is to provide ATG the
following data at least several days in advance of the scheduled
engagement. This will allow time to resolve any issues that might arise
before the official start date of the engagement.

  - Working profile build of the title (containing PIX markers etc.)

  - Symbols for all the executables and DLLs in the build (PDB's)

  - At least five user accounts if required to execute the title

  - List of problematic areas and instructions for debug commands to jump to the areas

  - List of areas known to be in budget and instructions for debug commands to jump to the areas

  - List of already known issues that have known resolutions.

  - Any high-level architectural overviews that are relevant to the issue.

### Working build of the title

A working build of the title allows ATG to take their own captures with
the most relevant options. It also allows them to take more focused
captures depending on what they may see in previous captures. Symbols
should also be provided for all the executables and DLLs used by the
title.

Sometimes user accounts are needed to execute the title, in this case at
least five user accounts should be provided in the matching sandbox. You
can generate these accounts yourself in Partner Center, or via your DPM
if you do not have access directly.

### Areas

If there are known problematic hotspots, then details on how to quickly
jump to those places in the title should be provided. Since ATG does not
have visibility into the planned budgets for a title it's very useful to
also provide an area that is running within budget that can be used as a
baseline against problematic spots.

### Misc.

There may already be known issues that are currently being resolved.
Details on these issues should be provided to avoid duplicating work and
to allow more time to be spent on investigating other areas in the
title.

Various questions may come up fromATG as they are investigating the
title. Because of this it's useful to have a point of contact (name and
email address) on the dev team for questions.

A high-level overview of the architecture and budgets are also useful,
for example expected thread affinity and priorities.

## Captures

If a working build cannot be provided, then several captures should be
provided of known problematic areas.
[**PIX**](../../tools/tools-console/pix/analyzing-system-performance.md)
provides the functionality needed to take the required captures. The
matching symbols for the executables and DLLs used in the title should
also be provided with the PIX captures.

The ideal length of time for a capture is between 15 and 30 seconds. If
there are known badly performing areas, then at least several seconds
before the spike to several seconds after the spike is preferred. If
needed, data can be captured from title startup using the "Capture Title
Startup" option. The captures should all be taken using a packaged
build.

Within PIX use the following settings as a minimum when taking a Timing
Capture. For details related to file loading patterns make sure that
File Accesses is also enabled for the captures. For more details related
to memory usage and allocation patterns also select at least the first
three Memory options.

Note: The GPU timings option only becomes enabled if you have started
the game with the instrumented graphics driver. This can be set in code
or overridden in the console settings in Xbox Manager.

PIX Timing capture recommended options

![PIX Timing capture recommended options](systems-engagement-pix.png)

If your title uses a custom memory allocator it's highly recommended
that you tag these allocators using the GDK Custom allocator events
[**PIXRecordMemoryAllocationEvent**](../../reference/tools/pix3/functions/pixrecordmemoryallocationevent.md)
/
[**PIXRecordMemoryFreeEvent**](../../reference/tools/pix3/functions/pixrecordmemoryfreeevent.md).
Also make sure to enable the Custom allocator events in the timing
capture options.

You should allow PIX to finish symbol processing before saving the
capture. There will be a progress bar in the top right corner of the
window while PIX is processing symbols. If you try and save the capture
before symbol processing is complete you will get a warning saying that
PIX hasn't finished processing. This allows PIX to store the required
symbols internally and makes it easier to share the capture.

Timing captures require [**PIX events and/or markers**](../../reference/tools/pix3/pix3_members.md)
with enough granularity to determine where time is being spent, proper
thread names are also important. This helps ATG to better understand the
flow of your engine, narrow down to specific hot spots, and give more
focused feedback. It also helps your team stay on top of any possible
performance issues that may be introduced during day-to-day development.
Specific tips:

  - Watch out for unmatched
    [**PIXBeginEvent**](../../reference/tools/pix3/functions/pixbeginevent-overloads.md)/[**PIXEndEvent**](../../reference/tools/pix3/functions/pixendevent-overloads.md)
    pairs, which will invalidate any capture due to bad data.
    
      - Prefer
        [**PIXScopedEvent**](../../reference/tools/pix3/functions/pixscopedevent-overloads.md)
        which automatically closes its event when it leaves scope.

  - Try to use the CHAR version of PIX events as they will consume half
    the memory of the WCHAR versions, unless you need to support DBCS.

  - Use fine granularity of PIX markers to help narrow down problem
    locations.
    
      - A good rule is to use granularity at the individual entity
        update level.

  - Create descriptive names for each PIX event.
    
      - If possible, include specific asset names.

  - Create events surrounding any spin loops.
    
      - This helps determine how much "idle/stalled" time is being used
        by the thread.

  - Create higher level PIX events for all major phases of the title.
    
      - For example, for simulation loop, render loop, worker system,
        and streaming system.

  - Create names for all the title created threads.
    
      - Use
        [**SetThreadDescription**](/windows/win32/api/processthreadsapi/nf-processthreadsapi-setthreaddescription)**
        in the Windows SDK to attach a name to a thread. All Microsoft
        tools including the Visual Studio debugger and PIX support this
        function. The title can also read it at any point using
        [**GetThreadDescription**](/windows/win32/api/processthreadsapi/nf-processthreadsapi-getthreaddescription).

## Summary

Always work with your developer relations contact when you want to engage with
the Xbox Advanced Technology Group (ATG) for help in locating performance issues. Your developer relations contact
will be able to provide you with a wealth of resources that may help you solve your
issues before escalating.

Quality performance data is vital when working with ATG, and this will
allow them to recommend the best solutions for any issues they find. The
first thing ATG will ask for are similar captures to the ones provided
here. By following the steps provided, you will get ahead of the curve
and allow ATG to help you more quickly. When in doubt, always err on the
side of more data.

## Reference API documentation

- [Pix3 (API contents)](../../reference/tools/pix3/pix3_members.md)
  - Functions
    - [pixrecordmemoryallocationevent](../../reference/tools/pix3/functions/pixrecordmemoryallocationevent.md)
    - [pixrecordmemoryfreeevent](../../reference/tools/pix3/functions/pixrecordmemoryfreeevent.md)
    - [pixbeginevent-overloads](../../reference/tools/pix3/functions/pixbeginevent-overloads.md)
    - [pixendevent-overloads](../../reference/tools/pix3/functions/pixendevent-overloads.md)
    - [pixscopedevent-overloads](../../reference/tools/pix3/functions/pixscopedevent-overloads.md)


