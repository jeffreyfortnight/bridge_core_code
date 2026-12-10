---
author: sdgmiller
title: "ID3D12Fence1"
description: "Represents a fence. This interface extends ID3D12Fence, and supports the retrieval of the flags used to create the original fence."
kindex: ID3D12Fence1
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: f44f0efc2871deb1c4c244f1bd5b5b782360f48b
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nn-d3d12-id3d12fence1.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Fence1


Represents a fence. This interface extends [ID3D12Fence](../id3d12fence/id3d12fence_public.md), and supports the retrieval of the flags used to create the original fence.  This new feature is useful primarily for opening shared fences.
<div class="alert"><b>Note</b>  <b>ID3D12Fence1</b> was introduced in the Windows 10 Fall Creators Update, and is the latest version of the [ID3D12Fence](../id3d12fence/id3d12fence_public.md) interface. Applications targeting Windows 10 Fall Creators Update and later should use <b>ID3D12Fence1</b> instead of earlier versions.</div><div> </div>


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Interfaces](https://learn.microsoft.com/windows/win32/direct3d12/direct3d-12-interfaces)



[Fence Based Resource Management](https://learn.microsoft.com/windows/win32/direct3d12/fence-based-resource-management)



[ID3D12Fence](../id3d12fence/id3d12fence_public.md)



[Multi-engine synchronization](https://learn.microsoft.com/windows/win32/direct3d12/user-mode-heap-synchronization)
