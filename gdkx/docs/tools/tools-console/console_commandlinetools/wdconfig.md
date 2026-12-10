---
author: KevinAsgari
title: "Configuration and settings management (wdconfig.exe)"
description: "Configures and changes settings on the console."
kindex: wdconfig.exe
ms.topic: article
edited: 01/12/2021
ms.date: '08/01/2022'
permissioned-type: private
---

# Manage user accounts (wdconfig.exe) 

Use this tool to configure and change settings on the console. 

| Command | Description |
| --- | --- |
| [export](#wdconfig_export) | Exports all setting values to a file or prints them |
| [import](#wdconfig_import) | Imports all setting values from a file |
| [set](#wdconfig_set) | Assigns a value to a setting |
| [query](#wdconfig_query) | Queries a setting for its value |

<a id="wdconfig_export"></a>

## wdconfig export 

Exports to a file the current values of all settings that are available on the device or prints them to the screen if no file name is provided. 

```wdConfig export [<filename>]``` 

| Option | Description |
| --- | --- |
| `filename` | The file to export settings to |

<a id="wdconfig_import"></a>

## wdconfig import 

Imports all settings from values stored in a file. 

```wdConfig import <filename>```

| Option | Description |
| --- | --- |
| `filename` | The file to import settings from |

<a id="wdconfig_set"></a>

## wdconfig set 

Assigns a value to the specified setting on the target device. Multiple settings are supported. Calling `set` with no value displays information about the setting. Calling `set` with no setting names displays information about all settings.

```wdConfig set [(<name>[=<value>])+]```

| Option | Description |
| --- | --- |
| `name` | The name of a setting |
| `value` | The value to assign to the setting |

<a id="wdconfig_query"></a>

## wdconfig query 

Queries one or more settings for values on the target device. Calling `query` with no setting names displays information about all settings. 

```wdConfig query [(<name>)+]```

| Option | Description |
| --- | --- |
| `name` | The name of a setting |

## wdconfig console settings

The following tables list the settings and supported values for each setting on the console.

### Audio settings

| Setting name | Description | Supported values |
| --- | --- | --- |
| AudioBitstreamFormat | Audio bitstream output setting. | DTS \| DolbyDigital \| DolbyAtmos \| DTSX
| HDMIAudio | HDMI audio output setting. | Off \| Stereo \| 51 \| 71 \| Bitstream
| HDMIorOpticalAudioHeadset | Set to true if using an HDMI or optical audio headset. | true \| false |
| HeadsetFormat | Audio format for headset audio. | StereoHeadset \| WindowsSonicHeadset \| DolbyAtmosHeadset \| DTSXHeadset
| IsHDAudioMutedWithHeadset | HDMI is muted if headset is plugged in. | true \| false
| OpticalAudio | Optical audio output setting. | Off \| Stereo \| Bitstream

### Debug settings

| Setting name | Description | Supported values |
| --- | --- | --- |
| ConsoleMode | This setting allows testing a title against a range of hardware performance conditions. Default means the actual hardware. A device reboot is required for this setting to take effect. | AnacondaProfiling \| LockhartProfiling \| Scarlett 40 GB |
| ConsoleType | Read-only setting that indicates the current hardware type. Changing this setting is disabled. | |
| CrashDumpType | Type of devkit dumps to collect when a process crashes. | None \| Triage \| Mini \| Heap |
| CrashDumpUpload | Flag to enable the upload of DevKit dumps to Watson. | true \| false |
| EnableEventLimitToast | Flag to enable a notification toast alert when the current game produces game events beyond the event rate limit. | true \| false |
| EnableKernelDebugging | Set to 'true' to prevent an exclusive app from being torn down after a crash, providing time to attach a kernel debugger. A reboot is required for this setting to take effect. | true \| false |
| EnableVideoCrashdumps| Set to 'true' to enable automatic captures of GameDVR clips when a game crashes. Changing this setting is disabled. | true \| false |
|EraGraphicsDriverMode | Setting to control the graphics driver mode for ERA games. | Title Configured \| Retail \| Instrumented \| Validated |
| ExtraTitleMemory | The amount of additional memory (in MB) that is moved from the XMEM_TOOL pool to the title memory pool for your title during development. To use this memory, Profiling Mode must be on. For additional information, see remarks below. A reboot is required for this setting to take effect. Changing this setting is disabled. | 0 - 16672 |
| FullGpuHangDump | Set to 'true' to create full memory dump when the GPU hangs. | true \| false |
| ProfilingMode | Flag indicating if the devkit is in Profiling Mode (debug and PIX memory enabled). A reboot is required for this setting to take effect. Changing this setting is disabled. | true \| false |
| TitlePerformanceOverlay | If 'true', displays the Title Performance Overlay on screen while the title is running for graphing and diagnosing frame rate issues. | true \| false |
| ToolingMemoryOverflow | Flag to control whether PIX profiling captures also use title memory if tooling memory is not available. | true \| false |

#### Debug settings remarks

**ExtraTitleMemory**

The amount of additional memory (in MB) that is moved from the XMEM_TOOL pool to the title memory pool for your title during development. To use this memory, Profiling Mode must be on.

> [!NOTE]
> Setting this value (or using the XMEM_TOOL heap directly) reduces the amount of memory available to tools like PIX. We recommend leaving at least 512 MB for PIX.

An Xbox Series X Dev Kit in 40 GB mode automatically makes all available memory accessible to the title and this setting is not used.

Maximum ExtraTitleMemory values:

| device | max value |
| --- | --- |
| Xbox One:                |  1280 |
| Xbox One S:              |  1280 |
| Xbox One S Retail:       |  5376 |
| Xbox One X Dev Kit:       | 17664 |
| Lockhart Profiling Mode: |  6048 |
| Anaconda Profiling Mode: | 10240 |

Use the [XMemGetWorkingSetStatistics](../../../reference/system/xmem/functions/xmemgetworkingsetstatistics.md) API within your title to get current statistics about memory on the XMEM_TOOL pool including the currently configured size and the amount of memory that's currently available.

For more details on configuring memory for your title, see [Configuring memory for your title and dev kit
](../../../features/console/memory/system-memory-tooling.md).

### DevicePortal settings

| Setting name | Description | Supported values |
| --- | --- | --- |
| WdpEnabled | The status of Device Portal. This setting is read-only. | true \| false |

### GameStreaming settings

| Setting name | Description | Supported values |
| --- | --- | --- |
| GameStreamingServerLocation | Simulate the data center location of the dev kit as if it were a game streaming server. Meant for development/debugging purposes. Allows testing of code that queries the server location. Does not modify any network conditions. |  |

**DevKit Agent**

| Setting Name | Description |
| ------------ | ----------- |
| DevkitAgentServiceUri | The URI of the server to which the console will send heartbeat requests, e.g., `https://myserver.mydomain.com/agent/api` |
| DevKitAgentRelyingParty | The ID of the relying party the DevKit Agent should use, e.g., `rp://myserver.mydomain.com`. The RP should contain claims in the XToken used by the server to ensure it's accepting a request from a valid console. The recently added Developer Device ID (did) claim, which returns for devkits only, was created for this purpose.|
| DevkitAgentDesiredLogLevel | Sets the logging level for the DevKit Agent. None by default, optional values are 'Important' and 'Verbose' |

### Identity settings

| Setting name | Description | Supported values |
| --- | --- | --- |
| Hostname | The network name of a console. A reboot is required for this setting to take effect. | Must be 15 characters or less and only contain letters, numbers, and hyphens. |
|SandboxId | The ID of the development sandbox. SandboxId names are case sensitive. A reboot is required for this setting to take effect. | *{sandbox ID}* |

### Legacy settings

| Setting name | Description | Supported values |
| --- | --- | --- |
| AllowArbitraryCodeGeneration | Flag indicating if the dev kit allows arbitrary code generation in title process(es). A reboot is required for this setting to take effect. | true \| false |
| DebugMemoryMode | Flag indicating the access policy of debug memory regions. This setting is deprecated starting in the June 2017 XDK. | PIX Only \| PIX and Tool \| PIX and Title \| PGI Only \| PGI and Tool \| PGI and Title |
| LegacyGPUPerformanceMode | Flag to reduce GPU performance to match legacy launch consoles (854 MHz). A reboot is required for this setting to take effect. | true \| false |
| TitleCompatOverride | Flag to override the title compatibility setting. Used with ExtraTitleMemory to override title memory allocation. | true \| false |

### Localization settings

| Setting name | Description | Supported values |
| --- | --- | --- |
| GeographicRegion | Country code for the region the console is in. A reboot is required for this setting to take effect. |  |
| PreferredLanguages | List of preferred language tags. A reboot is required for this setting to take effect. | See accepted PreferredLanguages values list below. |
| TimeZone | Time zone the console is in. | See accepted TimeZone values list below. |

**Accepted PreferredLanguages values:**

* ar-SA
* ar-AE;ar-SA
* cs-CZ
* da-DK
* de-DE
* de-CH;de-DE
* el-GR
* en-GB
* en-AE;en-GB
* en-AU;en-GB
* en-CA;en-GB
* en-CZ;en-GB
* en-GR;en-GB
* en-HK;en-GB
* en-HU;en-GB
* en-IE;en-GB
* en-IL;en-GB
* en-IN;en-GB
* en-NZ;en-GB
* en-SA;en-GB
* en-SG;en-GB
* en-SK;en-GB
* en-ZA;en-GB
* en-US
* es-ES
* es-MX
* es-AR;es-MX
* es-CL;es-MX
* es-CO;es-MX
* fi-FI
* fr-FR
* fr-BE;fr-FR
* fr-CA;fr-FR
* fr-CH;fr-FR
* he-IL
* hu-HU
* it-IT
* ja-JP
* ko-KR
* nb-NO
* nl-NL
* nl-BE;nl-NL
* pl-PL
* pt-BR
* pt-PT;pt-BR
* ru-RU
* sk-SK
* sv-SE
* tr-TR
* zh-CN
* zh-SG;zh-CN
* zh-TW
* zh-HK;zh-TW

**Accepted TimeZone values:**

* {(UTC-12:00) International Date Line West
* (UTC-11:00) Coordinated Universal Time-11
* (UTC-10:00) Aleutian Islands
* (UTC-10:00) Hawaii
* (UTC-09:30) Marquesas Islands
* (UTC-09:00) Alaska
* (UTC-09:00) Coordinated Universal Time-09
* (UTC-07:00) Yukon
* (UTC-08:00) Baja California
* (UTC-08:00) Coordinated Universal Time-08
* (UTC-08:00) Pacific Time (US & Canada)
* (UTC-07:00) Arizona
* (UTC-07:00) Chihuahua, La Paz, Mazatlan
* (UTC-07:00) Mountain Time (US & Canada)
* (UTC-06:00) Central America
* (UTC-06:00) Central Time (US & Canada)
* (UTC-06:00) Easter Island
* (UTC-06:00) Guadalajara, Mexico City, Monterrey
* (UTC-06:00) Saskatchewan
* (UTC-05:00) Bogota, Lima, Quito, Rio Branco
* (UTC-05:00) Chetumal
* (UTC-05:00) Eastern Time (US & Canada)
* (UTC-05:00) Haiti
* (UTC-05:00) Havana
* (UTC-05:00) Indiana (East)
* (UTC-05:00) Turks and Caicos
* (UTC-04:00) Asuncion
* (UTC-04:00) Atlantic Time (Canada)
* (UTC-04:00) Caracas
* (UTC-04:00) Cuiaba
* (UTC-04:00) Georgetown, La Paz, Manaus, San Juan
* (UTC-04:00) Santiago
* (UTC-03:30) Newfoundland
* (UTC-03:00) Araguaina
* (UTC-03:00) Brasilia
* (UTC-03:00) Cayenne, Fortaleza
* (UTC-03:00) City of Buenos Aires
* (UTC-03:00) Greenland
* (UTC-03:00) Montevideo
* (UTC-03:00) Punta Arenas
* (UTC-03:00) Saint Pierre and Miquelon
* (UTC-03:00) Salvador
* (UTC-02:00) Coordinated Universal Time-02
* (UTC-01:00) Azores
* (UTC-01:00) Cabo Verde Is.
* (UTC) Coordinated Universal Time
* (UTC+00:00) Dublin, Edinburgh, Lisbon, London
* (UTC+00:00) Monrovia, Reykjavik
* (UTC+00:00) Sao Tome
* (UTC+01:00) Casablanca
* (UTC+01:00) Amsterdam, Berlin, Bern, Rome, Stockholm, Vienna
* (UTC+01:00) Belgrade, Bratislava, Budapest, Ljubljana, Prague
* (UTC+01:00) Brussels, Copenhagen, Madrid, Paris
* (UTC+01:00) Sarajevo, Skopje, Warsaw, Zagreb
* (UTC+01:00) West Central Africa
* (UTC+02:00) Amman
* (UTC+02:00) Athens, Bucharest
* (UTC+02:00) Beirut
* (UTC+02:00) Cairo
* (UTC+02:00) Chisinau
* (UTC+02:00) Damascus
* (UTC+02:00) Gaza, Hebron
* (UTC+02:00) Harare, Pretoria
* (UTC+02:00) Helsinki, Kyiv, Riga, Sofia, Tallinn, Vilnius
* (UTC+02:00) Jerusalem
* (UTC+02:00) Kaliningrad
* (UTC+02:00) Khartoum
* (UTC+02:00) Tripoli
* (UTC+02:00) Windhoek
* (UTC+02:00) Juba
* (UTC+03:00) Baghdad
* (UTC+03:00) Istanbul
* (UTC+03:00) Kuwait, Riyadh
* (UTC+03:00) Minsk
* (UTC+03:00) Moscow, St. Petersburg
* (UTC+03:00) Nairobi
* (UTC+03:30) Tehran
* (UTC+03:00) Volgograd
* (UTC+04:00) Abu Dhabi, Muscat
* (UTC+04:00) Astrakhan, Ulyanovsk
* (UTC+04:00) Baku
* (UTC+04:00) Izhevsk, Samara
* (UTC+04:00) Port Louis
* (UTC+04:00) Saratov
* (UTC+04:00) Tbilisi
* (UTC+04:00) Yerevan
* (UTC+04:30) Kabul
* (UTC+05:00) Ashgabat, Tashkent
* (UTC+05:00) Ekaterinburg
* (UTC+05:00) Islamabad, Karachi
* (UTC+05:00) Qyzylorda
* (UTC+05:30) Chennai, Kolkata, Mumbai, New Delhi
* (UTC+05:30) Sri Jayawardenepura
* (UTC+05:45) Kathmandu
* (UTC+06:00) Astana
* (UTC+06:00) Dhaka
* (UTC+06:00) Omsk
* (UTC+06:30) Yangon (Rangoon)
* (UTC+07:00) Bangkok, Hanoi, Jakarta
* (UTC+07:00) Barnaul, Gorno-Altaysk
* (UTC+07:00) Hovd
* (UTC+07:00) Krasnoyarsk
* (UTC+07:00) Novosibirsk
* (UTC+07:00) Tomsk
* (UTC+08:00) Beijing, Chongqing, Hong Kong, Urumqi
* (UTC+08:00) Irkutsk
* (UTC+08:00) Kuala Lumpur, Singapore
* (UTC+08:00) Perth
* (UTC+08:00) Taipei
* (UTC+08:00) Ulaanbaatar
* (UTC+08:45) Eucla
* (UTC+09:00) Chita
* (UTC+09:00) Osaka, Sapporo, Tokyo
* (UTC+09:00) Pyongyang
* (UTC+09:00) Seoul
* (UTC+09:00) Yakutsk
* (UTC+09:30) Adelaide
* (UTC+09:30) Darwin
* (UTC+10:00) Brisbane
* (UTC+10:00) Canberra, Melbourne, Sydney
* (UTC+10:00) Guam, Port Moresby
* (UTC+10:00) Hobart
* (UTC+10:00) Vladivostok
* (UTC+10:30) Lord Howe Island
* (UTC+11:00) Bougainville Island
* (UTC+11:00) Chokurdakh
* (UTC+11:00) Magadan
* (UTC+11:00) Norfolk Island
* (UTC+11:00) Sakhalin
* (UTC+11:00) Solomon Is., New Caledonia
* (UTC+12:00) Anadyr, Petropavlovsk-Kamchatsky
* (UTC+12:00) Auckland, Wellington
* (UTC+12:00) Coordinated Universal Time+12
* (UTC+12:00) Fiji
* (UTC+12:45) Chatham Islands
* (UTC+13:00) Coordinated Universal Time+13
* (UTC+13:00) Nuku'alofa
* (UTC+13:00) Samoa
* (UTC+14:00) Kiritimati Island}


### Network settings

| Setting name | Description | Supported values |
| --- | --- | --- |
| CurrentPreferredLocalUDPMultiplayerPortState | The current Network Access Type and port being used. Changing this setting is disabled. | |
| DebugNicEnable| Flag used to turn debug NIC proxying on Xbox One X Dev Kits on or off. A reboot is required for this setting to take effect. | true \| false |
| DesiredPreferredLocalUDPMultiplayerPort | Port used to attempt to asynchronously set the preferred local UDP multiplayer port. | auto \| {port number between 1025 and 57343}
| NetworkInitDelayInSeconds | Delay in seconds before completing network initialization after starting the game OS. | {0 - 60} |
| WirelessRadioSettings | Power settings of the wireless radios. 'on' and 'off' turn both radios on or off respectively. A reboot is required for this setting to take effect. |On \| Off \| Wireless LAN Off \| Accessories Off |

### Power settings

| Setting name | Description | Supported values |
| --- | --- | --- |
| AlwaysOn |  Set to 'true' to cause all power down requests to reboot the console instead. It is used to prevent lab devkits from shutting down. If ShutdownTimeout is > 0, AlwaysOn is disabled. A reboot is required for this setting to take effect. | true \| false |
| AutoBoot | Flag that indicates whether or not the console boots when it receives power. | true \| false |
| DimTimeout | The number of minutes of inactivity before the console's screen dims. Value can be 0 (for never), or a number between 1 and 255, in increments of 5. A reboot is required for this setting to take effect. | {0 - 255}
| LastShutdownReason | Read-only indication of why the console last shut down. Changing this setting is disabled. | {text string} |
| PowerMode | The power mode for the console. | Instant On \| Energy Saving |
| ShutdownTimeout | The number of minutes of inactivity before the console powers down. Set to 0 for never. If ShutdownTimeout is > 0, AlwaysOn is disabled. | None \| 1 hour \| 2 hours \| 3 hours \| 4 hours \| 5 hours \| 6 hours |
| USBSelectiveSuspend | Selective suspend settings for external storage. Some drives perform poorly when this is enabled; this can be used to disable it. A reboot is required for this setting to take effect. | true \| false

### Preferences settings

| Setting name | Description | Supported values |
| --- | --- | --- |
| AllowXboxAppConnections | Allow the Xbox App and Xbox Dev Mode Companion app to connect to the console to stream content to the PC. | true \| false |
| AutoAcceptConsentPrompts | Indicates whether the console automatically accept consent prompts. | true \| false |
| DefaultApp | The default home experience. A reboot is required for this setting to take effect. | Dev Home \| Retail Home |
| DefaultUWPContentTypeToGame | Whether the console should treat UWP apps as games by default. A reboot is required for this setting to take effect. |  true \| false |

### Remote settings

| Setting name | Description | Supported values |
| --- | --- | --- |
| EnableRemoteKeyboard | Set to 'true' to allow remote keyboard input to be forwarded to the console. A reboot is required for this setting to take effect. | true \| false |
| EnableRemoteMouse | Set to 'true' to allow remote mouse input to be forwarded to the console. | true \| false |
| EnableRemoteVibration | Set to 'true' to allow controller vibration events to be sent from the console to Remote View on a PC. | true \| false |
| EnableVideoServer | Set to 'true' to enable the video server. | true \| false |
| VideoServerMaxPacketSize | Maximum network packet size used for Remote View. | 500 - 1400 |

### Storage settings

| Setting name | Description | Supported values |
| --- | --- | --- |
| DefaultStorageDevice | The default drive for deploying games. On an Xbox One X Dev Kit, the development drive is the internal NVMe drive. On other consoles, the first external drive will be considered the development drive. | Retail \| Development |
| EnableRunFromPcDataCache | Flag used to toggle whether the Run from PC data cache is enabled. A reboot is required for this setting to take effect. | true \| false |
| RunFromPcDataCacheSizeInGB | Maximum disk space allowed for the Run from PC data cache in GB. Default is 100 GB. A reboot is required for this setting to take effect. | 1 - 800 |

### Unattended settings

| Setting name | Description | Supported values |
| --- | --- | --- |
| AllowUnattendScript | Indicates if unattended scripts are allowed to run. | true \| false |
| AllowUsbUnattendScript | Indicates if unattended scripts are allowed to run when present on a USB. | true \| false |
| RunUnattendScriptImmediately | Indicates if unattended scripts should be run immediately on console boot or allow for cancellation before running. | true \| false |

### Updates settings

| Setting name | Description | Supported values |
| --- | --- | --- |
| OSUpdatePolicy | The OS recovery update group to which this console belongs. | NoUpdate \| Current \| Preview}

### User settings

| Setting name | Description | Supported values |
| --- | --- | --- |
| AutoSignInUser | The default user to auto sign-in when the console boots. The user must have already been added to the console by using tooling or the sign-in app. | {user email} \| None |
| AutoSignInUserControllerPairing | The controller pairing option for the default user. If set to `Any Physical Controller`, the user is paired with the first physical controller discovered. A reboot is required for this setting to take effect. | None \| Gamepad \| Virtual Gamepad \| Any Physical Controller |
| HeadlessXUser | Execute calls to XUserAddAsync without UI. | true \| false |

### Video settings

| Setting name | Description | Supported values |
| --- | --- | --- |
| Allow4K | Flag to enable 4K content on consoles that support it. This setting has no effect on legacy consoles. Changing this setting is disabled. | true \| false |
| AllowHDR | Flag to enable High Dynamic Range (HDR) content on consoles that support it. This setting has no effect on legacy consoles. Changing this setting is disabled. | true \| false |
| AllowVRR | Flag to enable variable refresh rate on displays that support AMD FreeSync(tm) over HDMI. Changing this setting is disabled. | true \| false |
| AllowYCC | Flag to enable YCC 4:2:2 encoding on displays that support it. | true \| false |
| ColorDepth | The color depth setting of the display. | 24 bit \| 30 bit \| 36 bit |
| ColorSpace | The color space setting of the display. | Limited RGB \| Full RGB |
| DisplayConnection | The connection override option of the display. | Auto \| DVI \| HDMI \| HDMI2 |
| TVResolution | The resolution of the display. | 480p \| 720p \| 1080p \| 1080p120 \| 1440p120 \| 2160p |

## See also

[Console Command-line tools](./consolecommandlinetools.md)
[XTF transport errors](../commandlinetools/xtf-transport-errors.md)  


