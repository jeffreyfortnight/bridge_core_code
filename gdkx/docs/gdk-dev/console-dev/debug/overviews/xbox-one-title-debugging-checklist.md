---
author: M-Stahl
title: "Xbox One title debugging checklist"
description: "Discusses gathering information about unexpected behavior in titles."
ms.assetid: 8db589ee-b3fe-e00e-051d-81e3911cf177
kindex:
- Xbox One title debugging checklist
- debugging
- debugging,title
- Xbox services, Xbox One title debugging checklist
- Xbox services, user sign-in
- Xbox services, debug
ms.topic: article
edited: 12/17/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# Xbox One title debugging checklist

During title development, programmers, designers, and testers often encounter unexpected behaviors in their titles. Capturing appropriate information about such behaviors is a vital first step in understanding and mitigating them, and in some cases, can even provide self-diagnostic substitutes for support avenues like the [XGD Entertainment Developer Forums](https://forums.xboxlive.com/spaces/22/index.html) or escalation to the developer account manager team. This topic outlines some of the key pieces of prominent configuration and implementation data that support successful investigation and resolution of title implementation issues in a number of frequently encountered areas.  

<a id="ID4E6"></a>

## Basic information for all issues  
  
Certain key pieces of information must be gathered to diagnose all issues, regardless of the nature of the problem. They're as follows.  

* The version of the Game OS that your title was built against  
* The version of the Xbox Recovery on the console that your title is running against  
* The version of the Microsoft Game Development Kit (GDK) software installed on your development PC  
  
Without this information, it might not be possible to reproduce the issue or to identify whether it has already been addressed in a later Microsoft Game Development Kit (GDK) or recovery release than you're using. Note that recoveries are decoupled from Microsoft Game Development Kit (GDK) releases on Xbox One, and titles are encouraged to always run against the latest publicly released "production" recovery.  

<a id="ID4E2B"></a>
  
## Issue reproduction and diagnostic steps: help us help you  
  
The following tables contain lists of both general and feature-area&ndash;specific diagnostic information that can accelerate response to problems and issues seen during development. In many cases, title developers can use this information to resolve their issues independently.   

* [Console setup](#ID4EDC)  
* [Development/runtime environment](#ID4EFG)  
* [Graphics](#ID4ETFAC)  
* [Audio](#ID4EVJAC)  
* [Xbox services and networking](#ID4EEAAE)  
* [Xbox services: specific service or user sign-in](#ID4E2FAE)  
* [Microsoft Store](#ID4ENIAE)  
* [Deployment](#ID4EILAE)  
* [Connected storage and IO](#ID4E1MAE)  
* [Process lifetime management (PLM)](#ID4EGPAE)  
  
<a id="ID4EDC"></a>
  
### Console setup  

| Data to collect | Where to find it/comments | Self-diagnosis tips |
| --------------- | ------------------------- | ------------------- |
| Xbox One recovery version | On the [Xbox Developer Downloads page](https://www.microsoft.com/software-download/devcenter), or if the recovery is successfully installed, on the development kit itself:   **Settings app** > **System** > **Developer settings** > **Shell version**  or from the Microsoft Game Development Kit (GDK)-installed development PC:   `xbconnect [Tools IP address]`, look for the HOST: value. See also [Connect (xbconnect.exe)](../tools\tools-console\commandlinetools/xbconnect.md). | |
| Console type (entitlement) | **Settings app** > **System** > **Developer settings** > **Certificate Type** | |
| Where in the setup process the point of failure occurs | When you report a problem, specify which step presented the failure and any workarounds you attempted.  |  |
  
<a id="ID4EFG"></a>
  
### Development/runtime environment  
  
| Data to collect | Where to find it/comments | Self-diagnosis tips |
| --------------- | ------------------------- | ------------------- |
| GXDK version. |  [Connect (xbconnect.exe)](../tools\tools-console\commandlinetools/xbconnect.md) (read Client Build value), or go to **Control Panel** > **Uninstall or change a program** and then read the Version value for GXDK. gxdk.h also includes a #define _GXDK_VER, indicating the current GXDK version a title is building against. It can be useful to include this information inside a title's debug HUD/UI. | Ensure that the development PC's GXDK version matches that of the compiled app running on Xbox One, as well as the provisioning, through the PC xbprovision tool, of the console itself. |
| Xbox One recovery version. | **Settings app** > **System** > **Developer settings** > **Shell version** or from the Microsoft Game Development Kit (GDK)-installed development PC: `xbconnect [Tools IP address]`, look for the HOST: value. See also: [Connect (xbconnect.exe)](../tools\tools-console\commandlinetools/xbconnect.md). |  |
| Are any non-standard libraries or services, such as evaluation DLLs and test packages, being used? |   |  |
| Output from [Connect (xbconnect.exe)](../tools\tools-console\commandlinetools/xbconnect.md) while the title is running. | From the Microsoft Game Development Kit (GDK)-installed development PC: `xbconnect [Tools IP address] /D` | Client build: Microsoft Game Development Kit (GDK) version in use on the development PC. HOST: Recovery version. SYSTEM: System OS version present on the console&mdash;deployed from the Microsoft Game Development Kit (GDK) through xbprovision. TITLE: Game OS in use by the current title&mdash;matches SYSTEM where the title is loosely deployed.  |
| Stack trace. | Copied from Visual Studio debugger.  | |
| Reproducibility. | Does the issue occur on one console or across multiple consoles? With one or multiple user accounts? Are there any other unique configurations that always cause the issue or that, alternatively, cause the issue not to occur? | |
| Repro steps. | Capture the source code&mdash;ideally a pared-down Visual Studio Solution with appropriate sources&mdash;for example, the pre-configuration steps on the development PC or Xbox One and in-title behavior. | |
| Analogous GDK sample repro? | If there's a GDK sample that demonstrates similar functionality, does the unmodified sample work properly in the XDKS.1 sandbox? If so, does changing the sample's SCID, TitleID, and other information to match the title result in the same behavior in the title's development sandbox? | |
| File System activity. | Download and install [ProcMon](https://technet.microsoft.com/sysinternals/bb896645.aspx) from the Windows [SysInternals](https://technet.microsoft.com/sysinternals/bb545021.aspx) site, and generate a log while the tool you're using is running. Generate the log by using extended information. You can filter the log to the specific tool if you want to, though this might remove useful information. | The log file will show file access errors, and it enables you to identify the file name, path, and any other executables that might be accessing the file. |
| GDK DLL version information. | If the title's build system uses copies of GDK DLLs rather than using them directly from the GDK, ensure that they don't become stale by matching them to the current GDK that the title is built against. You can check versions by running DumpBin from the GDK command prompt with the /HEADERS parameter specified. | Ensure that the timestamp from the DumpBin header information matches the public release date of the GDK you expect to build against, with a maximum variance of two days. |

<a id="ID4ETFAC"></a>
  
### Graphics  

| Data to collect | Where to find it/comments | Self-diagnosis tips |
| --------------- | ------------------------- | ------------------- |
| Can the issue be reproduced on a Windows build of the title? |  | |
| Is the error reproducible with the stock driver instead of running the monolithic driver? | | |
| Does the title receive warnings or errors when running with D3D11_CREATE_DEVICE_DEBUG? | | See the Microsoft Docs article [Software Layers](https://docs.microsoft.com/windows/win32/api/)&mdash;specifically, the section on the D3D11 Debug Layer. |
| Does the behavior change when running with D3D__CpuSingleStepper? | - Create an empty file named D3D__CpuSingleStepper in the layout root. <br/>- Deploy to console (push or pull). <br/>- Run the title with the debug version of the monolithic driver (D3D11_CREATE_DEVICE_DEBUG).<br/>- Note whether the issue still occurs or there are any changes in behavior. <br/>- Delete the D3D__CpuSingleStepper file from the layout and from the console by using `xbdel` or `xbdeploy /s`. </li> |  |
| Command list issue debugging. | Does the issue occur when all command lists are generated on a single thread? Does the issue occur without command lists, if all rendering is performed on the immediate context? | |
| If possible, take a PIX GPU Capture. Does the issue still occur during playback of the capture? | | See the topic [PIX GPU Captures](../tools\tools-console\pix\gpu/pix-gpu-capture.md). |

<a id="ID4EVJAC"></a>
  
### Audio  

| Data to collect | Where to find it/comments | Self-diagnosis tips |
| --------------- | ------------------------- | ------------------- |
| What audio engine is being used? | XAudio2, low-level WASAPI, middleware? See [XAudio2 Overview](./xaudio2-overview.md). | |
| On which CPUs is audio processing running? | The [XAudio2Create](/windows/win32/api/xaudio2/nf-xaudio2-xaudio2create) function has an XAUDIO2_PROCESSOR parameter (will also set WASAPI). SetWasapiThreadAffinityMask function. | |
| What other processing runs on threads that are shared with audio? | xbperf capture: were any cores where the audio processing was occurring at or near 100 percent consumption? | See the  topic entitled [CPU Performance (xbperf.exe)](../tools\tools-console\commandlinetools/xbperf.md). |
| What are the console's audio output format and audio output port? | Output format: **Settings app > Display & sound** > **HDMI audio** and **Optical audio** drop-down settings. You can also query by using the IMMXboxDeviceEnumerator::GetHdAudioChannelCounts Method. Output port: verify whether the receiver is using an optical port (S/PDIF) or HDMI. | |
| What is the audio engine's target output format? | Typically 7.1 48 KHz. For XAudio2, you can specify otherwise by using the [IXAudio2::CreateMasteringVoice Method](/windows/win32/api/xaudio2/nf-xaudio2-ixaudio2-createmasteringvoice). | |
| Are the audio artifacts or issues specific to certain pieces of content? | If so, do these pieces of content play successfully in audio samples? If these assets are compressed, do the artifacts remain when the content is played as uncompressed pulse-code modulation (PCM)? |  |
| Describing and capturing samples of artifacts. | Do any of the following describe the audible artifacts? <br/>- *Clipping:* the audio is playing louder than the console can represent = "distortion"; shaved-off peaks of waveforms. <br/>- *Dropouts:* the entire audio output falls silent. If this occurs, for how many samples? <br/>- *Partial dropouts:* one or more voices fall silent, but the overall mix remains. If this occurs, for how many samples? <br/>- *Digital noise:* the audio becomes unintelligible and uncorrelated with actual source content. <br/>- *Partial digital noise:* one or more voices play as "static," while the overall mix remains in the background. <br/>- *Discontinuities:* some samples have been eliminated; the audio jumps to another location in a playback stream. | |

<a id="ID4EEAAE"></a>
  
### Xbox services and networking  

| Data to collect | Where to find it/comments | Self-diagnosis tips |
| --------------- | ------------------------- | ------------------- |
| Sandbox ID | **Settings app** > **System** > **Developer settings** > **Sandbox ID**, or with the remote command `xbconfig SandboxId`. Set by using the remote command `xbconfig SandboxId=DesiredId` (console reboot required to apply). | Ensure that the console's sandbox matches that of the configured title. |
| Service Configuration ID (SCID) |  | See the topic entitled [Setting Up Sandboxes](../services\fundamentals\sandboxes/live-setting-up-sandboxes.md). |
| TitleID | | See the topic entitled [Setting Up Sandboxes](../services\fundamentals\sandboxes/live-setting-up-sandboxes.md). |
| NAT Type report | **Settings app** > **Network** > **"NAT Type:"** Additionally, note whether the kit is connected; for example, to an internal corporate network or directly to the internet. | |
| Connection status from Network Troubleshooter | **Settings app** > **Network** > **Test network connection** | |
| Connection status from Multiplayer Troubleshooter | **Settings app** > **Network** > **Test multiplayer connection** | Ensure that the console is successfully getting a Teredo address. |
| Fiddler trace |  | See the topic entitled [Fiddler on Xbox One consoles](../features\console\networking\tools/fiddler-setup-networking.md). |

<a id="ID4E2FAE"></a>
  
### Xbox services: specific service or user sign-in  

| Data to collect | Where to find it/comments | Self-diagnosis tips |
| --------------- | ------------------------- | ------------------- |
|User (XUID/Gamertag).  |  |  |
|Specific user settings.   |For example, privacy and country/region.   |  |
|Which service?   |  |  |
|Does the sample for this service work?  |Does it work with arbitrary users? This particular user?  |  |

<a id="ID4ENIAE"></a>

### Microsoft Store  

| Data to collect | Where to find it/comments | Self-diagnosis tips |
| --------------- | ------------------------- | ------------------- |
|User account&mdash;email address and password&mdash;with access to the sandbox containing the product where the issue is occurring.   |  |  |
|Title's ProductID.|  |  |
|Offer's ProductID that's demonstrating issues.   |  |  |
|Does the issue replicate with the In-Game Store sample? |Change the sample to the title's SCID, TitleID, and ProductID&mdash;do you get the same behavior as in the title?   |  |

<a id="ID4EILAE"></a>
  
### Deployment

| Data to collect | Where to find it/comments | Self-diagnosis tips |
| --------------- | ------------------------- | ------------------- |
|Style in use (push or pull) |  |  |
|Trace logs |Download and install <a href="https://technet.microsoft.com/sysinternals/bb896645.aspx">ProcMon</a> from the Windows <a href="https://technet.microsoft.com/sysinternals/bb545021.aspx">SysInternals</a> site, and generate a log while the tool you're using is running. Generate the log by using extended information. You can filter the log to the specific tool if you want to, though this might remove useful information.  |The log file will show file access errors, and it enables you to identify the file name, path, and any other executables that might be accessing the file.   |

<a id="ID4E1MAE"></a>

### Connected storage and IO  

For additional troubleshooting tips, see the table [Xbox services and networking](#ID4EEAAE) earlier in this topic.   

| Data to collect | Where to find it/comments | Self-diagnosis tips |
| --------------- | ------------------------- | ------------------- |
|Trace logs. |Use Event Tracing for Windows (ETW) events.   |  |
|Can Internet Explorer sync data on the same console for the same user?   |  |  |

<a id="ID4EGPAE"></a>

### Process lifetime management (PLM)  

| Data to collect | Where to find it/comments | Self-diagnosis tips |
| --------------- | ------------------------- | ------------------- |
| Is the behavior the same with or without an attached debugger? | |  |
| Is the issue reproducible when PLM watchdogs are disabled? | xbapp.exe debug {PFN}. Alternatively, apps launched through the Visual Studio F5 command are also marked for debug and will disable the watchdog time. | See the topic [Application Management (xbapp.exe)](../tools\tools-console\commandlinetools/xbapp.md). | 




