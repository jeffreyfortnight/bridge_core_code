---
author: aablackm
title: "Media capture"
description: "Views screenshots and videos previously captured by using Xbox Manager."
ms.assetid: 5dbe5119-0bcf-d1b6-665c-5a9379cc6db6
kindex:
- Media capture
- "Xbox Manager, media capture"
ms.topic: article
edited: 10/01/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Xbox Manager: media capture

Use the Media Capture tab to view screenshots and videos that were previously captured by using the Capture Screenshot and Record Video buttons as shown in the following screenshot. 
  
![Screenshot of the Media Capture tab in Xbox Manager](xbom_mediacapture_tab_w_live2.png)  

<a id="ID4ECB"></a>

The following sections provide more information about capturing screenshots and videos.    
   
 * [Capture screenshots](#ID4EIB)  
 * [Record video](#ID4E6C)  

 
<a id="ID4EIB"></a>

   


## Capture screenshots  
   

You can capture screenshots in one of the following formats:

* Lossy - Compressed BMP, up to 1080p
* Lossless - Uncompressed PNG, up to 4K resolution
* Lossless HDR - Uncompressed JXR, up to 4K resolution. This format requires the console to be in HDR mode. If the console is not in HDR mode, Xbox Manager takes screenshots in the non-HDR Lossless format.

> [!NOTE]
> Screenshots on Xbox Series S are limited to 1080p.


You can change the format in Xbox Manager by selecting the **Media Capture** tab and clicking on the Settings tab (gear icon) in the **Capture Panel**.

Xbox Manager retains the format setting if you exit and restart Xbox Manager.

> [!WARNING] 
> Lossless screen captures can cause dropped frames in video captures from Xbox One family consoles.

Complete the following steps to capture a screenshot from the Media Capture tab of Xbox Manager. 
   
1. Open **Xbox Manager GDK** from the **Start** menu shortcut.  
1. Select the console that you want to use to capture a screenshot.  
1. Use the console's controller to set up the scene that you want to capture.  
1. Select the **Capture Screenshot** icon as shown in the following screenshot. It will take a screenshot in the currently selected format.
1. After you've captured your screenshot, you can review the image in the **Media Capture** tab.
 
> [!NOTE] 
> Xbox Manager saves the screenshot in <i>%USERPROFILE%\Pictures\Xbox Manager\Media</i>. The file name is formatted as <i>[console IP | hostname]\_Image\_#.png</i> (or *.bmp, or *.jxp, according to the selected format).

  
   
<a id="ID4E6C"></a>

   


## Record video  

Xbox Manager has two modes of video recording:

### Recording the past X seconds (GameDVR)

This will capture a GameDVR clip of the running title. 
   
 1. Open **Xbox Manager GDK** from the **Start** menu shortcut.  
 1. Select the console that you want to use to record a video.  
 1. Select the length of the recording from the list next to the **Record Video** button as shown in the following screenshot. ![Screenshot of video recording length option in Xbox Manager](xbom_icon_recordvideo_dropdown.png)
> [!NOTE]
> The video is recorded by using the GameDVR function of the console. The time that's indicated is the amount of *previous* gameplay that's recorded, counting backward from the time the **Record Video** button is selected.   
 1. Use the console's controller to set up the scene that you want to record.  
 1. Select **Record Video** as shown in the following screenshot. <br/><br/>![Screenshot of the Record Video button in Xbox Manager](xbom_icon_recordvideo.png)  
 1. After you finish recording, you can review the video in the **Media Capture** tab.
 
 > [!WARNING]
 > Navigating to the Remote Control tab in Xbox Manager causes the GameDVR buffer to reset, which means that GameDVR clips captured after navigating to the Remote Control tab will be truncated until the game has run long enough to refill the buffer.

 > [!WARNING]
 > GameDVR clips are only recorded for running ERA or GDK Game OS game titles, and they are not supported for shared resource applications. If you try to record a video when a game title isn't running, the following error message appears. 


> ```
> Capture failed. Game OS is not running on target console. (0x8C11040D)
> Start a game and retry the command.  
> ```
>    

### Live recording

This will record a live audio and video stream from the console. A user will have direct control over start and stop times. By default, the recording will be in H264 1080@30; when performed from the Remote Control page and streaming in 4k, the recording will be in HEVC 4k@60.

1. To start a live recording, click the ![Screenshot of the live video recording start icon in Xbox Manager](xbom_icon_start_live_recording.png).
1. To stop a live recording, click the ![Screenshot of the live video recording stop icon in Xbox Manager](xbom_icon_stop_live_recording.png).
1. After you finish recording, you can review the video in the **Media Capture** tab.


> [!NOTE] 
> Xbox Manager saves the video in <i>%USERPROFILE%\Pictures\Xbox Manager\Media</i>. The file name is formatted as <i>[console IP | hostname]\_video\_#.mp4</i>. 
 
    
<a id="ID4EKF"></a>


## See also  
[Xbox Manager](./xbom.md)  
[Screen-capture tool (xbcapture.exe)](../commandlinetools/xbcapture.md)


