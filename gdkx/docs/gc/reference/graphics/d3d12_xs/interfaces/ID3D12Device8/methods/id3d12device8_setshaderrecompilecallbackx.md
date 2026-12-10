---
author: sdgmiller
title: "SetShaderRecompileCallbackX (Xbox Series consoles)"
description: "Sets a callback to be invoked when the driver recompiles one or more shader stages for a pipeline state object."
kindex: SetShaderRecompileCallbackX
ms.author: trgram
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# SetShaderRecompileCallbackX (Xbox Series consoles)  

Sets a callback to be invoked when the driver recompiles one or more shader stages for a pipeline state object.  

## Syntax  

```cpp
void SetShaderRecompileCallbackX(
  D3D12XBOX_SHADER_RECOMPILE_CALLBACK pRecompileCallback
)
```

### Parameters  

*pRecompileCallback* &nbsp;&nbsp;\_In\_
Type: D3D12XBOX_SHADER_RECOMPILE_CALLBACK  

Callback function to be invoked after shader(s) recompile.  

### Return value  
Type: void  

## Remarks  
You can use this function to print a debug message or log a warning or error when pipeline state object creation causes one or more shaders to get recompiled.  

You can manually associate the original state object creation parameters with a thread ID and then use the `GetCurrentThread` function in the callback to retrieve them for additional context.  

## Requirements  

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  

## See also  

[d3d12_xs members](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  
[ID3D12Device8](./id3d12device8_serializestateobjectx.md)  


