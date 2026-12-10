---
author: aablackm
title: "Run (wdRun.exe)"
description: "Runs the specified command in the appropriate operating system."
kindex: wdRun.exe
ms.topic: article
edited: 05/29/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Run (wdRun.exe)  

Use this tool to run the specified command (along with any provided parameters) in the appropriate operating system.  

``` wdRun [/A] [/D:path] [/WTP[:sec]] [/WTO[:sec]] command  ```

| Option | Description |   
| --- | --- |  
| `/A` | Return immediately after starting the command without waiting for completion |  
| `/D:path` | Specifies the working directory for the command |  
| `/WTP[:sec]` | /WTP[:sec] can be specified when run from the System OS to block until the Title process is ready for interaction. Default timeout is 180 seconds and can be configured by providing an optional timeout value in seconds(ex: /WTP:200). Use a value of -1 or 'infinite' to wait indefinitely. |
| `/WTO[:sec]` | /WTO[:sec] can be specified when run from the System OS to block until the Title OS is ready for interaction. Default timeout is 180 seconds and can be configured by providing an optional timeout value in seconds(ex: /WTO:200). Use a value of -1 or 'infinite' to wait indefinitely. |
| `/V` | Show verbose output. This option will append information about where return values are coming from (whether the exit code is from the remotely run process or from wdRun).
| `command` | The command to run |   

## See also  
 [Console Command-line tools](./consolecommandlinetools.md)   

 [XTF transport errors](../commandlinetools/xtf-transport-errors.md)  


