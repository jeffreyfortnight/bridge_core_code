---
author: M-Stahl
title: "XAppCapture (API contents)"
description: "Reference material for XAppCapture APIs."
kindex: XAppCapture
ms.author: ddobyns
ms.topic: article
edited: 00/00/0000
applies-to: pc-gdk
ms.date: '08/01/2022'
permissioned-type: public
---

# XAppCapture  
  
Xbox and Desktop include native Broadcasting experiences each with their own rules on which applications can be broadcasted by a user. These APIs will allow the developer to bring up the broadcasting UI as well as detect when the user is broadcasting. The app developer can provide metadata events and states to be saved or broadcasted with the captured video and audio file/stream.  
  
## Functions  
  
| Function | Description |  
| --- | --- |  
| [XAppBroadcastGetStatus](../reference\system\xappcapture\functions/xappbroadcastgetstatus.md) | Retrieves the current status for broadcasting for the device and current app. |  
| [XAppBroadcastIsAppBroadcasting](../reference\system\xappcapture\functions/xappbroadcastisappbroadcasting.md) | Determines whether the app is currently broadcasting. |  
| [XAppBroadcastMonitorCallback](../reference\system\xappcapture\functions/xappbroadcastmonitorcallback.md) | Sets the callback function for [XAppBroadcastRegisterIsAppBroadcastingChanged](../reference\system\xappcapture\functions/xappbroadcastregisterisappbroadcastingchanged.md). The function set here will be called each time the broadcast status changes. |  
| [XAppBroadcastRegisterIsAppBroadcastingChanged](../reference\system\xappcapture\functions/xappbroadcastregisterisappbroadcastingchanged.md) | Register an app broadcast status change event handler. |  
| [XAppBroadcastShowUI](../reference\system\xappcapture\functions/xappbroadcastshowui.md) | Show broadcast UI to app user so that they may start broadcasting activity. |  
| [XAppBroadcastUnregisterIsAppBroadcastingChanged](../reference\system\xappcapture\functions/xappbroadcastunregisterisappbroadcastingchanged.md) | Remove an app broadcast status change event handler. |  
| [XAppCaptureCancelUserRecord](../reference\system\xappcapture\functions/xappcapturecanceluserrecord.md) | Stops and deletes an ongoing GameDVR user recording, started via [XAppCaptureStartUserRecord](../reference\system\xappcapture\functions/xappcapturestartuserrecord.md) and specified by the inputted ID. |  
| [XAppCaptureCloseLocalStream](../reference\system\xappcapture\functions/xappcapturecloselocalstream.md) | Closes and deletes the specified recording stream. |  
| [XAppCaptureCloseScreenshotStream](../reference\system\xappcapture\functions/xappcaptureclosescreenshotstream.md) | Closes a screenshot stream. |  
| [XAppCaptureDisableRecord](../reference\system\xappcapture\functions/xappcapturedisablerecord.md) | Disables video recording for the player. |  
| [XAppCaptureEnableRecord](../reference\system\xappcapture\functions/xappcaptureenablerecord.md) | Enables recording / screenshot for the current user. |  
| [XAppCaptureGetVideoCaptureSettings](../reference\system\xappcapture\functions/xappcapturegetvideocapturesettings.md) | Queries the device's GameDVR settings that include encoding type, color format, resolution, maximum possible recording length, and whether the current user allows captures by games. |  
| [XAppCaptureMetadataAddDoubleEvent](../reference\system\xappcapture\functions/xappcapturemetadataadddoubleevent.md) | Add a metadata event with a double value to your app capture. |  
| [XAppCaptureMetadataAddInt32Event](../reference\system\xappcapture\functions/xappcapturemetadataaddint32event.md) | Add a metadata event with an Int32 value to your app capture. |  
| [XAppCaptureMetadataAddStringEvent](../reference\system\xappcapture\functions/xappcapturemetadataaddstringevent.md) | Add a metadata event with a string value to your app capture. |  
| [XAppCaptureMetadataPurgedCallback](../reference\system\xappcapture\functions/xappcapturemetadatapurgedcallback.md) | Set the callback function to be called when a metadata purge occurs. |  
| [XAppCaptureMetadataRemainingStorageBytesAvailable](../gdk-dev\console-dev\overviews\file-system/storage.md) | Returns the remaining storage available for app capture metadata. Measured in bytes. |  
| [XAppCaptureMetadataStartDoubleState](../reference\system\xappcapture\functions/xappcapturemetadatastartdoublestate.md) | Add a metadata state with a double value to your app capture. |  
| [XAppCaptureMetadataStartInt32State](../reference\system\xappcapture\functions/xappcapturemetadatastartint32state.md) | Add a metadata state with an Int32 value to your app capture. |  
| [XAppCaptureMetadataStartStringState](../reference\system\xappcapture\functions/xappcapturemetadatastartstringstate.md) | Add a metadata state with a string value to your app capture. |  
| [XAppCaptureMetadataStopAllStates](../reference\system\xappcapture\functions/xappcapturemetadatastopallstates.md) | Stops all state events currently active. |  
| [XAppCaptureMetadataStopState](../reference\system\xappcapture\functions/xappcapturemetadatastopstate.md) | Add a state stop for a particular named state to the app capture metadata. |  
| [XAppCaptureOpenScreenshotStream](../reference\system\xappcapture\functions/xappcaptureopenscreenshotstream.md) | Opens a screenshot stream. |  
| [XAppCaptureReadLocalStream](../reference\system\xappcapture\functions/xappcapturereadlocalstream.md) | Reads the contents of the .mp4 file generated by an earlier call to [XAppCaptureRecordTimespan](../reference\system\xappcapture\functions/xappcapturerecordtimespan.md). |  
| [XAppCaptureReadScreenshotStream](../reference\system\xappcapture\functions/xappcapturereadscreenshotstream.md) | Reads a screenshot stream. |  
| [XAppCaptureRecordDiagnosticClip](../reference\system\xappcapture\functions/xappcapturerecorddiagnosticclip.md) | Records a diagnostic clip from your app. |  
| [XAppCaptureRecordTimespan](../reference\system\xappcapture\functions/xappcapturerecordtimespan.md) | Makes a GameDVR recording. |  
| [XAppCaptureRegisterMetadataPurged](../reference\system\xappcapture\functions/xappcaptureregistermetadatapurged.md) | Register an event handler for meta data purge events. |  
| [XAppCaptureStartUserRecord](../reference\system\xappcapture\functions/xappcapturestartuserrecord.md) | Start a recording as if the user had triggered it. |  
| [XAppCaptureStopUserRecord](../reference\system\xappcapture\functions/xappcapturestopuserrecord.md) | Stop and saves an ongoing user recording, started via [XAppCaptureStartUserRecord](../reference\system\xappcapture\functions/xappcapturestartuserrecord.md) and specified by the inputted ID. |  
| [XAppCaptureTakeDiagnosticScreenshot](../reference\system\xappcapture\functions/xappcapturetakediagnosticscreenshot.md) | Takes a diagnostic screenshot from your app. |  
| [XAppCaptureTakeScreenshot](../reference\system\xappcapture\structs/xappcapturetakescreenshotresult.md) | Takes a screenshot. |  
| [XAppCaptureUnRegisterMetadataPurged](../reference\system\xappcapture\functions/xappcaptureunregistermetadatapurged.md) | Remove an event handler for meta data purge events. |  
  
