---
author: aablackm
title: "Configuration (xbconfig.exe)"
description: "Changes or retrieves settings on the Development Kit."
ms.assetid: d16d77c9-733a-888e-962e-0a136c388c80
kindex:
- Configuration (xbconfig.exe)
- xbconfig.exe
- AccessKey, xbconfig
- ColorDepth, xbconfig
- ColorSpace, xbconfig
- DefaultUser, xbconfig
- DimTimeout, xbconfig
- DisplayResolution, xbconfig
- DNSServer, xbconfig
- EnableEventLimitToast, xbconfig
- EnableKernelDebugging, xbconfig
- EnableRemoteKeyboard, xbconfig
- EnableRemoteMouse, xbconfig
- EnableRemoteVibration, xbconfig
- EnableVideoServer, xbconfig
- VideoServerMaxPacketSize, xbconfig
- GeographicRegion, xbconfig
- HostName, xbconfig
- HTTPProxyHost, xbconfig
- IdleShutdownTimeout, xbconfig
- IPAddress, xbconfig
- MacAddress, xbconfig
- NetworkAddressMode, xbconfig
- NetworkInitDelayInSeconds, xbconfig
- NetworkType, xbconfig
- OOBECompleted, xbconfig
- PowerMode, xbconfig
- CrashUpload, xbconfig
- GameStreaming, xbconfig
- PreferredLanguages, xbconfig
- ProfilingMode, xbconfig
- SandboxId, xbconfig
- AccessKey, xbconfig
- SimulateVersionSwitch, xbconfig
- TimeZone, xbconfig
- WirelessRadioSettings, xbconfig
- HeadlessXUser, xbconfig
- console access control, access keys
- HDR, xbconfig
- VRR, xbconfig
- LastShutdownReason, xbconfig
- UseDebugNicForAllTraffic, xbconfig
ms.topic: article
edited: 02/25/2022
ms.date: '04/09/2026'
permissioned-type: private
---

# Configuration (xbconfig.exe)

Use this tool to change or retrieve settings on the Development Kit.  

<table>
    <tr>
        <td><b>xbconfig</b> [<i>key=value ...</i>] [/d] [/X[: <i>address[+&lt;accesskey>]</i>] ]</td>
    </tr>
</table>


| Option | Description |
| ------ | ----------- |
| *key=value ...* | The name of one or more keys and, optionally, new values for the keys. A single **xbconfig** command line can contain multiple *key*-*value* pairs. The **Allowed key values** section shows the allowed keys. |
| /d | Displays all key-value pairs for all settings |
| /X[: *address[+&lt;accesskey>]*] | &bull; Use this option to specify the host name or address (shown as **Tools IP** on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).<br/>&bull; If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used.<br/>&bull; *AccessKey* is a string that you can use to give access to a console only to people who know the access key.<br/>&bull; Set the access key by using the command **xbconfig accesskey=your-key**, and then restart your console to make the access key effective.<br/>&bull; To access a console configured with an access key, you must include a plus sign (+) and the access key after the IP address or host name of the console.<br/>&bull; If an access key is provided when the default console is set by [xbconnect](./xbconnect.md), the access key is stored as part of the default console's address.<br/>&bull; For more information about access keys, see [xbconfig accesskey](./xbconfig.md). |  
| /LC | Specify the locale code. Used to overide the default locale code |


## Allowed key values  

<table>
    <h3>Audio</h3>
    <tr>
        <th>Key</th>
        <th>Description</th>
    </tr>
    <tr>
        <td>AudioBitstreamFormat</td>
        <td>Audio bitstream output setting. The allowed values are <i>DTS</i>, <i>DolbyDigital</i>, and <i>DolbyAtmos</i>.</td>
    </tr>
    <tr>
        <td>HDMIAudio</td>
        <td>The HDMI audio output setting. The allowed values are <i>Off</i>, <i>Stereo</i>, <i>5.1</i>, <i>7.1</i>, and <i>Bitstream</i>.</td>
    </tr>
    <tr>
        <td>HeadsetFormat</td>
        <td>The audio format for headset audio. The allowed values are <i>Stereo</i>, <i>WindowsSonicForHeadphones</i>, and <i>DolbyAtmosForHeadphones</i>.</td>
    </tr>
    <tr>
        <td>OpticalAudio</td>
        <td>The optical audio output setting. The allowed values are <i>Off</i>, <i>Stereo</i>, and <i>Bitstream</i>.</td>
    </tr>
    <tr>
        <td>UseHDMIorOpticalAudioHeadset</td>
        <td>Set to <i>TRUE</i> if using an HDMI or optical audio headset.</td>
    </tr>
