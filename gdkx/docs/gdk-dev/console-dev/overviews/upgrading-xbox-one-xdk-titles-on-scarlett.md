---
author: KevinAsgari
title: "Upgrading your Xbox One Software Development Kit title on Xbox Series consoles"
description: "Describes how an Xbox One Software Development Kit title can detect that it's running on Xbox Series X&#124;S."
kindex:
- Upgrading your Xbox One Software Development Kit title on Xbox Series Devices
- "Xbox Series X&#124;S Devices, Upgrading your Xbox One Software Development Kit title on"
- "Xbox One Software Development Kit, Upgrading your title for Xbox Series Devices"
ms.author: cmarais
ms.topic: article
edited: 03/10/2021
ms.date: '08/01/2022'
permissioned-type: private
---

# Upgrading your Xbox One Software Development Kit title on Xbox Series consoles  

This topic describes how an Xbox One Software Development Kit title can detect that it's running on Xbox Series X&#124;S. The title can then use this information to provide an improved experience while still operating in backward compatibility mode.  
  
Xbox One Software Development Kit titles can content-update their Xbox One game to take advantage of approximately 80 percent of the power of the new Xbox consoles without having to, for example, upgrade to the Microsoft Game Development Kit (GDK) or the new shader compiler. Xbox One Software Development Kit titles can't access new platform features such as DirectX 12 Ultimate.  
  
This topic describes how you can detect that you're running on Xbox Series consoles and describes the limitations of Xbox One Software Development Kit titles running in backward compatibility mode versus an Xbox Series X&#124;S native title built using the Microsoft Game Development Kit (GDK).  
  
This topic also explains how developers can enable additional experiences when they are running on Xbox Series consoles. These features include Quick Resume, AutoHdr, AnisoBoost and VsyncMode.  
  
This topic doesn't apply to titles that are already on the Microsoft Game Development Kit (GDK). We require Xbox One Microsoft Game Development Kit (GDK) titles that were released before the 2020.06 Microsoft Game Development Kit (GDK) (the first approved Microsoft Game Development Kit (GDK) for Xbox Series consoles) to upgrade to the 2020.06 Microsoft Game Development Kit (GDK) or later.  

<a id="introduction"></a>

## Introduction  
  
As of the 2020.06 recovery, Xbox One Software Development Kit titles can detect whether they're running on Xbox Series X or Xbox Series S via an official API. This requires only simple updates to your title's code and *AppxManifest* file along with packaging by using a 2018.07 QFE tools installer.  
  
While there's no specific requirement to upgrade the Xbox One Software Development Kit that you originally shipped with to take advantage of the new capabilities, allocating more than 5 GB of RAM requires that your title is built against the 2017.06 or later Xbox One Software Development Kit.  
  
Xbox One Software Development Kit titles can be deployed to an Xbox Series X Dev Kit in the usual ways, with the kit set to the "Xbox Series X" or "Lockhart" mode.  
  
Push-deploying the title to the retail NVMe SSD is critical for testing. The faster drive can flood the CPU with decompression work, causing frame stutters that don't occur on Xbox One consoles.  
  
You or your publisher must thoroughly test the title update on an Xbox Series X Dev Kit running in Xbox Series X and Lockhart modes and Xbox One consoles. The Xbox backward compatibility team won't test content updates that use the "Xbox Series X&#124;S-aware" mode, which is created when some settings are added to the *AppxManifest* file in Xbox One Software Development Kit titles.  
  
