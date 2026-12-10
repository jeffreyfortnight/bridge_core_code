---
author: aablackm
title: "Settings App functions"
description: "The Xbox One Settings App is the primary way for consumers to adjust their console's global configuration settings."
ms.assetid: c0c02c96-5cc1-939e-c37c-f456b5174151
kindex: Settings App functions
ms.topic: article
edited: 10/07/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# Settings App functions
   
  
The Xbox One Settings App represents the primary way for consumers to adjust the global configuration settings of their console. For title developers and testers, while some functionality is replicated by command-line PC console commands, in general, this same app is used for development kit configuration. The following table shows developer-relevant functionality and ways to query configuration data as set by the user.  
   

| Settings App Tile| Setting| Settable using an API or command-line tool| Gettable programmatically at runtime| 
| --- | --- | --- | --- | 
| Network| Set up Wireless Network| No| Standard Windows networking APIs | 
|  | Advanced Settings| No| Standard Windows networking APIs| 
|  | Test Network Connection| No| Standard Windows networking APIs| 
|  | Test Multiplayer Connection| No| Standard Windows networking APIs| 
|  | View Detailed Network Statistics| No| Standard Windows networking APIs| 
| Kinect| Kinect on| No| No | 
|  | Speech recognition on| No| No| 
| Preferences| Show Skype notifications| No| No| 
|  | Show messaging notifications| No| No| 
|  | Show party notifications| No| No| 
|  | Show all other notifications| No| No| 
|  | Play disc automatically| No| No| 
|  | Allow Play To streaming| No| No| 
|  | Record gameplay with Game DVR| No| No| 
|  | From any SmartGlass device| No| No| 
|  | Only from profiles signed in on this Xbox| No| No| 
|  | Don't allow SmartGlass connections| No| No| 
| Display & Sound| TV resolution| No| No | 
|  | Only show my TV's resolutions| No| No| 
|  | Calibrate HDTV| No| No| 
|  | Color depth| No| No| 
|  | Color space| No| No| 
|  | HDMI audio| No| No | 
|  | Optical audio| No| No | 
| About this Xbox| Name| No| No| 
|  | Console info| No| No| 
|  | Restore factory defaults| No| No| 
|  | Language & locale| xbconfig PreferredLanguages | No | 
|  | Time zone| xbconfig TimeZone| Standard Windows APIs | 
|  | Daylight savings on| Standard Windows APIs| Standard Windows APIs | 
|  | Time| When offline, via standard Windows APIs| Standard Windows APIs | 
|  | Date| When offline, via standard Windows APIs| Standard Windows APIs | 
| Developer Settings| Enable devkit| No| No| 
|  | Sandbox ID| xbconfig SandboxId| No| 
|  | Enable profiling for game OS titles| xbconfig ProfilingMode=on | No | 
|  | Crash Dump Type| No| No| 
|  | Delete dump after upload| No| No| 
|  | Console IP| No| Windows networking APIs| 
|  | Tools IP| No| No| 
|  | Kernel version| No| Windows versioning APIs| 
|  | Shell version| No| Windows versioning APIs | 
| Blu-ray| (N/A, no title exposure)| N/A| N/A| 
| Closed captioning| Closed captioning off| [XClosedCaptionSetEnabled](../../../reference/system/xaccessibility/functions/xclosedcaptionsetenabled.md)| [XClosedCaptionProperties](../../../reference/system/xaccessibility/structs/xclosedcaptionproperties.md) | 
|  | Closed captioning on and use default style| No| [XClosedCaptionProperties](../../../reference/system/xaccessibility/structs/xclosedcaptionproperties.md) | 
|  | Closed captioning on and use custom style| No| [XClosedCaptionProperties](../../../reference/system/xaccessibility/structs/xclosedcaptionproperties.md) | 
| Power & startup| Turn Xbox off| xbreboot /S| No| 
|  | Turn off after| No| No| 
|  | Power mode| No| No| 
|  | Wake up Xbox by saying "Xbox on"| No| No| 
|  | Turn on TV and cable or satellite box with console| No| No| 

 
<a id="ID4EHFAC"></a>


## See also  
 [Development environment](../_content/TOC.md)


