---
author: M-Stahl
title: "ACP_SUBMIT_COMMAND_TYPE"
description: "Indicates whether to check the command to be submitted and all past commands are completed before returning."
kindex: ACP_SUBMIT_COMMAND_TYPE
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: private
---

# ACP_SUBMIT_COMMAND_TYPE  

Indicates whether to check the command to be submitted and all past commands are completed before returning.    

## Syntax  
  
```cpp
enum ACP_SUBMIT_COMMAND_TYPE    
{  
    ACP_COMMAND_IGNORE_COMPLETION = 0,  
    ACP_COMMAND_WAIT_FOR_COMPLETION = 1  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| ACP_COMMAND_IGNORE_COMPLETION | Ignore command completion. |  
| ACP_COMMAND_WAIT_FOR_COMPLETION | Wait for command completion. |  
  
  
## Requirements  
  
**Header:** acphal.h  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
## See also  
[acphal](../reference\audio\acphal/acphal_members.md)  

  
  


