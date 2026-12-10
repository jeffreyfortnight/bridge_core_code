---
author: aablackm
title: "PIXBeginEvent"
description: "Starts a user-defined event for a timing capture of CPU activity, to be displayed in the System Timing Capture feature of PIX."
kindex:
- PIXBeginEvent
- PIX, PIXBeginEvent
ms.author: mattployhar
ms.topic: article
edited: 10/16/2020
ms.date: '08/01/2022'
permissioned-type: public
---

# PIXBeginEvent Function  
  
Starts a user-defined event for a timing capture of CPU activity, to be displayed in the System Timing Capture feature of PIX.  Calls to `PIXBeginEvent` must have a corresponding call to [PIXEndEvent](../tools\tools-console\pix/pix.md).  Both calls must be made from the same thread.  
  
<a id="overloadsSection"></a>
  
## Overload list
  
| Name| Description |  
| --- | --- |  
| [PIXBeginEvent (UINT64, PCSTR, ...)](../tools\tools-console\pix/pix.md) | Starts a user-defined event for a timing capture of CPU activity, to be displayed in the System Timing Capture feature of PIX. |  
| [PIXBeginEvent (UINT64, PCWSTR, ...)](../tools\tools-console\pix/pix.md) | Starts a user-defined event for a timing capture of CPU activity, to be displayed in the System Timing Capture feature of PIX. |  
| [PIXBeginEvent (void\*, UINT64, PCSTR, ...)](../tools\tools-console\pix/pix.md) | Starts a user-defined event for a timing capture of CPU activity, to be displayed in the System Timing Capture feature of PIX. |  
| [PIXBeginEvent (void\*, UINT64, PCWSTR, ...)](../tools\tools-console\pix/pix.md) | Starts a user-defined event for a timing capture of CPU activity, to be displayed in the System Timing Capture feature of PIX. |  
| [PIXBeginRetailEvent (void\*, UINT64, PCSTR, ...)](../tools\tools-console\pix/pix.md) | Starts a user-defined retail event. |  
| [PIXBeginRetailEvent (void\*, UINT64, PCWSTR, ...)](../tools\tools-console\pix/pix.md) | Starts a user-defined retail event. |  
  
<a id="seealsoSection"></a>
  

## Conceptual documentation

- [ATG Systems Engagement Checklist](../gdk-dev\atg-engagement/atg-systems-engagement.md)

## See also  
  
[PIXEndEvent](../tools\tools-console\pix/pix.md)  
[PIX3](../tools\tools-console\pix/pix.md)  
[PIX (NDA topic)](../tools\tools-console\pix/pix.md)  
  


