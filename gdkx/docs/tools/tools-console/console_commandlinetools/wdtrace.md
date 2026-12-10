---
author: aablackm
title: "Event tracing (wdtrace.exe)"
description: "Performs event tracing."
kindex: wdtrace.exe
ms.topic: article
edited: 05/29/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Event tracing (wdtrace.exe)  

Use this tool to start, stop, and collect event trace logs on the console.  

| Command | Description |
| --- | --- |
| [start](#wdtrace_start) | Starts an event-tracing session on the remote console |
| [stop](#wdtrace_stop) | Stops a trace |
| [log](#wdtrace_log) | Collects a log |


<a id="wdtrace_start"></a>

## wdtrace start  

Starts an event-tracing session on the remote console.  

``` wdTrace start <tracetype>  ```  

| Option | Description |   
| --- | --- |  
| `tracetype` | The type of tracing session. Allowed values: <br/>advancedmp - Advanced multiplayer capture.<br/>netcap - Network packet capture. |  

<a id="wdtrace_stop"></a>

## wdtrace stop

Stops an event-tracing session on the remote console and writes the trace files to etlfile/directory.  

``` wdTrace stop [etlfile/directory] ```

| Option | Description |   
| --- | --- |  
| `etlfile/directory` | The file or directory to write the trace files to. |  

<a id="wdtrace_log"></a>

## wdtrace log  

Collects a log during an event-tracing session on the remote console.  

``` wdTrace log <logtype> ```

| Option | Description |   
| --- | --- |  
| `logtype` | The log type to collect. Allowed value: <br/>netstate - Network state. |  


## See also  

 [Console Command-line tools](./consolecommandlinetools.md)  

 [XTF transport errors](../commandlinetools/xtf-transport-errors.md)  


