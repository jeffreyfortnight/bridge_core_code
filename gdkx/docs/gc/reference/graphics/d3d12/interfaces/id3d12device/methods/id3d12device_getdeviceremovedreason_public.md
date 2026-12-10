---
author: sdgmiller
title: "GetDeviceRemovedReason"
description: "Gets the reason that the device was removed."
kindex: ID3D12Device::GetDeviceRemovedReason
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: f063a138f72adcae64fbe950339d6a32a81f658d
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device-getdeviceremovedreason.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device::GetDeviceRemovedReason


Gets the reason that the device was removed, or **S_OK** if the device isn't removed. To be called back when a device is removed, consider using [ID3D12Fence::SetEventOnCompletion](../../id3d12fence/methods/id3d12fence_seteventoncompletion_public.md) with a value of **UINT64_MAX**. That's because device removal causes all fences to be signaled to that value (which also implies completing all events waited on, because they'll all be less than **UINT64_MAX**).


## Syntax

```cpp
HRESULT GetDeviceRemovedReason(
)
```

### Parameters
### Return value
Type: HRESULT

This method returns the reason that the device was removed.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Device](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)

