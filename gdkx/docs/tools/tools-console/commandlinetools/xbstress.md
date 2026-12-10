---
author: aablackm
title: "Stress (xbstress.exe)"
description: "Simulates a stressor (such as heavy hard drive usage) on a console."
ms.assetid: 66c41ff9-9b2e-800f-fec9-e82a97421674
kindex:
- Stress (xbstress.exe)
- xbstress.exe
ms.topic: article
edited: 10/15/2020
ms.date: '10/14/2026'
permissioned-type: private
---

# Stress (xbstress.exe)
  
As a Gaming eXtensions Development Kit (GXDK) developer, use this tool to simulate loads on the shared-resource partition and to test whether your title functions correctly in stressful situations, such as when a shared-resource app is causing heavy usage of the hard drive.

> **xbstress** *command* [type=level] [/X[:]*address[+&lt;accesskey>]*]

| Option | Description |
| --- | --- |
| *command* | The stress command to run. See [Stress commands](#stress-commands) for a list of supported commands. |
| type=level|The type of a stressor and the level of stress to be applied. Supported values for the type and level are detailed as follows. Use an appropriate level for the type of stress you choose to apply. |
| /P | Path to a simulation profile JSON file. Must be used with `/S` and the `simulate` command. See [Simulation profile file format](#simulation-profile-file-format). |
| /S | Name of the stress model in the `/P` profile to run. Matching is case-insensitive. |
| /H|Specifies the stress operation only targets the host OS. This allows stress simulation in situations where the system OS cannot be reached.|
| /X[:]address[+&lt;accesskey>] | <ul><li>Use this option to specify the host name or address (shown as <b>Tools IP</b> on the console) of a targeted console without changing the default console. For details about setting a host name for a console, see [Setting a host name for the console IP address](../../../gdk-dev/console-dev/dev-kits/settings/setting-a-hostname.md).</li><li>If you don't use this option, the default console (previously set by [Connect (xbconnect.exe)](./xbconnect.md)) is used.</li><li>Use the <i>accesskey</i> string to provide console access only to those people who have the access key.</li><li> Set the access key by using the command <b>xbconfig</b> <b>accesskey=<i>your-key</i></b>, and then restart your console to make the access key effective.</li><li>To access a console that's configured with an access key, include a plus sign (+) and the access key after the IP address or host name of the console.</li><li>If an access key is provided when the default console is set by **xbconnect**, the access key is stored as part of the default console's address.</li><li>For more information about access keys, see the System section under [Allowed key values in xbconfig](xbconfig.md#allowed-key-values).</li></ul>   |
| /LC | Specify the locale code. Used to overide the default locale code |


## Stress commands

This table describes the commands that `xbstress` supports:

| Command | Description |
| --- | --- |
| disconnect | Represents a network disconnect scenario. This operation closely matches an actual physical pull of the network cable, including the title receiving expected events about the link status change. Most tools will not work against the console while the simulation is running as all networking traffic to the system OS will be blocked. |
| start stressor_type=level ... | Starts one or more stress inducers. |
| simulate simulation_type=level | Starts a simulation stress inducer. |
| simulate /P:file /S:model | Starts a network simulation defined in a simulation profile JSON file. See [Simulation profile file format](#simulation-profile-file-format). |
| stop | Stops all currently running stress inducers and simulations. |
| status | Displays the current status. You don't need to specify any stress type with this command. |
| set channel=N network=level [addresses=...] | <ul><li>Sets the network simulation properties for use with a channel-based network simulation. </li><li> After setting up the properties, use xbstress simulate network=channels to start the channel-based network simulation. </li><li> Wildcard characters aren't supported for specifying addresses. </li><li> For a description of how to use channels to simulate advanced conditions like blocking access to live services, see [Network stress tests on Xbox Dev Kits](../../../features/console/networking/tools/netstress-networking.md). |
| set tcpportexemptions=port[;port;port;...] | The Transmission Control Protocol (TCP) ports to be exempted from a network simulation.|
| set udpportexemptions=port[;port;port;...] | The User Datagram Protocol (UDP) ports to be exempted from a network simulation.|
 
<a id="ID4EIE"></a>

   

## Types of stress inducers (xbstress start)  
   
  
The type of the stress inducer to be started. To initiate stress with these types of inducers, use **xbstress start type=level**.

| Inducer | Description |
| --- | --- |
| disk | Hard drive stress inducer |
| l2cache | L2 cache stress inducer |
| inbwlimitkbps | Network inbound bandwidth limit |
| outbwlimitkbps | Network outbound bandwidth limit |
| packetloss | Network packet loss |
| latencyms | Network latency |
| jitterms | Network latency jitter. Requires `latencyms`. |
| packetreordering | Network packet reordering |
| packetcorruption | Network packet corruption |
| packetduplication | Network packet duplication |

<a id="ID4EEG"></a>

## Types of stress simulation (xbstress simulate)  

A stress simulation type. To initiate stress with these types, use **xbstress simulate type=level**.

| Inducer | Description |
| --- | --- |
| systemui | System UI simulation stress inducer |
| network | Network emulation stress inducer |
| cpu6 | Simulates activity on the seventh processing core |

<a id="ID4EPH"></a>

## Network simulation properties (xbstress set)  

A network simulation property for use with a channel-based network simulation.  

| Property | Description |
| --- | --- |
| channel | The network channel |
| addresses | The addresses in the network channel |
| network | The network stressor level to be applied to the channel |
| tcpportexemptions | A semicolon delimited list of TCP port numbers that are included in the network simulation settings. Cannot be used while any port exemption or UDP port inclusion is used. Set this to 0 to include all TCP ports. Port inclusion in TCP will exempt the entire set of UDP ports from network stress. |
| udpportexemptions | A semicolon delimited list of UDP port numbers that are included in the network simulation settings. Cannot be used while any port exemption or TCP port inclusion is used. Set this to 0 to include all UDP ports. Port inclusion in UDP will exempt the entire set of TCP ports from network stress. |

<a id="ID4ESAAC"></a>

## Stress levels  

A stress inducer of a particular type accepts the corresponding stress levels. Use a stress level that's appropriate for the stress type that you specify.

| Stress type | Valid values |
| --- | --- |
| disk | 1-100 (maximum stress) |
| l2cache | 1-100 (maximum stress) |
| systemui | 1 |
| inbwlimitkbps | 192-70,000 Kbps |
| outbwlimitkbps |192-70,000 Kbps |
| packetloss | 1-100 percent |
| latencyms | 1-10,000 milliseconds |
| jitterms | 0-10,000 milliseconds |
| packetreordering | 1-100 percent |
| packetcorruption | 1-100 percent |
| packetduplication | 1-100 percent |
| network | See [Network stress values](#network-stress-values) below. |
| cpu6 | <ul><li>max - Throttles the seventh CPU core to its maximum workload while a title is running full-screen, with support for the seventh CPU core enabled. </li><li> spikes - Throttles the seventh CPU core to its maximum workload for short intervals, creating periodic spikes of activity while a title is running full-screen, with support for the seventh CPU core enabled. </li></ul> |
|channel|0â€“15 (channel order) </br> Channels are processed from lowest to highest. Multiple channels can be set, and channel values don't need to be in consecutive order. Each channel must also specify a network level and optional addresses to be affected. </br> The default is all addresses. For a description of how to use channels to simulate advanced conditions like blocking access to live services, see [Network stress tests on Xbox Dev Kits](../../../features/console/networking/tools/netstress-networking.md).|
| addresses | A semicolon-delimited list of IPv4 addresses, IPv6 addresses, and/or host names. Subnet masks are optional but supported. Wildcard characters can't be used for addresses. |

### Network stress values

The supported values for the network stress type are describe in the following table:

| Value|Description|
| --- |--- |
| min | Represents the minimum operating requirements of Xbox One. It's a certification requirement that titles be able to support this environment without freezing or crashing. This simulates 192-Kbps download speeds, 192-Kbps upload speeds, 1 percent packet loss, and 75 milliseconds of a round-trip latency. |
| avg | Represents the connectivity that's considered average according to the 2013 market data from the United States, which is roughly aligned to DSL subscriptions. This simulates 1-Mbps download speeds, 700-Kbps upload speeds, 1 percent packet loss, and 50 milliseconds of a round-trip latency. |
| exc | Represents connectivity considered excellent according to the 2013 market data from the United States, which is roughly aligned to broadband or cable connectivity. This simulates 35-Mbps download speeds, 10-Mbps upload speeds, 0.5 percent packet loss, and 30 milliseconds of a round-trip latency. |
| broken | Simulates a loss of connectivity. Note that even when this value is specified, development tools like the debugger, command-line tools, and PIX continue to work. |
| disconnect | Represents a network disconnect scenario. This operation closely matches an actual physical pull of the network cable, including the title receiving any expected events about the link status change. Most tools will not work against the console while the simulation is running as all networking traffic to the system OS will be blocked. </br></br> **NOTE:** To use the **disconnect** scenario, you must be connected to the Host IP address on the target console. The Host IP address can be found by running **xbconnect** on a console and observing the IP address referenced in the HOST: row. Running **xbconnect &lt;Host IP Address>** will allow for this network simulation scenario to work properly. |
| channels | Represents a channel-based network simulation. To run channel network simulations, at least one channel must be set by using the set command. For a description of how to use channels to simulate advanced conditions like blocking access to live services, see [Network stress tests on Xbox Dev Kits](../../../features/console/networking/tools/netstress-networking.md). |
| gamestreaming-min | Only applies to the streaming connection. Corresponds to the minimum recommendations for game streaming. |
| gamestreaming-avg | Only applies to the streaming connection. Corresponds to the median network conditions of users who are using game streaming via Xbox Game Streaming. The specific values will change over time. |
| gamestreaming-top25 | Only applies to the streaming connection. Corresponds to network conditions of the top 25 percent of users who are using game streaming via Xbox Game Streaming. The specific values will change over time. |

## Simulation profile file format

`xbstress simulate /P:<file> /S:<modelName>` loads a network stress model from a JSON file. Both `/P` and `/S` are required, and they can't be combined with stress inducers on the same command line.

> [!IMPORTANT]
> Simulation profiles currently support a single network condition. To combine bandwidth, latency, jitter, and packet-loss settings, use `xbstress start` with multiple [stress inducers](#types-of-stress-inducers-xbstress-start) instead (for example, `xbstress start inbwlimitkbps=1024 outbwlimitkbps=700 latencyms=50 packetloss=1`).

```json
{
  "StressModels": [
    {
      "Name": "SlowDownload",
      "Description": "Limits download bandwidth to 2 Mbps.",
      "TimeSeries": [
        {
          "Duration": "30 mins",
          "NetworkModel": {
            "DownloadBandwidth": "2 Mbps"
          }
        }
      ]
    }
  ]
}
```

```cmd
xbstress simulate /P:C:\profiles\myprofile.json /S:SlowDownload
```

### Top-level and stress model properties

| Property | Type | Description |
| --- | --- | --- |
| `StressModels` | array | Required. One or more stress models. |
| `Name` | string | Required. The name used with `/S`. |
| `Description` | string | Optional. Ignored by xbstress. |
| `TimeSeries` | array | Required, must not be empty. Only the first entry is applied. |
| `Duration` | string | Optional. Format `"<n> secs"`, `"<n> mins"`, or `"<n> hours"`. Parsed but not currently enforced; stress runs until `xbstress stop`. |
| `NetworkModel` | object | Required in each `TimeSeries` entry. |

### NetworkModel properties

All values are JSON strings in the form `"<integer> <unit>"`, with a single space between the number and the unit. xbstress applies **only the first** property that has a nonzero numeric value, checked in the order listed in the following table. A property that's missing, `0`, or non-numeric (for example, `"NotSupported ms"`) is skipped.

| Property | Units | Range | Equivalent `start` inducer |
| --- | --- | --- | --- |
| `DownloadBandwidth` | `Mbps`, `Gbps` (1 Mbps = 1,024 Kbps) | 192-70,000 Kbps | `inbwlimitkbps` |
| `UploadBandwidth` | `Mbps`, `Gbps` | 192-70,000 Kbps | `outbwlimitkbps` |
| `RoundtripLatency` | `secs`, `mins`, `hours` | 0-10,000 ms | `latencyms` |
| `Jitter` | `secs`, `mins`, `hours` | 0-10,000 ms | `jitterms` |
| `PacketLoss` | `%` | 1-100 | `packetloss` |
| `PacketReordering` | `%` | 1-100 | `packetreordering` |
| `PacketCorruption` | `%` | 1-100 | `packetcorruption` |
| `PacketDuplication` | `%` | 1-100 | `packetduplication` |
| `Burst` | `"true"` or `"false"` | Not applicable | None. Enables bursty latency; only affects `RoundtripLatency`. |

Other objects, such as `Cpu6Model`, `DiskModel`, `L2CacheModel`, and `SystemUiModel`, are ignored.

<a id="ID4EJHAC"></a>

## Examples  

```cmd
xbstress start disk=100
xbstress start l2cache=100
xbstress start disk=100 l2cache=100
xbstress start inbwlimitkbps=256 outbwlimitkbps=192 packetloss=1 latencyms=75
xbstress simulate systemui=1
xbstress set tcpportexemptions=50000;50001;50100
xbstress set udpportexemptions=50000;50001;50100
xbstress simulate network=min
xbstress simulate network=avg
xbstress simulate network=exc
xbstress simulate network=broken
xbstress simulate network=disconnect
xbstress simulate cpu6=max
xbstress simulate /P:simulationProfile.json /S:SlowDownload
xbstress stop
xbstress status

xbstress set tcpportexemptions=50000;50001;50100
xbstress set udpportexemptions=50000;50001;50100
xbstress set channel=0 network=broken addresses=achievements.xboxlive.com
xbstress set channel=1 network=min
xbstress simulate network=channels
xbstress stop  
```
  
<a id="ID4EQHAC"></a>

## See also

 [Command-line tools](../tools\tools-pc\commandlinetools/gr-commandlinetools-toc.md)

 [XTF transport errors](./xtf-transport-errors.md)

 [Xbox network stress](../../../features/console/networking/tools/netstress-networking.md) 



