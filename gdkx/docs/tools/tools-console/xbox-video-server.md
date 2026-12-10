---
author: aablackm
title: "Xbox video server"
description: "Describes how the Xbox console's video server can be used to share video and audio to third-party tools"
kindex:
- video server
- Xbox video server
- ffmpeg video server
- VLC
- OBS
ms.topic: article
edited: 01/22/2021
ms.date: '08/01/2022'
permissioned-type: private
---

# Xbox video server

This topic describes how the Xbox console's video server can be used to share video and audio to third-party tools; this capability supplements the Xbox Manager Remote Control feature. The video server generates an industry-standard RTSP stream that can be consumed by other tools. The video stream is either H264 1080p@30 or HEVC 4k@60, and the audio stream is always stereo AAC.


## VLC Media Player

This tool has excellent RTSP support. To view a console in it, go to **Media** > **Open Network Stream**, and in the **Open Media** window, open the **Network** tab and specify a URI of the following form: 
* rtsp://consolename:11442/video/live
* rtsp://consolename:11442/video/live4k 

VLC will default to using the UDP transport. However, if the network configuration does not support UDP, VLC will fall back to TCP after 10 seconds. 

To reduce the maximum packet size, use [xbconfig.exe](./commandlinetools/xbconfig.md) to set `VideoServerMaxPacketSize` from its default value of 1300 bytes to a value from 500 to 1400 bytes.

## ffmpeg
Use this tool or its open-source version [ffmpeg  tool](https://ffmpeg.org/) to capture audio and video streams from the console directly to a file. 

For example, to capture a 30-second sequence from an Xbox console to a file named *test.mp4*, you would use the following command:

`ffmpeg.exe -y -t 30 -i rtsp://consolename:11442/video/live -acodec copy -vcodec copy test.mp4`


We recommend adding -rtsp_transport tcp to the command line to help ensure a successful connection since ffmpeg defaults to RTSP over UDP which may not be compatible with all network types.

> [!NOTE]
>To improve audio sync for some video readers, avoid using the `-avoid_negative_ts make_zero` flag option on ffmpeg.

## OBS Studio
The remote video stream from a console can be turned into a camera in OBS. This allows broadcasting to multiple users and recording multiple consoles simultaneously, for example, for multiplayer. To create a "console camera", do this:
1. Click **+** underneath the **OBS Sources** window.
1. Click **Media Source**.
1. Create **New**, name it after the console (or anything else), and click **OK**.
1. Clear the **Local File** option.
1. Clear **Restart playback**.
1. Select **Use hardware decoding when available**. This is optional but recommended.
1. In the **Input** field, enter rtsp://consolename:11442/video/live or a similar URL.
1. Click **OK**.

Your console is now just another source device in OBS.

> [!NOTE]
>ffmpeg and OBS now require the IPv6 address of a console to work with our RTSP server. On some networks or over a VPN it may be necessary to specify the IPv6 address of a console for these tools to connect.

## See also

[Xbox console game development: environment and tools  ](gc-tools-console-toc.md)  

[ff mpeg](https://ffmpeg.org/)  

