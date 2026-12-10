---
author: sdgmiller
title: "IDXGIOutput (Xbox Series consoles)"
description: "An `IDXGIOutput` interface represents an adapter output (such as a monitor)."
kindex: IDXGIOutput
ms.author: copritch
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIOutput (Xbox Series consoles)  
  
An `IDXGIOutput` interface represents an adapter output (such as a monitor).  
  
## Syntax  
  
```cpp  
class IDXGIOutput : public IDXGIObject  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [FindClosestMatchingMode](./methods/idxgioutput_findclosestmatchingmode.md) | Finds the display mode that most closely matches the requested display mode. |  
| [GetAspectRatio](./methods/idxgioutput_getaspectratio.md) | Gets the display aspect ratio. |  
| [IDXGIOutput::GetDesc](./methods/idxgioutput_getdesc.md) | Get a description of the output. |  
| [GetDisplayModeList](./methods/idxgioutput_getdisplaymodelist.md) | Gets the display modes that match the requested format and other input options. |  
| [GetDisplayModeListX](./methods/idxgioutput_getdisplaymodelistx.md) | Gets the display modes that match the requested format and other input options. |  
| [GetDisplaySurfaceData](./methods/idxgioutput_getdisplaysurfacedata.md) | Gets a copy of the current display surface. |  
| [GetFrameStatistics](./methods/idxgioutput_getframestatistics.md) | Gets statistics about recently rendered frames. |  
| [GetGammaControl](./methods/idxgioutput_getgammacontrol.md) | Gets the gamma control settings. |  
| [GetGammaControlCapabilities](./methods/idxgioutput_getgammacontrolcapabilities.md) | Gets a description of the gamma-control capabilities. |  
| [GetRefreshRate](./methods/idxgioutput_getrefreshrate.md) | Gets the display refresh rate. |  
| [ReleaseOwnership](./methods/idxgioutput_releaseownership.md) | Releases ownership of the output. |  
| [SetDisplaySurface](./methods/idxgioutput_setdisplaysurface.md) | Changes the display mode. |  
| [SetGammaControl](./methods/idxgioutput_setgammacontrol.md) | Sets the gamma controls. |  
| [TakeOwnership](./methods/idxgioutput_takeownership.md) | Takes ownership of an output. |  
| [WaitForVBlank](./methods/idxgioutput_waitforvblank.md) | Halt a thread until the next vertical blank occurs. |  
  
  
## Remarks  
  
To see the outputs available, use [IDXGIAdapter::EnumOutputs](../IDXGIAdapter/methods/idxgiadapter_enumoutputs.md).  
  
## Requirements  
  
**Header:** d3d12_xs.h    
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  
[IDXGIAdapter](../IDXGIAdapter/idxgiadapter.md)  
  


