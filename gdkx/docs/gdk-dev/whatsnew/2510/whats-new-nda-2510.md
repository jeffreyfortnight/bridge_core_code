---
author: dkushmerick
title: "What's new in the October 2025 Microsoft Game Development Kit (GDK) - NDA Features"
description: "Describes changes to features, tools, and documentation in the latest release."
kindex:
- What's New
- Release notes
ms.topic: article
edited: '09/10/2025'
ms.date: '09/28/2026'
permissioned-type: private
---
  
# What's new in the October 2025 Microsoft Game Development Kit - NDA Features  

> [!IMPORTANT]  
> This article includes features that are only available under NDA. For What's New information that doesn't require NDA access, see [What's new in the October 2025 Microsoft Game Development Kit](./whats-new-2510.md). 
  
## Table of contents  
  
[Developer tools](#ID_TOOLS)   
[Samples](#ID_SAMPLES)  

___
<a id="ID_TOOLS"></a>

### Developer tools

#### GDK layout deprecation

The October 2025 and April 2026 GDK releases include both the simplified and legacy layouts. Beginning with the October 2026 GDK, setup installs only the simplified layout by default. The legacy layout can still be selected as an optional installation, but it is deprecated and is no longer the recommended development path.

The legacy layout will no longer be supported and will be removed from the installer starting with the April 2027 GDK release.

#### Visual Studio project templates

Visual Studio project templates have been removed from the GDK installer. Modern functional replacements can now be downloaded at [https://aka.ms/GDKVSExtensions](https://aka.ms/GDKVSExtensions). 

> [!NOTE]
> Visual Studio project templates are still included in the GDK with Xbox Extensions.

#### New /autostop flag for video captures

`wdcapturesession` for console now includes an optional `/autostop` flag that automatically stops video captures when the game closes. This flag only works with the version of `wdcapturesession` that's included in the Xbox console recovery.

___
<a id="ID_SAMPLES"></a>
  
### Samples  

For a complete list of samples included with the Microsoft Game Development Kit (GDK), see [Microsoft Game Development Kit samples](../../development-downloads/gdk-samples-home.md).

