---
author: sstulman
title: "Manage game streaming (wdgamestream.exe)"
description: "Manages the streaming service to enable remote streaming from a remote devkit."
kindex:
- wdgamestream.exe
- game streaming command line
ms.author: sstulman
ms.topic: article
edited: '08/23/2023'
ms.date: '08/23/2023'
permissioned-type: private
---

# Manage game streaming (wdgamestream.exe)

Use this tool to query whether a console is currently enabled for game streaming and to manage this state.

| Command | Description |  
| :-- | :-- |  
| [startlistening](#wdgamestream_startlistening)              | Devkit starts listening for connections. |
| [stoplistening](#wdgamestream_stoplistening)                | Devkit stops listening for connections. |
| [status](#wdgamestream_status)                              | Queries streaming status of devkit. |
| [listconfigs](#wdgamestream_listconfigs)                    | Lists the streaming base configurations supported. |
| [enableremoteconnect](#wdgamestream_enableremoteconnect)    | Enable remote connect for the specified user. This setting persists across device reboot. |
| [disableremoteconnect](#wdgamestream_disableremoteconnect)  | Disable remote connect for the specified user. This setting persists across device reboot. |
| [remoteconnectstatus](#wdgamestream_remoteconnectstatus)    | Queries the remote connect status for the specified user. |
| [setconfigoverride](#wdgamestream_setconfigoverride)        | Sets stream setting override(s) for the base stream configuration. |
| [clearconfigoverride](#wdgamestream_clearconfigoverride)    | Clears stream setting override(s) that were set from the `setconfigoverride` command. |
| [dumpconfigoverride](#wdgamestream_dumpconfigoverride)      | Writes any stream setting overrides that have been set from the `setconfigoverride` command to the devkit. |

<a id="wdgamestream_startlistening"></a>

## wdgamestream startlistening

Starts listening for direct connect streaming connections on the devkit.

`wdgamestream startlistening [version=<version>] [config=<config>]`

> [!NOTE]
> For best compatibility, it recommended to **not** set `version` or `config`

| Parameter | Description |
| :-- | :-- |
| version | Optional parameter that specifies the protocol version to use. Defaults to the latest protocol version that's supported by the console.
| config  | Optional parameter to specify the stream configuration to use. The default is the highest bitrate configuration that's supported by the targeted Development Kit.

<a id="wdgamestream_stoplistening"></a>

## wdgamestream stoplistening

Stops listening for direct connect streaming connections on the devkit.

`wdgamestream stoplistening`

<a id="wdgamestream_status"></a>

## wdgamestream status

Queries the streaming status of the devkit.

`wdgamestream status [/B] [/S]`

| Option | Description |  
| --- | --- |  
| `/B`  | Specifies bare format. When enabled, the <b>status</b> command only prints a bare output. Bare mode must be used with at least one other flag, indicating which of the status data you want to retrieve (for example, <b>/S</b>). |
| `/S`  | Specifies streaming status only. When enabled, the <b>status</b> command only prints the streaming status of the devkit. |

<a id="wdgamestream_listconfigs"></a>

## wdgamestream listconfigs

List the streaming base configurations supported. Provides a way to list out which streaming configuration options are available from the devkit.

`wdgamestream listconfigs`

<a id="wdgamestream_enableremoteconnect"></a>

## wdgamestream enableremoteconnect

Enable remote connect for the specified user.

`wdgamestream enableremoteconnect accountEmail=xxxx@y.com`

| Option | Description |
| --- | --- |
| `accountEmail` | Required parameter. Specifies the email account for which remote connect should be enabled. Please note that this account must be currently signed in on the Xbox to enable remote connect and should be used when logging into the streaming client. |

<a id="wdgamestream_disableremoteconnect"></a>

## wdgamestream disableremoteconnect

Disables remote connect for the specified user.

`wdgamestream disableremoteconnect accountEmail=xxxx@y.com`

| Option | Description |
| --- | --- |
| `accountEmail` | Required parameter. Specifies the email account for which remote connect should be enabled. Please note that this account must be currently signed in on the Xbox to enable remote connect and should be used when logging into the streaming client. |

<a id="wdgamestream_remoteconnectstatus"></a>

## wdgamestream remoteconnectstatus

Queries the remote connect status for the specified user.

`wdgamestream remoteconnectstatus accountEmail=xxxx@y.com`

| Option | Description |
| --- | --- |
| `accountEmail` | Required parameter. Specifies the email account for which remote connect should be enabled. Please note that this account must be currently signed in on the Xbox to enable remote connect and should be used when logging into the streaming client. |

<a id="wdgamestream_setconfigoverride"></a>

## wdgamestream setconfigoverride

Sets one or more setting override of the base stream configuration. The base stream configuration for direct connect is specified by the `config` parameter of the `startlistening` command. The base stream configuration for remote connect is determined by Xbox services. Setting overrides are applied on `startlistening` for direct connect and on new stream connections for remote connect. Overrides do not persist between reboots and need to be reset after reboot if desired.

`wdgamestream setconfigoverride [maxBitrate=<value>] [minBitrate=<value>] [maxResolution=<value>] [minResolution=<value>] [allowDirectCapture=<true | false>]`

| Option | Description |
| --- | --- |
| `allowDirectCapture` | Optional boolean that enables or disables direct capture. Default value: <i>true</i>. |
| `maxBitrate` | Optional parameter that overrides the maximum bitrate of the stream. Example value: <i>12000000</i>. |
| `minBitrate` | Optional parameter that overrides the minimum bitrate of the stream. Example value: <i>6000000</i>. |
| `maxResolution` | Optional parameter that overrides the suggested maximum resolution of the video stream. Example values: <i>720p</i>, <i>1080p</i>. |
| `minResolution` | Optional parameter that overrides the suggested minimum resolution of the video stream. Example values: <i>720p</i>, <i>1080p</i>. |

<a id="wdgamestream_clearconfigoverride"></a>

## wdgamestream clearconfigoverride

Clears one or more setting override(s) that were set with the `setconfigoverride` command.

`wdgamestream clearconfigoverride [/A] [maxBitrate] [minBitrate] [maxResolution] [minResolution] [allowDirectCapture]`

| Option | Description |
| --- | --- |
| `/A`  | Clears all overrides. |
| `allowDirectCapture` | Optional parameter to clear the direct capture override. |
| `maxBitrate` | Optional parameter to clear the maximum bitrate override. |
| `minBitrate` | Optional parameter to clear the minimum bitrate override. |
| `maxResolution` | Optional parameter to clear the maximum resolution override. |
| `minResolution` | Optional parameter to clear the minimum resolution override. |

<a id="wdgamestream_dumpconfigoverride"></a>

## wdgamestream dumpconfigoverride

Writes all setting overrides that have been set from the `setconfigoverride` command to the devkit.

`wdgamestream dumpconfigoverride`

## See also  

[Manage game streaming (xbgamestream.exe)](../commandlinetools/xbgamestream.md)

[Devkit Command-line tools](./consolecommandlinetools.md)  

[XTF transport errors](../commandlinetools/xtf-transport-errors.md)

