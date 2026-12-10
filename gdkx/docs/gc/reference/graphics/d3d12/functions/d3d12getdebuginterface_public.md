---
author: sdgmiller
title: "D3D12GetDebugInterface"
description: "Gets a debug interface."
kindex: D3D12GetDebugInterface
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '008145715aaa0a2709d6dc2c102f390651b1f116'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-d3d12getdebuginterface.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12GetDebugInterface


Gets a debug interface.

Use [D3D12GetInterface](./d3d12getinterface_public.md) to directly access newer interfaces, especially downlevel.


## Syntax

```cpp
HRESULT D3D12GetDebugInterface(
    const IID & riid,
    void  ppvDebug
)
```

### Parameters
*riid [in]*  
Type: const IID &

The globally unique identifier (<b>GUID</b>) for the debug interface.
The <b>REFIID</b>, or <b>GUID</b>, of the debug interface can be obtained by using the __uuidof() macro.
For example, __uuidof([ID3D12Debug](https://learn.microsoft.com/windows/desktop/api/d3d12sdklayers/nn-d3d12sdklayers-id3d12debug)) will get the <b>GUID</b> of the debug interface.


*ppvDebug [out, optional]*  
Type: void **

The debug interface, as a pointer to pointer to void.
See
[ID3D12Debug](https://learn.microsoft.com/windows/desktop/api/d3d12sdklayers/nn-d3d12sdklayers-id3d12debug) and
[ID3D12DebugDevice](https://learn.microsoft.com/windows/desktop/api/d3d12sdklayers/nn-d3d12sdklayers-id3d12debugdevice).


### Return value
Type: HRESULT

This method returns one of the [Direct3D 12 Return Codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).


## Remarks

The function signature PFN_D3D12_GET_DEBUG_INTERFACE is provided as a typedef, so that you can use dynamic linking techniques ([GetProcAddress](https://learn.microsoft.com/windows/desktop/api/libloaderapi/nf-libloaderapi-getprocaddress)) instead of statically linking.



#### Examples

Enable the D3D12 debug layer.


```cpp
// Enable the D3D12 debug layer.
{

ComPtr<ID3D12Debug> debugController;
if (SUCCEEDED(D3D12GetDebugInterface(IID_PPV_ARGS(&debugController))))
{
debugController->EnableDebugLayer();
}
}

```


Refer to the [Example Code in the D3D12 Reference](https://learn.microsoft.com/windows/desktop/direct3d12/notes-on-example-code).


<div class="code"></div>

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Functions](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-functions)

