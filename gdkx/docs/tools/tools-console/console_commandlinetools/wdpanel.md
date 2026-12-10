---
author: aablackm
title: "Front panel management (wdpanel.exe)"
description: "Views and manipulates the console's front panel."
kindex: wdPanel.exe
ms.topic: article
edited: 05/27/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# View and manipulate the console's front panel (wdpanel.exe)  

Use this tool to view and manipulate the console's front panel.  
  
| Command | Description |
| --- | --- |
| [button](#wdapp_button) | Presses a button on the front panel |
| [screenshot](#wdapp_screenshot) | Takes a front panel screenshot |
| [script](#wdapp_script) | Applies a script to a front panel button |
| [enable](#wdapp_enable) | Enables the front panel display | 
| [disable](#wdapp_disable) | Disables the front panel display |

<a id="wdapp_button"></a>

## wdpanel button

Presses a button on the front panel.  

```wdpanel button <buttonValue>```

| Option | Description | 
| --- | --- |
| `buttonValue` | The button to press. The allowed values are 1&ndash;5, up, down, left, right, select, and switch. |

<a id="wdapp_screenshot"></a>

## wdpanel screenshot

Takes a front panel screenshot in the PNG file format.  

``` wdpanel screenshot [<filename>] ```

| Option | Description |
| --- | --- |
| `filename` | The name of the output file. |

<a id="wdapp_script"></a>

## wdpanel script

Applies a built-in or custom script to a front panel button. The script must
already be present on the console and be identified by name, not file path.  

``` wdpanel script <buttonNumber> <scriptname> [custom] ```  

| Option | Description |
| --- | --- |
| `buttonNumber` | The number of the front panel button. The allowed values are 1&ndash;5. |
| `scriptname` | The name of the script to apply to the specified button. |
| `custom` | |

<a id="wdapp_enable"></a>

## wdpanel enable  

Enables the front panel display.  

``` wdpanel enable ```

<a id="wdapp_disable"></a>

## wdpanel disable  

Clears and disables the front panel display.  

``` wdpanel disable ```

## See also  
 [Console Command-line tools](./consolecommandlinetools.md)  

 [XTF transport errors](../commandlinetools/xtf-transport-errors.md)  


