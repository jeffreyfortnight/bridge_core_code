---
author: stevenjpr
title: "Timing Capture bookmarks"
description: "Describes how to create and manage bookmarks in PIX Timing Captures"
ms.assetid: 51c96aba-250e-295f-4488-eb5c72b44539
kindex:
- bookmark
ms.author: stevenpr
ms.topic: article
edited: '08/27/2019'
ms.date: '08/01/2022'
permissioned-type: private
---

# Timing Capture bookmarks

Starting with the June 2024 version of the Microsoft Game Development Kit, developers can add bookmarks, or annotations, to lanes in the [Timeline](new-timing-captures.md#timeline_view) layout of [Timing Captures](./new-timing-captures.md).


Bookmarks are text notes that can be added at either a specific point in time, or to a range of time, on any lane in the Timeline.  These notes are used to annotate aspects of a capture that are interesting from a performance perspective.  Bookmarks are saved in the capture, thereby allowing one developer to add a note for another developer to look at.  The ability to save and share bookmarks helps developers collaborate on captures within a studio.  The [Summary](pix-timing-capture-summary-layout.md#summary_view) layout provides a list of all bookmarks in the capture, along with hyperlinks to navigate to individual bookmarks in the Timeline layout.

## Creating Bookmarks

To create a bookmark, right click on an item of interest in the timeline and select **Add Bookmark** from the context menu.

![The context menu item for adding a bookmark to a point in the timeline](pix-timing-capture-bookmarks-add.png)

Doing so displays a bookmark dialog.  Enter text into the dialog, then choose **Ok** to save the bookmark.

![Editing a bookmark](pix-timing-capture-bookmarks-edit.png)

Bookmarks are represented as icons drawn on the timeline.  Hovering over an icon displays a tooltip with a preview of the bookmark text. Clicking on a bookmark icon brings up the edit dialog.

![Bookmarks are represented as icons in the timeline](pix-timing-capture-bookmarks-icon.png)

Bookmarks can also be associated with a time range.  Select a time range then choose **Add bookmark** from the context menu to bring up the bookmark dialog.  Icons that represent a bookmark for a range of time are drawn in the middle of the timespan.

![Bookmark icons for time ranges are drawn in the middle of the time range](pix-timing-capture-bookmarks-time-range-icon.png)


## Bookmarks on the Summary layout

A list of the bookmarks in a capture is displayed in the Summary layout.  The list is ordered by the timestamp at which the bookmarks were created.

![The list of bookmarks in the capture Summary](pix-timing-capture-bookmarks-summary-list.png)

Clicking on a hyperlink navigates to the timeline view at the point in time where the bookmark was defined. The bookmark dialog is opened in read only mode. Click the **Edit** button to change the bookmark text.  If a bookmark has been scrolled out of view, use the **Show Bookmark** button to bring the bookmark back into view. The previous and next buttons can be used to navigate through through the set of bookmarks.

![The Show Bookmark and Restore Selection buttons on the bookmark editing dialog](pix-timing-capture-bookmarks-restore-buttons.png)

## See also  

 [PIX](../tools\tools-console\pix\gpu/pix-gpu-resources.md)

 [PIX Timing Captures](./new-timing-captures.md)



