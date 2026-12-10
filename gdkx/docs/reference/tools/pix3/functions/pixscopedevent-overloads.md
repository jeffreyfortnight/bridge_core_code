---
author: aablackm
title: "PIXScopedEvent"
description: "Creates a user-defined event for a timing capture of CPU activity, to be displayed in the **Timing Capture** feature of Performance Investigator for Xbox (PIX)."
kindex:
- PIXScopedEvent
- PIX, PIXScopedEvent
ms.author: mattployhar
ms.topic: article
ms.date: 10/05/2020
edited: 10/16/2020
quality: good
permissioned-type: public
---

# PIXScopedEvent
  
These functions create a user-defined event for a timing capture of CPU activity, to be displayed in the **Timing Capture** feature of Performance Investigator for Xbox (PIX). Events defined by calling `PIXScopedEvent` begin when the API is called and end when the enclosing scope exits.  
  
<a id="overloadsSection"></a>
  
## Overload list
  
| Name| Description |  
| --- | --- |  
| [PIXScopedEvent(UINT64, PCSTR, ...)](../tools\tools-console\pix/pix.md) | Creates a user-defined event for a timing capture of CPU activity, to be displayed in the **Timing Capture** feature of Performance Investigator for Xbox (PIX). |  
| [PIXScopedEvent(UINT64, PCWSTR, ...)](../tools\tools-console\pix/pix.md) | Creates a user-defined event for a timing capture of CPU activity, to be displayed in the **Timing Capture** feature of Performance Investigator for Xbox (PIX). |  
| [PIXScopedEvent(void\*, UINT64, PCSTR, ...)](../tools\tools-console\pix/pix.md) | Creates a user-defined event for a context-specific timing capture of CPU activity or, for Xbox only, GPU activity, to be displayed in the **Timing Capture** feature of Performance Investigator for Xbox (PIX). |  
| [PIXScopedEvent(void\*, UINT64, PCWSTR, ...)](../tools\tools-console\pix/pix.md) | Creates a user-defined event for a context-specific timing capture of CPU activity or, for Xbox only, GPU activity, to be displayed in the **Timing Capture** feature of Performance Investigator for Xbox (PIX). |  
  
<a id="seealsoSection"></a>
  

## Conceptual documentation

- [ATG Systems Engagement Checklist](../gdk-dev\atg-engagement/atg-systems-engagement.md)

## See also
  
[PIX (NDA topic)](../tools\tools-console\pix/pix.md)  
[PIX3](../tools\tools-console\pix/pix.md)  
  


