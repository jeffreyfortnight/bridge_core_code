---
author: M-Stahl
title: "Retrieving crash dumps"
description: "We automatically collect a subset of crash information for titles from retail consoles and Development Kits, and transmit them in the background to the Xbox telemetry services. These crash dumps are available by request to help diagnose issues."
ms.assetid: 57f80a00-365b-4908-b7b7-76107361d02e
kindex:
- Retrieving crash dumps
- crash dumps, retrieving
- crash dumps, local support
- local crash dumps
ms.topic: article
edited: 12/17/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# Retrieving crash dumps


We automatically collect a subset of crash information for titles from retail consoles and Development Kits, and transmit them in the background to the Xbox telemetry services. Only triage dumps are available. Triage dumps are small and include, for example, only the callstacks and the module list. Triage dumps are kilobytes in size, whereas full dumps would be gigabytes in size. Note that only a subset of all crash dumps are collected. The heuristics that are used to determine which crash dumps to collect are intended to provide a representative sample of crash dumps and aren't intended for analyzing crashes individually.  

Finding additional crash dump details for your title can be done via navigating to the Analytics -> Health section under your Product details in Microsoft Partner Center. If accessing this section in Microsoft Partner Center is not an option, you can contact your developer account manager (DAM) if you need to diagnose a crash that occurred on a Retail customer's Xbox console. Provide some or all of the following information to help retrieve the crash dump efficiently.

   *  The SCID, content ID, and product ID of your title  
   *  The approximate time and date when the crash occurred  
   *  The name of the executable file and any DLLs that are running for your title  
   *  Any other information that you think is relevant to the crash you're seeing  


<a id="ID4EFB"></a>

## Local crash dump support  


You can collect crash dumps on your local dev kit instead of sending them to Watson. These crash dumps are written to your title's unified scratch drive (D:\LocalDumps). You can configure your title to collect the following types of local crash dumps by using [Developer Home on the Console (Dev Home)](../tools\tools-console\devhome/devhome.md), [Xbox Manager](../tools\tools-console\xbom/xbom.md) or the [Configuration (xbconfig.exe) tool](../tools\tools-console\commandlinetools/xbconfig.md):   

   *  **None:** No local crash dumps are collected.  
   *  **Triage:** Collects stack traces for all threads, active OS handles, thread information, and information on unloaded modules. Triage dumps are scrubbed of personally identifiable information (PII).  
   *  **Mini:** Collects data segments from all loaded modules, security-token&ndash;related data, thread information, and information on the unloaded modules. Mini dumps aren't scrubbed of PII.  
   *  **Heap:** Provides a full user-mode crash dump of all processes and memory that are running in the Game OS. Although this option provides the most information, it can take a few minutes to write out all the data.  

For on demand memory dumps, [XbWatson](../tools\tools-console\xbWatson/xbwatson.md) allows for generation of these in the Stack dump tab under the Dashboard.

Crash dump files and [quiesce dump files](xbox-game-life-cycle.md#automatic-suspend-failure-dumps) are written to the D:\LocalDumps folder. Crash dump files will be labeled "[process name].exe.[process ID].dmp" and quiesce dump file names will start with "Quiesce....dmp".  

As of the 2210 GDK, GameCore will take ETW CPU sample traces during game suspensions. In the event the game hangs, the trace is saved and stored alongside the minidump in d:\LocalDumps. Apart from the file extension, their filenames will be identical.

 The ETW trace files will also appear in uploaded quiesce hang reports.

## Windows Error Reporting APIs  

Additionally, Windows Error Reporting (WER) APIs are provided that allow developers to specify additional crash artifacts (that is, game logs) to be collected at crash time, along with the crash dump files. Each of the files registered by using [WerRegisterFile](/windows/desktop/api/Werapi/nf-werapi-werregisterfile) will be copied and uploaded along with the crash dump file.   

File passed to WerRegisterFile must be on the title (G:), unified scratch (D:), or title temp (T:) drives.  
  
The maximum number of files that can be registered is WER_MAX_REGISTERED_ENTRIES.  
   
No verification is done on the existence of the file; if a registered file doesn't exist at the time of the crash, it's simply ignored.  
  
Registered files won't be able to be copied at crash time if the game still has an open handle to the file. To prevent this, the game can use an unhandled exception filter to flush the file buffers and close the open handles.  
  
Developers are advised to not include personally identifiable information (PII) in registered files unless it is necessary to debug title crashes.  If PII is included within registered files, there are additional requirements (some detailed in the WerRegisterFile documentation), including:

   *  Files containing PII **must not** be marked with **WER_FILE_ANONYMOUS_DATA**.
   *  Files containing data created by the user **must** be marked with **WerRegFileTypeUserDocument**.
   *  Registered files containing PII must not be retained longer than 30 days, or shared, after they are retrieved from Partner Center.  
   *  Registered files containing PII must be stored securely and destroyed once they are no longer needed for active investigations (or 30 days).
 
  
To remove the file from the registered-files list, call the [WerUnregisterFile](/windows/win32/api/werapi/nf-werapi-werunregisterfile) function.  

For more information about the WER reference, see [WER API reference](/windows/desktop/wer/wer-reference).  

<a id="ID4ECC"></a>



## See also  
 [Xbox console game development (environment and tools)](../_content/TOC.md)



