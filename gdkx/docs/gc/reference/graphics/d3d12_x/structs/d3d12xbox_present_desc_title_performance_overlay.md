---
author: sdgmiller
title: "D3D12XBOX_PRESENT_DESC_TITLE_PERFORMANCE_OVERLAY (Xbox One family)"
description: "Defines the extended present desc for title performance overlay."
kindex: D3D12XBOX_PRESENT_DESC_TITLE_PERFORMANCE_OVERLAY
ms.author: copritch
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PRESENT_DESC_TITLE_PERFORMANCE_OVERLAY (Xbox One family)  

Defines the extended present desc for title performance overlay.

## Syntax  
  
```cpp
typedef struct D3D12XBOX_PRESENT_DESC_TITLE_PERFORMANCE_OVERLAY
{
    D3D12XBOX_PRESENT_DESC_TITLE_PERFORMANCE_OVERLAY_FLAGS Flags;
    USHORT RenderResolutionWidth;
    USHORT RenderResolutionHeight;
    USHORT MaxResolutionWidth;
    USHORT MaxResolutionHeight;
} D3D12XBOX_PRESENT_TITLE_PERFORMANCE_OVERLAY;
```
  
### Members  
  
*Flags*  
Type: D3D12XBOX_PRESENT_DESC_TITLE_PERFORMANCE_OVERLAY_FLAGS  
  
Reserved for future use.  Use D3D12XBOX_PRESENT_DESC_TITLE_PERFORMANCE_OVERLAY_FLAGS_NONE (0).
  
*RenderResolutionWidth*  
Type: USHORT  
  
The title's current frame render resolution width.

*RenderResolutionHeight*  
Type: USHORT  
  
The title's current frame render resolution height.
  
*MaxResolutionWidth*  
Type: USHORT  
  
The title's maximum resolution width.

*MaxResolutionHeight*  
Type: USHORT  
  
The title's maximum resolution height.
  
## Remarks

The title performance overlay present extended desc allows titles to provide information about dynamic resolution scaling to the title performance overlay tooling.  This allows titles with in-engine dynamic resolution scaling techniques to show detailed information about the current dynamic resolution in the title performance overlay.  For more details on how this information is used, see the [Title Performance Overlay](https://learn.microsoft.com/gaming/gdk/_content/gc/tools-console/xbox-tools-and-apis/titleperfoverlay/titleperfoverlay) documentation.

## Requirements  
  
**Header:** d3d12_xs.h
  
**Supported platforms:** Xbox Series consoles  
  
## See also

[Title Performance Overlay](https://learn.microsoft.com/gaming/gdk/_content/gc/tools-console/xbox-tools-and-apis/titleperfoverlay/titleperfoverlay)  
[D3D12XBOX_PRESENT_PARAMETERS](./d3d12xbox_present_parameters.md)  
[D3D12XBOX_PRESENT_DESC](../enums/d3d12xbox_present_desc_type.md) 
  