## Structures  
  
| Structure | Description |  
| --- | --- |  
| [XAppBroadcastStatus](../reference\system\xappcapture\structs/xappbroadcaststatus.md) | Describes the state of broadcasting abilities for an app/game. |  
| [XAppCaptureDiagnosticScreenshotResult](../reference\system\xappcapture\structs/xappcapturediagnosticscreenshotresult.md) | App capture screenshot and descriptive information. |  
| [XAppCaptureLocalResult](../reference\system\xappcapture\structs/xappcapturelocalresult.md) | Contains the result from calling XAppCaptureRecordTimespan. |  
| [XAppCaptureRecordClipResult](../reference\system\xappcapture\structs/xappcapturerecordclipresult.md) | Captured video clip and descriptive information. |  
| [XAppCaptureScreenshotFile](../reference\system\xappcapture\structs/xappcapturescreenshotfile.md) | Captured screenshot and descriptive information. |  
| [XAppCaptureScreenshotStream](../reference\system\xappcapture\structs/xappcapturescreenshotstream.md) | Represents a screenshot stream. |  
| [XAppCaptureTakeScreenshotResult](../reference\system\xappcapture\structs/xappcapturetakescreenshotresult.md) | Represents the results of taking a screenshot. |  
| [XAppCaptureUserRecordingResult](../reference\system\xappcapture\structs/xappcaptureuserrecordingresult.md) | Contains the result from calling [XAppCaptureStopUserRecord](../reference\system\xappcapture\functions/xappcapturestopuserrecord.md). |  
| [XAppCaptureVideoCaptureSettings](../reference\system\xappcapture\structs/xappcapturevideocapturesettings.md) | GameDVR video capture settings. |  
  
## Enumerations  
  
| Enumeration | Description |  
| --- | --- |  
| [XAppCaptureMetadataPriority](../reference\system\xappcapture\enums/xappcapturemetadatapriority.md) | Levels of priority for app capture meta data. Used to determine what data is most important when storage constraints are implemented and some meta data must be deleted. |  
| [XAppCaptureScreenshotFormatFlag](../reference\system\xappcapture\enums/xappcapturescreenshotformatflag.md) | Determines the definition quality of the screenshot capture. |  
| [XAppCaptureVideoColorFormat](../reference\system\xappcapture\enums/xappcapturevideocolorformat.md) | The color format used in GameDVR recordings. |  
| [XAppCaptureVideoEncoding](../reference\system\xappcapture\enums/xappcapturevideoencoding.md) | Determines the video encoding type video capture. |  

## Conceptual documentation

- [Game DVR and broadcasting](../../../features/console/game-dvr/gamedvr-broadcast.md)
- [Time-sensitive threads](../../../gdk-dev/console-dev/overviews/threads/time-sensitive-threads.md)
- [What is the Microsoft Game Development Kit?](../../../gdk-dev/intro/introduction.md)
- [Using C# wrappers for GDK APIs in your Unity project](../../../gdk-dev/pc-dev/tutorials/get-started-with-unity-pc/features/gdk-unity-api-wrappers.md)

## See also
[XAppCapture Error Codes](./xappcapture_errors.md)  
[System API reference](../reference\system/gc-reference-system-toc.md)  




