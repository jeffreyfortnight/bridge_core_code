---
author: aablackm
title: "CPU performance (xbperf.exe)"
description: "Starts or stops an event tracing session on the remote console."
ms.assetid: 5a95a530-167a-d0a1-d0b4-4707218cabab
kindex:
- CPU performance (xbperf.exe)
- CPU performance, remote
- xbperf.exe
- tools options, remote execute
ms.topic: article
edited: '09/17/2020'
ms.date: '08/01/2022'
permissioned-type: private
---

# CPU performance (xbperf.exe)

Use this tool to start or stop an Event Tracing for Windows (ETW) session on a remote console. Traces captured with **xbperf** are used to diagnose CPU, memory, and file IO performance issues in your title by using [Windows Performance Analyzer (WPA)](https://docs.microsoft.com/windows/win32/api/), [PIX](../pix/pix.md), or any other tool capable of analyzing ETW traces.

**xbperf** can be used either to start and stop a profiling session, or to view basic memory statistics, including memory allocated by partition.  Use the /start and /stop options to manage a profiling session.  Use the /memory option to view memory statistics.

<table>
<tr><td><b>xbperf</b> [/start] [/stop <i>etlfile</i>] [/alloc] [/nocallstack] [/nosampling] [/interval <i>n</i>] [/memory] [/pid <i>n</i>] [/X <i>address</i>]

</td></tr>
</table>


| Option | Description |
| ------ | ----------- |
| /start | Starts a profiling session on a remote console.  Profiling sessions are started in the Game OS by default.  The Game OS must be running before starting a profiling session.  To start a profiling session in the system OS, use the /x/system option along with /start. |
| /stop <i>etlfile</i> | Stops a profiling session on a remote console and writes the trace file to an .etl file.<br>Default: xbperf.etl in the current directory |
| /alloc | Enables memory allocation event collection. Enabling allocation tracking will make diagnosing application memory problems easier, but adds additional overhead. If no process id is specified with the /pid option, the current game process will be targeted for heap event tracing in the Game OS.  /pid is required when not targeting the Game OS.  Valid only when used with <b>/start</b>.<br>Default: disabled |
| /nocallstack | Disables the process of collecting CPU callstacks. Using this option makes diagnosing some performance problems harder but will reduce the overhead of the command.  Valid only when used with <b>/start</b>.<br>Default: enabled |
| /nosampling | Disables the process of collecting CPU time-based profiles. When you disable profiling, it makes diagnosing problems with app performance harder, but it reduces the overhead of the command.  Valid only when used with <b>/start</b>.<br>Default: enabled |
| /interval <i>n</i>| Sets the CPU sampling interval, measured in 100 nanoseconds. Valid values of <i>n</i> are in the range of 1000 to 10,000,000. A value of 10,000 specifies that one sample is to be collected per millisecond.  Valid only when used with <b>/start</b>.<br>Default: n = 10000 |
| /memory | Displays memory statistics by partition and by process. If a process ID (PID) is specified using <b>/pid</b>, statistics are displayed only for that process. If no PID is specified, statistics are displayed for all process running in the Game OS. The <b>/memory</b> switch can only be used when connected to the exclusive partition (<b>/x/title</b>). |
| /pid <i>n</i>| Specifies a PID to be used with the <b>/memory</b> or <b>/alloc</b> options. |
| /X <i>address</i> | The host name or address of a remote console. Doesn't change the default console. If you don't provide this switch, the default console (previously set with xbconnect) is used as the remote console. <br>Default: xbperf.exe connects to the <code>title</code> partition. To connect to the <code>system</code> partition, specify <b>/X/system</b>.  |
| /LC | Specify the locale code. Used to overide the default locale code |


<a id="remarks"></a>

## Remarks

### Starting and stopping a profiling session

Use the **/start** option to start a profiling trace.  Your title incurs runtime overhead as the result of running ETW traces. The amount of runtime overhead can be reduced by disabling callstack collection using **/nocallstack**, by disabling the collection of CPU samples by using **/nosampling**, or by increasing the sampling interval by using **/interval**.

```
xbperf /start /interval 5000 /nocallstack
```

> [!NOTE]
> Using these options reduces the precision of the performance data collected with xbperf.exe.

Use the **/alloc** option with **/start** to collect data on memory allocations.  Allocations made using [XMemVirtualAlloc](../../../reference/system/xmem/functions/xmemvirtualalloc.md), [HeapAlloc](/windows/win32/api/heapapi/nf-heapapi-heapalloc), [XMemAlloc](../../../reference/system/xmem/functions/xmemalloc.md), and any [custom allocators](../pix/pix-custom-memory-allocators.md) are all tracked.  Specify a process id using **/pid** to collect memory allocaton data for a specific process.  If **/pid** is not specified, memory allocation data will be collected for the current game process in the Game OS.

```
xbperf /start /alloc /pid 456
```

If you have a USB drive plugged in and configured for developer storage, xbperf.exe writes the tracing data to the USB drive. This helps improve the accuracy of profiling, especially when profiling the file IO patterns of your title.

When a trace is stopped by using the **/stop** command-line switch, xbperf.exe copies the resulting .etl file from the console back to your development PC.
 * The default file name is xbperf.etl.
 * The default location is the current directory.

 These options can be overridden by providing a path and file name as part of **/stop**.

 ```
 xbperf /stop c:\temp\mytracefile.etl
 ```

 Use [PIX](../pix/pix.md), [WPA](https://docs.microsoft.com/windows/win32/api/), or any tool that can analyze .etl files, to view the trace.  

 To analyze the trace in PIX, [convert the etl file into a Timing Capture](../pix/pix-convert-etl-files.md). Using PIX allows you to use the CPU sampling, memory and file io profiling features in [Timing Captures](../pix/new-timing-captures.md) to analyze your etl data.

To analyze the trace using WPA, install WPA by selecting the **Windows Performance Toolkit** option while installing the Windows 10 SDK.

![Screenshot of the Windows 10 SDK, showing the Select the features you want to change pane with the highlighted Windows Performance Toolkit option](xbperf.png)


### Displaying memory statistics for the Game OS

Use the **/memory** and **/pid** options to display memory statistics for the Game OS. These statistics include memory usage by partition and by memory type. If a PID is supplied by using **/pid**, xbperf.exe displays memory statistics for just that process. If no PID is supplied, memory statistics for all processes are displayed. The hexadecimal numbers that are displayed in the Allocation by memory type (of the following example) are the same values in the <code>Type</code> field in the [XMEM_BASIC_INFORMATION](../../../reference/system/xmem/structs/xmem_basic_information.md) structure, returned by [XMemVirtualQuery](../../../reference/system/xmem/functions/xmemvirtualquery.md).

The following is an example of the memory statistics displayed when **/pid** and **/memory** are passed to xbperf.exe.

```
xbperf /memory /pid 456
```

```
Partition utilization

Game used 245.16 / 5280.00 MB (257069056 / 5536481280 bytes)
    Stacks used 0.27% (0.66 MB (696320 bytes)) of the memory used by the game partition
Tools used 283.59 / 16896.00 MB (297361408 / 17716740096 bytes)

Processes

696 \\?\Volume{c90fdbae-cf4a-11e9-b512-806e6f6e6963}\d$\Drives\Development\MockGameX_zjr0dfhgjwvde\MockGameX.exe
    Allocation by memory type:
        0x20000 25.73 MB (26980352 bytes)
        0x40000 2.22 MB (2326528 bytes)
        0x1000000 35.68 MB (37416960 bytes)
    Allocation by partition:
        Title memory 32.40 MB (33972224 bytes)
        Tooling memory 0.00 MB (0 bytes)
        System memory 31.23 MB (32751616 bytes)

Report completed
```

### Profiling a title's initialization and startup code

A title's startup code can be profiled using a combination of **xbperf** and [xbapp](./xbapp.md). Use the following steps to capture a trace from a launch:

1. Use [xbapp](xbapp.md#xbapp_launch) to launch your title in the deferred execution state.
2. Start your **xbperf** trace.
3. Continue your title's execution using [xbapp](xbapp.md#xbapp_continueexecution).
4. Stop the **xbperf** trace when desired.

### Compatibility with Xbox One Software Development Kit titles

The version of xbperf.exe that ships in the Microsoft Game Development Kit (GDK) can't be used to take ETW traces of titles that are built with the July 2018 (or earlier) Xbox One Software Development Kit. The converse is also trueâ€”the version of xbperf.exe that ships in the Xbox One Software Development Kit can't be used to take captures of GDK titles.

Two copies of xbperf.exe are present if both the Xbox One Software Development Kit and the GDK are installed on the same development PC.
 * The GDK version is in C:\Program Files (x86)\Microsoft GDK\bin.
 * The Xbox One Software Development Kit version is in C:\Program Files (x86)\Microsoft Durango XDK\bin.

Attempting to use the GDK version of xbperf.exe when an Xbox One Software Development Kit exclusive resource title is running results in the following error:

```
Failed with error (0x80070002): The system cannot find the file specified.
```
<a id="ID4EXE"></a>

## See also

 [Command-line tools](../tools\tools-pc\commandlinetools/gr-commandlinetools-toc.md)

 [XTF transport errors](./xtf-transport-errors.md)