</table>

<a id="debugging"></a>

### Debugging

| Option | Description |
| ------ | ----------- |
| ConsoleMode { Default &#124; XboxOne &#124; XboxOneS &#124; XboxOneXRetail &#124; XboxOneXDevkit &#124; XboxOneXDevkit44 &#124; LockhartProfiling &#124; AnacondaProfiling Scarlett40GB &#124; Lockhart 40GB} | This setting allows for validating a title to ensure that it's robust for variations in console performance and runs well across the family of Xbox devices. The *Default* value differs based on the target device being used. For more details about defaults, see [Using console modes to test your game](../../../gdk-dev/console-dev/dev-kits/concepts/using-console-modes.md). |
| CrashDumpType | The type of devkit dumps to be collected if a process crashes. The following table lists the allowed values. <br/>&bull; **none** - No local crash dumps are collected.<br/>&bull; **triage** - Provides stack traces for all threads, OS handles that are active, thread information, and information on unloaded modules. Triage dumps are scrubbed of personally identifiable information.<br/>&bull; **mini** - Includes data segments from all loaded modules, security token-related data, thread information, and information on the unloaded modules. Mini-dumps aren't scrubbed of personally identifiable information.<br/>&bull; **heap** - Provides a full user-mode crash dump of all the processes and memory that's running in the Game OS. Although this option provides the most information, it might take a few minutes to write out all the data. |
| CrashDumpUpload {true &#124; false} | Flag to enable the upload of DevKit dumps to Watson. |
| DebugNic {on &#124; off} | The flag that's used to turn debug NIC proxying on the Xbox Series X Dev Kit and Xbox One&nbsp;X devkits on or off. |
| EnableEventLimitToast | When set to *TRUE*, an alert notification is triggered when the currently running game produces game events at a rate greater than the fixed event-rate limit in Xbox. When this setting is set to *FALSE*, the notification is disabled in this scenario. |
| EnableKernelDebugging | Prevents an exclusive app from being torn down after a crash. This gives time to attach a kernel debugger. With EnableKernelDebugging set to *FALSE*, the exclusive app gets torn down after a short period of time. The value must be *TRUE* or *FALSE*. |
| EnableVideoCrashdumps {true&#124;false} | Set to *true* to enable automatic captures of Game DVR clips when a game crashes. (Also requires that CrashDumpType not be set to *None*). |
| ErasGraphicsDriverMode {Default &#124; TitleConfigured &#124; Retail &#124; Instrumented &#124; Validated} | The setting for controlling the *graphics driver* mode for Xbox One ERA games. |
| ExtraTitleMemory {size in MB} |The amount of additional memory (in MB) that's moved from the XMEM_TOOL pool to the title memory pool for your title during development. To use this memory, Profiling Mode must be on. Setting this value (or using the XMEM_TOOL heap directly) reduces the amount of memory that's available to tools like PIX.<br/><br/>We recommend leaving at least 512 MB for PIX. An Xbox Series X Dev Kit in Iteration Mode automatically makes all available memory accessible to the title, and this setting won't be used. Use the XMemGetWorkingSetStatistics API within your title to get current statistics about memory on the XMEM_TOOL pool, including the currently configured size and the amount of memory that's currently available. The Maximum ExtraTitleMemory values per console mode are as follows.<br/><br/>&bull; Xbox One: *1280*<br/>&bull; Xbox One&nbsp;S: *1280*<br/>&bull; Xbox One&nbsp;X Retail: *5376*<br/>&bull; Xbox One&nbsp;X Devkit: *17664*<br/>&bull; Lockhart Profiling Mode: *6048*<br/>&bull; Anaconda Profiling Mode: *10240* |
| ProfilingMode | The flag that indicates the devkit is in profiling mode. The value must be one of the following:<br/>&bull; *On*: Reserve memory to aid with profiling.<br/>&bull; *Off*: Restore a retail memory profile.<br/>&bull; *Legacy*: Match ProfilingMode="On" behavior of the March 2014 Xbox One Software Development Kit and earlier. |
| SraGraphicsDriverMode {Retail&#124;Instrumented&#124;Validated} | The setting to control the *graphics driver* mode for Universal Windows Platform (UWP) games. |
| ToolingMemoryOverflow {true&#124;false} | The flag for controlling whether PIX will use the title's memory. |
| ToolsLogLevel | The flag that indicates the log level that the devkit is in. For the Game OS, log files are stored in the TitleScratch\xtflogs directory. For the System OS, they're stored in the SystemScratch\xtflogs directory. The value must be one of the following:<br/>&bull; *Quiet*: Don't log.<br/>&bull; *Detailed*: Log important messages.<br/>&bull; *Verbose*: Log all messages. |

<table>
    <a id="ID4EJEAC"></a>
    <h3>Display</h3>
    <tr>
        <th>Key</th>
        <th>Description</th>
    </tr>
    <tr>
        <td>AllowHDR</td>
        <td>The flag that's used to enable high dynamic range (HDR) content on a supported console if it's connected to a TV that supports HDR. This setting has no effect on the Xbox One console. The allowed values are <i>TRUE</i> and <i>FALSE</i>.</td>
    </tr>
    <tr>
        <td>Allow4K</td>
        <td>The flag that's used to enable 4K content on a supported console if it's connected to a TV that supports HDR. This setting has no effect on the Xbox One console. The allowed values are <i>TRUE</i> and <i>FALSE</i>.</td>
    </tr>
    <tr>
        <td>AllowVRR</td>
        <td>The flag that's used to enable the variable refresh rate on displays that support AMD FreeSync<sup>TM</sup> over HDMI. The allowed values are <i>TRUE</i> and <i>FALSE</i>.</td>
    </tr>
    <tr>
        <td>AllowYCC</td>
        <td>The flag that's used to enable YCC 4:2:2 encoding on displays that support it. The allowed values are <i>TRUE</i> and <i>FALSE</i>.</td>
    </tr>
    <tr>
        <td>ColorDepth</td>
        <td>The color depth setting of the display that's attached to the console. The allowed values are <i>24</i>, <i>30</i>, and <i>36</i>. For this setting to take effect, restart the console.</td>
    </tr>
    <tr>
        <td>ColorSpace</td>
        <td>The color space setting of the display that's attached to the console. The allowed values are <i>RGBLimited</i> and <i>RGBFull</i>. For this setting to take effect, restart the console.</td>
    </tr>
    <tr>
        <td>DisplayConnection</td>
        <td>The connection override option of the display. These settings tell the console to ignore the TV's information and extended display identification data (EDID) and to enumerate all High-Definition Multimedia Interface (HDMI) X.X features. The allowed values are <i>auto</i>, <i>dvi</i>, <i>hdmi</i>, and <i>hdmi2</i>.</td>
    </tr>
    <tr>
    <td>DisplayResolution</td>
    <td>The resolution of the display that's attached to the console. The allowed values are <i>640x480</i>, <i>720p</i>, <i>1080p</i>, <i>1080p120</i>, <i>1440p</i>, <i>1440p120</i>, <i>2160p</i>, <i>2160p120</i>. Values that end in 120 indicate support for 120Hz. Other values indicate 60Hz. For this setting to take effect, restart the console. </td>
    </tr>
</table>
<table>
    <a id="XBCONFIG_GAMESTREAMING"></a>
    <h3>Game Streaming</h3>
    <tr>
        <th>Key</th>
        <th>Description</th>
    </tr>
    <tr>
        <td>GameStreamingServerLocation</td>
        <td>Simulate the data center location of the devkit as if it were a game streaming server. Meant for development/debugging purposes. Allows testing of code that queries the server location. Doesn't modify any network conditions. For example, WestUs2, EastUs, WestEurope, UKSouth, and JapanWest.</td>
    </tr>
</table>
<table>
    <a id="XBCONFIG_DEVKITAGENT"></a>
    <h3>DevKit Agent</h3>
    <tr>
        <th>Key</th>
        <th>Description</th>
    </tr>
    <tr>
        <td>DevkitAgentServiceUri</td>
        <td>The URI of the server to which the console will send heartbeat requests, e.g. https://myserver.mydomain.com/agent/api</td>
    </tr>
    <tr>
        <td>DevKitAgentRelyingParty</td>
        <td>The ID of the relying party the DevKit Agent should use, e.g. rp://myserver.mydomain.com. The RP should contain claims in the XToken used by the server to ensure it's accepting a request from a valid console. The recently added Developer Device ID (did) claim, which returns for devkits only, was created for this purpose.</td>
    </tr>
    <tr>
        <td>DevkitAgentDesiredLogLevel</td>
        <td>Sets the logging level for the DevKit Agent. None by default, optional values are 'Important' and 'Verbose'</td>
    </tr>
</table>
<table>
    <a id="XBCONFIG_LEGACY"></a>
    <h3>Legacy</h3>
    <tr>
        <th>Key</th>
        <th>Description</th>
    </tr>
    <tr>
        <td>DebugMemoryMode (deprecated)</td>
        <td>The flag that's used to enable high dynamic range (HDR) content on a supported console if it's connected to a TV that supports HDR. This setting has no effect on the Xbox One console. The allowed values are <i>TRUE</i> and <i>FALSE</i>.</td>
    </tr>
    <tr>
            <td>DebugMemoryMode (deprecated)</td>
            <td>The flag that indicates the access policy of debug memory regions. This setting is deprecated. The following table lists the allowed values. 
            <table>
                <tr>
                    <th>Value</th>
                    <th>Description</th>
                </tr>
                <tr>
                    <td>PIX</td>
                    <td>The 512-MB region is available to PIX. The 768-MB region isn't available.</td>
                </tr>
                <tr>
                    <td>PIX_Tool</td>
                    <td>This is the default. The 512-MB region is available to PIX.</td>
                </tr>
                <tr>
                    <td>PIX_Title</td>
                    <td>The 512-MB region is available to PIX. The 768-MB region appears as extra memory in the title space. To the title, this looks like 5.75 GB of memory is available.</td>
                </tr>
                <tr>
                    <td>PGI</td>
                    <td>The 512-MB region is available to PGI, not PIX. The 768-MB region isn't available.<br/><br/> This value is used when a title is being optimized by using profile-guided optimization (PGO). </td>
                </tr>
                <tr>
                    <td>PGI_Tool</td>
                    <td>The 512-MB region is available to PGI, not PIX.<br/><br/> This value is used when a title is being optimized by using PGO. </td>
                </tr>
                <tr>
                    <td>PGI_Title</td>
                    <td>The 512-MB region is available to PGI, not PIX. The 768-MB region appears as extra memory in the title space. To the title, this looks like 5.75 GB of memory is available.<br/><br/> This value is used when a title is being optimized by using PGO. </td>
                </tr>
            </table>
        </td>
    </tr>
    <tr>
        <td>DevkitAllowACG {on&#124;off}</td>
        <td>Set to <i>ON</i> to enable arbitrary code generation in title processes.
            <ul>
                <li><i>ON</i>: Allow arbitrary code generation.</li>
                <li><i>OFF</i>: Disable arbitrary code generation (default).</li>
            </ul>
        </td>
    </tr>
    <tr>
        <td>KinectSensorDisabled {true&#124;false}</td>
        <td>Flag used to toggle whether the Kinect sensor should be disabled.</td>
    </tr>
    <tr>
        <td>LegacyGpuPerformanceMode</td>
        <td>Flag to reduce GPU performance to match legacy launch consoles. <b>True</b>: Reduce GPU frequency to match launch value of 854MHz. <b>False</b>: Use the console's default GPU frequency. This setting has no effect on legacy consoles.</td>
    </tr>
    <tr>
        <td>SimulateVersionSwitch {true&#124;false}</td>
        <td>Flag used to toggle whether the console should force reloading the NUI pipeline on app focus changes.</td>
    </tr>
    <tr>
        <td>TitleCompatOverride {true&#124;false}</td>
        <td>Flag to override the title compatibility setting. Used with ExtraTitleMemory to override title memory allocation.</td>
    </tr>
</table>

### Networking  

| Option | Description |
| ------ | ----------- |
| CurrentPreferredLocalUDPMultiplayerPortState {open\|moderate\|strict\|unqualified},{1025-57343} | The current NAT type and the port that the console is using. If the NAT type is unqualified, the port isn't currently set. This is a read-only setting. |
| DesiredPreferredLocalUDPMultiplayerPort {1025-57343} | Setting this on a console causes the preferred local User Datagram Protocol (UDP) multiplayer port and the Teredo port to attempt to asynchronously change to the desired port. This might not successfully set the port. Use CurrentPreferredLocalUDPMultiplayerPortState to determine when this has finished and whether it was successful. For more information about this port, see [Preferred UDP multiplayer port](../../../features/console/networking/game-mesh/preferred-local-udp-multiplayer-port-networking.md). |
| DNSServer | The IP address of the DNS server. A primary DNS and an optional secondary DNS can be set. To clear the address, specify *Clear*. The allowed values are *Clear* and *primarydns[,secondary DNS]*. |
| HostName | The network name of the console. For this setting to take effect, restart the console. |
| HTTPProxyHost | The network name and port number of the HTTP proxy that's used by the console. This value is formatted as url:portnumber. For this setting to take effect, restart the console. |
| IPAddress | The IP address of the console. You can set the address manually by specifying a string formatted as "IP Address, subnet mask, gateway". You must set DNSServer at the same time. To obtain an IP address from Dynamic Host Configuration Protocol (DHCP), specify *Clear*. |
| MacAddress | The Media Access Control (MAC) address of the current network type. To reset the address, specify *Clear*. The allowed values are *Clear* and an address formatted as ##-##-##-##-##-##. |
| NetworkAddressMode | A read-only setting that indicates whether the console's IP address is obtained automatically from DHCP or is set manually. The allowed values are *automatic* and *manual*. |
| NetworkInitDelayInSeconds | The delay in seconds before completing network initialization after starting the Game OS. The allowed values are integers from 0 to 60. |
| NetworkType | A read-only setting that indicates whether the console is connected to the network via a wired or wireless connection. The allowed values are *wired* and *wireless*. |
| UseDebugNicForAllTraffic {true&#124;false} | This setting will set the Debug NIC as the primary NIC and disable the retail NIC. For this setting to take effect the console must be restarted, and it will persist until you manually set it to false. This setting has no effect on legacy consoles. |
| WirelessRadioSettings | The power settings of wireless radios. The allowed values are *on*, *off*, *wlanoff*, and *accessoriesoff*. Setting the value to *on* or *off* turns the radios on or off. The default setting is *on*. |

<table>
    <a id="ID4ELJAC"></a>
    <h3>Power</h3>
    <tr>
        <th>Key</th>
        <th>Description</th>
    </tr>
    <tr>
        <td>SystemReadyTimeInSeconds</td>
        <td>Read-only value indicating how many seconds the console has been ready for interaction.</td>
    </tr>
    <tr>
        <td>GameReadyTimeInSeconds</td>
        <td>Read-only value indicating how many seconds it has been since the game did its initial present.</td>
    </tr>
    <tr>
        <td>AlwaysOn</td>
        <td>Flag indicating the devkit should be rebooted when it receives a signal to power down. It is used to prevent lab devkits from shutting down.</td>
    </tr>
    <tr>
        <td>AutoBoot</td>
        <td>Controls whether the console starts when it receives power. This setting works only on consoles with a real-time clock. Although you can't programmatically determine whether a console has a real-time clock, you can manually test for this and for support of the AutoBoot setting.<br/><br/>While in devkit mode, remove the power cord from the console, plug it back in, and then turn it back on.  
        <ul>
            <li>If the console starts in Retail Mode briefly and then starts again and returns to devkit mode, the console doesn't support AutoBoot.</li>
            <li>If the console starts in devkit mode directly, without going into Retail Mode first, the console supports AutoBoot.</li>
        </ul></td>
    </tr>
    <tr>
        <td>DimTimeout</td>
        <td>The number of minutes of inactivity before the console's screen is dimmed. The value is a number between 0 and 255 and in an increment of 5. A value of zero indicates that the screen should never dim. For this setting to take effect, restart the console.</td>
    </tr>
    <tr>
        <td>IdleShutdownTimeout</td>
        <td>The number of minutes of inactivity before the console turns off. The allowed values are <i>0</i> (for never), <i>60</i>, and <i>360</i>.</td>
    </tr>
    <tr>
        <td>LastShutdownReason</td>
        <td>Read-only indication of why the console last shut down. Values include Pending retrieval, Normal, Console crash, User requested crash dumps, GPU hang, Overheated, Power loss, System update and Factory reset. Pending Retrieval can happen if you query lastshutdownreason soon after a console reboot and the state is not yet ready for retrieval, try again in 30-60 seconds.</td>
    </tr>
    <tr>
        <td>PowerMode</td>
        <td>Gets or sets a value that indicates whether the console is in Connected Standby mode or Energy Saving mode. The allowed values are <i>InstantOn</i> and <i>EnergySaving</i>.</td>
    </tr>
</table>
<table>
    <a id="XBCONFIG_REMOTE"></a>
    <h3>Remote</h3>
    <tr>
        <th>Key</th>
        <th>Description</th>
    </tr>
    <tr>
        <td>EnableRemoteKeyboard {true&#124;false}</td>
        <td>Set to <i>true</i> to allow remote keyboard input to be forwarded to the console. The default value for this setting is <i>true</i>. For this setting to take effect, restart the console.</td>
    </tr>
    <tr>
        <td>EnableRemoteMouse {true&#124;false}</td>
        <td>Set to <i>true</i> to allow remote mouse input to be forwarded to the console. The default value for this setting is <i>true</i>.</td>
    </tr>
    <tr>
        <td>EnableRemoteVibration {true&#124;false}</td>
        <td>Set to <i>true</i> to allow Remote Control to forward vibration events from the console to a physical controller that is attached to a PC. The default value for this setting is <i>true</i>.</td>
    </tr>
    <tr>
        <td>EnableVideoServer {true&#124;false}</td>
        <td>Set to <i>true</i> to enable the video server. The default value for this setting is <i>true</i>.</td>
    </tr>
    <tr>
        <td>VideoServerMaxPacketSize {500 to 1400}</td>
        <td>Maximum network packet size used for Remote Control. The default value for this setting is 1300.</td>
    </tr>
</table>
<table>
    <a id="ID4E1KAC"></a>
    <h3>Storage</h3>
    <tr>
        <th>Key</th>
        <th>Description</th>
    </tr>
    <tr>
        <td>DefaultStorageDevice {retail&#124;development&#124;Ext1-Ext7}</td>
        <td>The default drive for deploying games. On an Xbox Series X Dev Kit or an Xbox One&nbsp;X devkit, the development drive is the secondary internal drive and is an NVMe drive. On other consoles, the first external drive will be considered the development drive. Numbers 0&ndash;8 can also be specified to refer to these drives where 0 is the internal retail drive, 1 is the development drive, and 2&ndash;8 match the external drives.</td>
    </tr>
    <tr>
        <td>DevkitUseRetailConnectedStorage {true&#124;false}</td>
        <td>Set to <i>true</i> to use the larger retail XVD instead of the devkit XVD for ConnectedStorage. <b>Note:</b> Changing this setting will erase the XVD for the previous mode.</td>
    </tr>
    <tr>
        <td>EnableRunFromPcDataCache {true&#124;false}</td>
        <td>The flag that's used to switch whether the data cache used by Run from PC deployments is enabled. This setting is only available on an Xbox Series X Dev Kit.</td>
    </tr>
    <tr>
        <td>RunFromPcDataCacheSizeInGB {1 - 800}}</td>
        <td>The maximum disk space that's allowed for the Run from PC data cache in GB. The default size is 100 GB.</td>
    </tr>
</table>
<table>
    <a id="ID4E1KDK"></a>
    <h3>OS Updates</h3>
    <tr>
        <th>Key</th>
        <th>Description</th>
    </tr>
    <tr>
        <td>OSUpdatePolicy</td>
        <td>The OS recovery update group to which this console belongs. Options are NoUpdate, Current, Preview</td>
    </tr>
</table>
<table>
    <a id="ID4ERLAC"></a>
    <h3>System</h3>
    <tr>
        <th>Key</th>
        <th>Description</th>
    </tr>
    <tr>
        <td>AccessKey</td>
        <td>AccessKey is a string that you can use to give access to a console only to people who have the access key. The key is specified as part of the console's IP address or host name when a default console is set by using <b>xbconnect</b>. The key can also be specified by using the <b>/X</b> parameter in a command-line tool or by using the address parameter of an XTF API function.
        <br/><br/> 
        AccessKey is meant to prevent people from inadvertently accessing your console while deploying apps, restarting, making updates, and performing other activities. AccessKey isn't meant to be used to secure sensitive intellectual property on a console or to protect the console from unauthorized access. For the key to take effect, restart the console. After the access key has been set, command-line tools and XTF API functions have to add a plus sign (+) and the access key to the console address. For example, to use <b>xbconnect</b> with a key, apply the following syntax.<br/><br/>
        <b>xbconnect &lt;console IP address>+<i>yourkey</i>[/title]</b>
        <br/><br/>
        Attempting to connect to a console without supplying its key results in the following error message.
        <br/><br/>
        "Access to this console is limited and requires specifying the correct key to access. (0x8C11040B)
        You must supply the correct key to access this console.
        You can reset the key in the Developer Settings page on the console."
        <br/><br/>
        To clear an existing access key, use <b>xbconfig accesskey=""</b> and then restart the console.<br/><br/>When <b>xbconnect</b> is used, the access key is saved as part of the default console's address.</td>
    </tr>
    <tr>
        <td>AllowXboxAppConnections</td>
        <td>Allows the Xbox app and Xbox Dev Mode Companion app to connect to the console to stream content to the PC. The value must be <i>TRUE</i> or <i>FALSE</i>.</td>
    </tr>
    <tr>
        <td>ConsoleType {XboxOne &#124; XboxOneS &#124; XboxOneX &#124; XboxOneXDevkit &#124; ScarlettDevkit &#124; ScarlettOther &#124; Lockhart }</td>
        <td>A read-only setting that indicates the current hardware type.</td>
    </tr>
    <tr>
        <td>DisableSelectiveSuspend</td>
        <td>Allows disabling selective suspend on external drives if it's affecting performance of the drive. The value must be <i>TRUE</i> or <i>FALSE</i>.</td>
    </tr>
    <tr>
        <td>GeographicRegion</td>
        <td>The country code for the region that the console is in. Must be one of the following values.
            <ul>
                <li><i>AU</i></li>
                <li><i>CA</i></li>
                <li><i>IE</i></li>
                <li><i>NZ</i></li>
                <li><i>US</i></li>
                <li><i>UK</i></li>
            </ul>
        </td>
    </tr>
    <tr>
        <td>PreferredLanguages</td>
        <td>The list of preferred language tags. For example, en-us;en-gb.</td>
    </tr>
    <tr>
        <td>SandboxId</td>
        <td>The case-sensitive ID of the development sandbox to which a connection will be established.
            <ul>
                <li>If an ID is provided as an argument, <b>xbconfig</b> sets the sandbox on the console.</li>
                <li>Using SandboxId with no ID resets the sandbox ID to its default value.</li>
                <li>Using SandboxId with no ID and no "=" displays the current sandbox ID on the console.</li>
                <li>For a change in the sandbox ID to take effect, restart the console.</li>
                <li>SandboxId is case sensitive.</li>
            </ul>
        </td>
    </tr>
    <tr>
        <td>TimeZone</td>
        <td>The time zone that the console is in. TimeZone must have one of the following values.
            <ul>
                <li><i>Dateline Standard Time</i></li>
                <li><i>Samoa Standard Time</i></li>
                <li><i>Hawaiian Standard Time</i></li>
                <li><i>Alaskan Standard Time</i></li>
                <li><i>Pacific Standard Time</i></li>
                <li><i>Mountain Standard Time</i></li>
                <li><i>Mexico Standard Time 2</i></li>
                <li><i>U.S. Mountain Standard Time</i></li>
                <li><i>Central Standard Time</i></li>
                <li><i>Canada Central Standard Time</i></li>
                <li><i>Mexico Standard Time</i></li>
                <li><i>Central America Standard Time</i></li>
                <li><i>Eastern Standard Time</i></li>
                <li><i>U.S. Eastern Standard Time</i></li>
                <li><i>S.A. Pacific Standard Time</i></li>
                <li><i>Atlantic Standard Time</i></li>
                <li><i>S.A. Western Standard Time</i></li>
                <li><i>Pacific S.A. Standard Time</i></li>
                <li><i>Central Brazilian Standard Time</i></li>
                <li><i>Paraguay Standard Time</i></li>
                <li><i>Newfoundland and Labrador Standard Time</i></li>
                <li><i>E. South America Standard Time</i></li>
                <li><i>Montevideo Standard Time</i></li>
                <li><i>S.A. Eastern Standard Time</i></li>
                <li><i>Greenland Standard Time</i></li>
                <li><i>Mid-Atlantic Standard Time</i></li>
                <li><i>Azores Standard Time</i></li>
                <li><i>Cabo Verde Standard Time</i></li>
                <li><i>GMT Standard Time</i></li>
                <li><i>Greenwich Standard Time</i></li>
                <li><i>Morocco Standard Time</i></li>
                <li><i>Central Europe Standard Time</i></li>
                <li><i>Central European Standard Time</i></li>
                <li><i>Romance Standard Time</i></li>
                <li><i>W. Europe Standard Time</i></li>
                <li><i>W. Central Africa Standard Time</i></li>
                <li><i>Namibia Standard Time</i></li>
                <li><i>E. Europe Standard Time</i></li>
                <li><i>Egypt Standard Time</i></li>
                <li><i>Jordan Standard Time</i></li>
                <li><i>Libya Standard Time</i></li>
                <li><i>Middle East Standard Time</i></li>
                <li><i>Syria Standard Time</i></li>
                <li><i>TÃ¼rkiye Standard Time</i></li>
                <li><i>FLE Standard Time</i></li>
                <li><i>GTB Standard Time</i></li>
                <li><i>Israel Standard Time</i></li>
                <li><i>South Africa Standard Time</i></li>
                <li><i>Russian Standard Time</i></li>
                <li><i>Kaliningrad Standard Time</i></li>
                <li><i>Arab Standard Time</i></li>
                <li><i>E. Africa Standard Time</i></li>
                <li><i>Arabic Standard Time</i></li>
                <li><i>Iran Standard Time</i></li>
                <li><i>Arabian Standard Time</i></li>
                <li><i>Caucasus Standard Time</i></li>
                <li><i>Azerbaijan Standard Time</i></li>
                <li><i>Georgian Standard Time</i></li>
                <li><i>Mauritius Standard Time</i></li>
                <li><i>Afghanistan Standard Time</i></li>
                <li><i>Ekaterinburg Standard Time</i></li>
                <li><i>West Asia Standard Time</i></li>
                <li><i>Pakistan Standard Time</i></li>
                <li><i>India Standard Time</i></li>
                <li><i>Nepal Standard Time</i></li>
                <li><i>Central Asia Standard Time</i></li>
                <li><i>Sri Lanka Standard Time</i></li>
                <li><i>N. Central Asia Standard Time</i></li>
                <li><i>Myanmar Standard Time</i></li>
                <li><i>S.E. Asia Standard Time</i></li>
                <li><i>North Asia Standard Time</i></li>
                <li><i>China Standard Time</i></li>
                <li><i>Singapore Standard Time</i></li>
                <li><i>Taipei Standard Time</i></li>
                <li><i>W. Australia Standard Time</i></li>
                <li><i>North Asia East Standard Time</i></li>
                <li><i>Korea Standard Time</i></li>
                <li><i>Tokyo Standard Time</i></li>
                <li><i>Yakutsk Standard Time</i></li>
                <li><i>A.U.S. Central Standard Time</i></li>
                <li><i>Cen. Australia Standard Time</i></li>
                <li><i>A.U.S. Eastern Standard Time</i></li>
                <li><i>E. Australia Standard Time</i></li>
                <li><i>Tasmania Standard Time</i></li>
                <li><i>Vladivostok Standard Time</i></li>
                <li><i>West Pacific Standard Time</i></li>
                <li><i>Central Pacific Standard Time</i></li>
                <li><i>Fiji Islands Standard Time</i></li>
                <li><i>New Zealand Standard Time</i></li>
                <li><i>UTC+12</i></li>
                <li><i>Tonga Standard Time</i></li>
            </ul>
        </td>
    </tr>
    <tr>
        <td>VideoServer</td>
        <td>This flag controls the video server. Set it to <i>ON</i> to enable video streaming by using the RTSP protocol. Set this flag to <i>OFF</i> to disable video streaming.</td>
    </tr>
    <tr>
        <td>WDPEnabled</td>
        <td>This read-only value indicates whether Windows Device Portal is enabled for this console.</td>
    </tr>
</table>

### User  

| Option | Description |
| ------ | ----------- |
| DefaultUser | The default user who automatically signs in when the console starts. The user must have already been added to the console by using <b>xbUser</b> or the sign-in app on the console. If you add the user by using the sign-in app, make sure that you select the option to save the password. The value is the user's email address formatted as *myemailaddress*@xboxtest.com. When you use this option, the user is signed in to the console and then immediately signed out. This ensures that the user and password are present and valid on the console. If your app is running when this happens, it sees events signaling that a user has signed in and then signed out. |
| DefaultUserPairing | The controller pairing option for the default user. The allowed values are *gamepad*, *virtual*, and *anyphysical*, and *none*.<br/>&bull; *Gamepad*: Pairs to a physical gamepad<br/>&bull; *Virtual*: Pairs to any virtual gamepad<br/>&bull; *Anyphysical*: Pairs to the first physical controller (gamepad, wheel, or accessory) that's discovered<br/>&bull; *None*: Causes the user not to be paired to a controller on startup |
| HeadlessXUser | Allows the suppression of UI that would normally show when adding a user to the game with <b>XUserAddAsync</b>. The allowed values for this setting are *true* or *false*. For details about how to use this setting, see [Headless automation of XUser](../../../features/common/user/users-headless-automation.md). |



## Example

```cmd
C:\Program Files (x86)\Microsoft GDK\bin>xbconfig SandboxId
Sandbox ID not set.

C:\Program Files (x86)\Microsoft GDK\bin>xbconfig SandboxId=1
Sandbox ID: 1

The console must be restarted for these settings to take effect.

C:\Program Files (x86)\Microsoft GDK\bin>xbconfig SandboxId
Sandbox ID: 1

The console must be restarted for these settings to take effect.

xbConfig SandboxID=1 ProfilingMode=On HostName=MyHost
Sandbox ID: 1
ProfileMode: On
HostName: MyHost

For these settings to take effect, restart the console.  
```

## See also
  
[Command-line tools](../tools\tools-pc\commandlinetools/gr-commandlinetools-toc.md)  

[XTF transport errors](./xtf-transport-errors.md)  

[Network initialization and connectivity](../../../features/console/networking/initialization-connectivity-networking.md)  

[Connect (xbconnect.exe)](./xbconnect.md)  



