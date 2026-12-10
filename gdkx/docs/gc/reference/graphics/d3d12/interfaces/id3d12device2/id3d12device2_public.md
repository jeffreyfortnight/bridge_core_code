---
author: sdgmiller
title: "ID3D12Device2"
description: "Represents a virtual adapter. This interface extends ID3D12Device1 to create pipeline state objects from pipeline state stream descriptions."
kindex: ID3D12Device2
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: f44f0efc2871deb1c4c244f1bd5b5b782360f48b
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nn-d3d12-id3d12device2.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device2


Represents a virtual adapter. This interface extends [ID3D12Device1](../id3d12device1/id3d12device1_public.md) to create pipeline state objects from pipeline state stream descriptions.
<div class="alert"><b>Note</b>  This interface was introduced in Windows 10 Creators Update. Applications targeting Windows 10 Creators Update should use this interface instead of earlier or later versions. Applications targeting an earlier or later version of Windows 10 should use the appropriate version of the <b>ID3D12Device</b> interface.</div><div> </div>


## Remarks

Use [D3D12CreateDevice](../../../d3d12_x/functions/d3d12createdevice.md) to create a device.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Interfaces](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-interfaces)



[ID3D12Device](../../../d3d12_x/interfaces/id3d12device/id3d12device.md)



[ID3D12Device1](../id3d12device1/id3d12device1_public.md)