2018.07 is the final Xbox One Software Development Kit release. There are no plans for additional features. Support is now limited only to critical bug fixes that have no workaround. We strongly encourage you to upgrade the Microsoft Game Development Kit (GDK) for future titles.  

 [Return to the top of this topic.](#top)

<a id="marketing"></a>

## Marketing  
  
A content update for an Xbox One Software Development Kit title can't use the full power or feature set of the new Xbox Series consoles. While an Xbox One Software Development Kit title that's taking advantage of these options would be eligible for marketing and promotion around enhancements, it won't qualify for any specific branding that's applicable to Xbox Series X&#124;S native content updates that are built with the Microsoft Game Development Kit (GDK).  
  
 [Return to the top of this topic.](#top)

<a id="recommendations"></a>

## Recommendations  

We strongly recommend that titles implement Dynamic Resolution Scaling (DRS). It maximizes resolution while minimizing dropped frames. However, you should take care to ensure that you're not incorrectly constrained by Xbox One resolution limits on the new Xbox Series consoles.  
  
You'll need to decide what your title should do with the extra CPU, GPU, memory, and IO speed. However, we do recommend offering the player options as follows.  
  
1. A double frame rate "Performance" option:  
   1. Be aware, however, that Xbox One Software Development Kit titles that are running on Xbox Series X&#124;S are only capable of unlocking approximately 80 percent of the GPU performance. Not all hardware components have doubled in performance; for example, bandwidth.  
   1. This means that Xbox Series S might reasonably run Xbox One&nbsp;S titles at double the frame rate and perhaps at a resolution of 1080p. Xbox Series X, however, might struggle to match the same resolution as Xbox One&nbsp;X. Some decrease in resolution might be required to consistently achieve frame time.  
2. "Resolution" option, if perhaps only for Xbox Series S:  
   1. The same frame rate, but 1080p should be an achievable minimum, with a maximum resolution of 1440p or greater. The title might use HD textures on Xbox Series S and implement a 4K heads up display.  
   1. The Xbox One&nbsp;X version of your title might already be achieving sufficiently high resolutions that a "Resolution" option on Xbox Series X makes little sense. 
   1. We don't recommend that the title attempt to implement resolutions higher than 4K.  
3. An "Enhanced" option:  
   1. We recommend that Xbox Series S runs at a minimum of 1080p, so some of the additional GPU power might be spent on resolution. On Xbox Series X, some small amount of additional GPU power might allow a fixed 4K resolution. 
   1. A significant portion of the additional power that's available on the new Xbox Series consoles can be used, for example, for multiple upgrades, longer draw distances, more NPCs, higher resolution shadows/more shadow casting lights, and better texture filtering.  
  
We recommend that if multiple options are implemented, "Performance" should be the default option.  
  
 [Return to the top of this topic.](#top)

<a id="detecting-scarlett-devices"></a>

## Detecting Xbox Series consoles  
  
Xbox One Software Development Kit titles become "Xbox Series X&#124;S-aware" by adding the following setting to their *AppxManifest* file.  
  
```xml
<Application Id="App" Executable="?.exe" EntryPoint="?.App"> 
  <Extensions> 
     <mx:Extension Category="xbox.compatibility">  
  <mx:XboxCompatibility MaxConsoleType="Xbox_Series_X"/>  
     </mx:Extension>  
  </Extensions>  
</Application>  
```
  
#### 2017.06 Xbox One Software Development Kit and later  
  
When the title is "Xbox Series X&#124;S-aware", `GetConsoleType()` can return three values that aren't present in the `CONSOLE_TYPE` enumeration that's provided by the XDK header. You'll need to add the following definitions to your title's code.  
  
```cpp
#define CONSOLE_TYPE_XBOX_LOCKHART        (CONSOLE_TYPE)5  
#define CONSOLE_TYPE_XBOX_SERIES_X        (CONSOLE_TYPE)6  
#define CONSOLE_TYPE_XBOX_SERIES_X_DEVKIT (CONSOLE_TYPE)7  
```
  
These values aren't returned if a title isn't "Xbox Series X&#124;S-aware."  
  
#### Pre-2017.06 Xbox One Software Development Kit  
  
The `GetConsoleType()` function and the `CONSOLE_TYPE` enumeration didn't exist prior to the 2017.06 Xbox One Software Development Kit. Titles on older Xbox One Software Development Kits should use `GetProcAddress` to find the `GetConsoleType()` function in *kernelx.dll*. The following is an example.  
  
```cpp
typedef enum CONSOLE_TYPE 
{ 
  CONSOLE_TYPE_UNKNOWN = 0, 
  CONSOLE_TYPE_XBOX_ONE = 1, 
  CONSOLE_TYPE_XBOX_ONE_S = 2, 
  CONSOLE_TYPE_XBOX_ONE_X = 3, 
  CONSOLE_TYPE_XBOX_ONE_X_DEVKIT = 4, 
  CONSOLE_TYPE_XBOX_LOCKHART = 5, 
  CONSOLE_TYPE_XBOX_SERIES_X = 6, 
  CONSOLE_TYPE_XBOX_SERIES_X_DEVKIT = 7  
} CONSOLE_TYPE; 
 
typedef CONSOLE_TYPE (*PGCT)(); 

PGCT pGCT = (PGCT)GetProcAddress(GetModuleHandle(TEXT("kernelx.dll")), "GetConsoleType"); 

CONSOLE_TYPE consoleType = pGCT ? pGCT() : CONSOLE_TYPE_UNKNOWN; 
```
  
`GetProcAddress` only fails on Xbox One consoles&mdash;never on Xbox Series S or Xbox Series X consoles.  
  
In some specific graphics cases, a title must know the actual console on which it's running, and which compatibility mode is in effect on that console. For such cases, the title can assume that an Xbox Series S console runs in Xbox One&nbsp;S compatibility mode, and that an Xbox Series X console runs in Xbox One&nbsp;X compatibility mode.  

 [Return to the top of this topic.](#top)

<a id="delivering-device-specific-assets-using-intelligent-delivery"></a>

## Delivering console-specific assets by using Intelligent Delivery  
  
Intelligent Delivery allows titles to specify groupings of assets, called *chunks*, to specific consoles by using tags in a *layout.xml* file as shown in the following example.  
  
```xml
<Chunk Id="2001" Devices="Xbox-Durango"> 
    <FileGroup DestinationPath="\Data\Maps\XboxOneOnly\LightMaps" SourcePath="Y:\Maps\Level1\XboxOneOnly\ResLightMaps" Include="*.map"/> 
</Chunk> 

<Chunk Id="2002" Devices="Xbox-Scorpio"> 
    <FileGroup DestinationPath="\Data\Maps\Scorpio\HiResLightMaps" SourcePath="Y:\Maps\Level1\Scorpio\HiResLightMaps" Include="*.map"/> 
</Chunk> 
```

By default, assets labeled `Devices="Xbox-Durango"` will be installed to Xbox Series S consoles. Assets labeled `Devices="Xbox-Scorpio"` will be delivered to Xbox Series X consoles.  
  
If you want your title to get access to `Scorpio`-specific assets on Xbox Series S, you can update the title's layout to look like the following example.  

```xml
<Chunk Id="2001" Devices="Xbox-Durango"> 
    <FileGroup DestinationPath="\Data\Maps\XboxOneOnly\LightMaps" SourcePath="Y:\Maps\Level1\XboxOneOnly\ResLightMaps" Include="*.map"/> 
</Chunk> 

<Chunk Id="2002" Devices="Xbox-Scorpio;Xbox-Lockhart"> 
    <FileGroup DestinationPath="\Data\Maps\Scorpio\HiResLightMaps" SourcePath="Y:\Maps\Level1\Scorpio\HiResLightMaps" Include="*.map"/> 
</Chunk> 
```

Using the `Xbox-Lockhart` and `Xbox-Anaconda` consoles requires updated tools from the 2018.07 Xbox One Software Development Kit tools QFE15.  
  
 [Return to the top of this topic.](#top)

<a id="performance-features-and-resources-when-running-an-xbox-one-xdk-title-on-a-scarlett-device"></a>

## Performance, features, and resources when running an Xbox One Software Development Kit title on Xbox Series consoles  

Xbox One Software Development Kit titles run in backward compatibility mode. As a result, they have no access to the following:  
  
1. DirectX 12 Ultimate features:  
   1. Variable Rate Shading (VRS)
   1. DirectX Raytracing (DXR) or the raytracing intrinsics
   1. Sampler Feedback for Streaming (SFS)
2. All Navi2-specific optimizations (the following, for example):  
   1. Deferred primitive batch binning
   1. fp16
   1. wave32
   1. 999e5 renderable format
3. Optimal tile modes for Xbox Series X and Xbox Series S  
4. DirectStorage and the Memory Decompression Unit  
  
On Xbox Series X and Xbox Series S, titles get seven CPU cores at 3.6 GHz, SMT-disabled, approximately 80 percent GPU performance, and 2 GB/s of file read speed. It's important to note that Xbox One Software Development Kit titles can also run from an external USB 3.0 flash drive with IO performance significantly less than the internal NVMe SSD.  
  
Prior to the 2017.06 Xbox One Software Development Kit, title-accessible memory on all consoles is fixed at 5 GB. If the title is built against the 2017.06 Xbox One Software Development Kit or later, on Xbox One&nbsp;X, it can be configured up to 9 GB via the `TitleMemory` setting in the *AppxManifest*. "Xbox Series X&#124;S-aware" titles are automatically given 7.5 GB on Xbox Series S and 9 GB on Xbox Series X, starting with the 2020.10 recovery.  
  
Previously a method of raising the limit was described on the Xbox Series S and Xbox Series X consoles via the *AppxManifest*, but this is no longer required. Support for Xbox Series X&#124;S-specific `TitleMemory` settings was removed in 2018.07 Xbox One Software Development Kit Tools QFE15. If Xbox Series X&#124;S-specific memory settings remain in the *AppxManifest*, the OS ignores them. However, the `makepkg` tool reports an error. You need to remove the settings before packaging.  
  
Neither the Xbox Series S console nor the Xbox Series X console features ESRAM. When running on these consoles, it's important that titles take the Xbox One&nbsp;X code path, avoiding copies that were needed for ESRAM but are redundant on the new Xbox consoles. You might want to continue aliasing render targets, particularly on Xbox Series S.  
  
 [Return to the top of this topic.](#top)

<a id="deprecated-functions"></a>

## Deprecated functions  

`GetGpuHardwareConfigurationX` is deprecated and shouldn't be used. Titles should instead use `GetConsoleType`.  

 [Return to the top of this topic.](#top)

<a id="testing"></a>

## Testing  

You or your publisher is responsible for testing the title update. When testing compatibility, we highly encourage you to use the latest preview of the 2020.10 (or later) recovery.  
  
We recommend a full play-through, running from the retail NVMe SSD. With significantly enhanced CPU and GPU performance, it's possible that race conditions might be exposed that haven't been encountered on Xbox One consoles.  
  
It's likely that the NVMe SSD will deliver data sufficiently quickly that CPU decompression will be the bottleneck when loading from the hard drive. You should push-deploy your title to the retail NVMe SSD, and check that CPU decompression isn't causing spikes and dropped frames.  
  
File-read speed can vary considerably, depending on whether the title is running on the internal NVMe SSD or an external USB 3.0 flash drive.  
  
 [Return to the top of this topic.](#top)

<a id="tile-modes"></a>

## Tile modes  

Xbox Series S uses Xbox One&nbsp;S tile modes; Xbox Series X uses Xbox One&nbsp;X tile modes. The 1D tile mode that we recommend for textures is the same on both Xbox One consoles. As a result, textures that are packaged with 1D tiling don't need to change when they're running on Xbox Series consoles in backward compatibility mode.  

 [Return to the top of this topic.](#top)

<a id="tools"></a>

## Tools  

In general, you only need an updated Tools Xbox One Software Development Kit to package your title. We have released the 2018.07 Xbox One Software Development Kit QFE14. It contains an updated tools installer only to provide the tooling for the base Xbox Series consoles capabilities in the `AppxManifest` settings. As previously mentioned, the 2018.07 QFE15 tools release contains the update to enable intelligent installation capabilities for Xbox Series consoles.  
  
Install the latest tools QFE so that you have the current version of `makepkg`. It can interpret the "Xbox Series X&#124;S-aware" manifest settings.  
  
#### GPU Captures using PIX  
  
To use PIX for GPU Captures on an Xbox Series X Dev Kit, you must use the PIX from the Xbox One Software Development Kit to capture. However, playback must be on a Microsoft Game Development Kit (GDK) PIX. To play back these captures, use the August (2020.08) or later Microsoft Game Development Kit (GDK).  
  
#### CPU Captures using PIX  
  
To use PIX for CPU Captures on an Xbox Series X Dev Kit, you can use the same 1807 version of PIX that was installed when you got the Tools Xbox One Software Development Kit update to support packaging the title.  

 [Return to the top of this topic.](#top)
  
<a id="additional-settings"></a>

## Additional settings  

A title can also be configured to take advantage of some Xbox Series X&#124;S features whether or not it is Xbox Series X&#124;S aware. Four override options are available in the manifest:  

```xml
<mx:XboxCompatibility MaxConsoleType="Xbox_Series_X" 
                      AnisoBoost="false" 
                      AutoHdr="true" 
                      VsyncMode="title" 
                      EnableQuickResume="true"/>
```

### AnisoBoost & VsyncMode  

Anisotropic texture filtering is forced to 16 times when running titles in backward compatible mode. Additionally, frame presentation is automatically synchronized to vertical blank. Titles that call `Present()` with `SyncInterval=0` behave as if they had instead passed `SyncInterval=1`.  
  
Turning off forced anisotropic filtering might be particularly important for titles that are trying to achieve double frame rate. Additionally, titles can specify `VsyncMode="double"` to double the normal rate of presentation. The effect of these modes is summarized in the following table.  

| **VsyncMode** | **SyncInterval=0** | **SyncInterval=1** | **SyncInterval=2** |
| ------------- | ------------------ | ------------------ | ------------------ |
| `system (default)` | 60 Hz | 60 Hz | 30 Hz |
| `title` | Unlocked | 60 Hz | 30 Hz | 
| `double` | Unlocked | 60/120 Hz<sup>&dagger;</sup> | 60 Hz  |
  
<sup>&dagger;</sup>Depending on display support and system configuration  

The `double` mode enables higher frame rates without code changes to the title (though a proper implementation often will require some changes to be made). Additionally, the `double` mode enables support for 120 Hz presentation, subject to some limitations. The display must support a refresh rate of 120 Hz, and the console must be configured to output 120 Hz in the TV & display options section of Settings. If either of these conditions isn't met, the title's presentation rate remains limited to 60 Hz. A title can infer the current presentation rate by calling `DXGIXGetFrameStatistics()` and comparing sequential frames (specifically the `GPUTimeVSync` and `VSyncCount` fields).  
  
### AutoHdr  

While most existing titles in the catalog have auto-HDR enabled at the platform and service level, titles coming into the catalog after November 1, 2020 have auto-HDR disabled by default. `AutoHdr="true"` overrides this and enables the title to run with auto-HDR on, provided that the console setting is also on.  

### EnableQuickResume  

Like AutoHdr, many existing backward compatible titles in the catalog have Quick Resume enabled at the platform level. For titles without this feature enabled by default, `EnableQuickResume="true"` overrides this, enabling Quick Resume on Xbox Series consoles.  

Quick Resume is dependent on the title's ability to successfully support suspend & resume and allows the title to be quickly restored and resumed making it easier to jump back into playing the title.  

 [Return to the top of this topic.](#top)