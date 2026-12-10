---
author: sdgmiller
title: "GetDevice"
description: "Gets a pointer to the device that created this interface."
kindex: ID3D12DeviceChild::GetDevice
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12devicechild-getdevice.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12DeviceChild::GetDevice


Gets a pointer to the device that created this interface.


## Syntax

```cpp
void GetDevice(
    const IID & riid,
    void** ppvDevice
)
```

### Parameters
*riid*  
Type: const IID &

The globally unique identifier (<b>GUID</b>) for the device interface.
The <b>REFIID</b>, or <b>GUID</b>, of the interface to the device can be obtained by using the __uuidof() macro.
For example, __uuidof([ID3D12Device](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)) will get the <b>GUID</b> of the interface to a device.


*ppvDevice [out, optional]*  
Type: <b>void**</b>

A pointer to a memory block that receives a pointer to the [ID3D12Device](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md) interface for the device.


### Return value
Type: void

This method returns one of the [Direct3D 12 Return Codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).


## Remarks

Any returned interfaces have their reference count incremented by one, so be sure to call ::release() on the returned pointers before they are freed or else you will have a memory leak.



#### Examples

The [D3D12Multithreading](https://learn.microsoft.com/windows/desktop/direct3d12/working-samples) sample uses <b>ID3D12DeviceChild::GetDevice</b> as follows:



```cpp
// Returns required size of a buffer to be used for data upload
inline UINT64 GetRequiredIntermediateSize(
_In_ ID3D12Resource* pDestinationResource,
_In_range_(0,D3D12_REQ_SUBRESOURCES) UINT FirstSubresource,
_In_range_(0,D3D12_REQ_SUBRESOURCES-FirstSubresource) UINT NumSubresources)
{
D3D12_RESOURCE_DESC Desc = pDestinationResource->GetDesc();
UINT64 RequiredSize = 0;

ID3D12Device* pDevice;
pDestinationResource->GetDevice(__uuidof(*pDevice), reinterpret_cast<void**>(&pDevice));
pDevice->GetCopyableFootprints(&Desc, FirstSubresource, NumSubresources, 0, nullptr, nullptr, nullptr, &RequiredSize);
pDevice->Release();

return RequiredSize;
}

```


Refer to the [Example Code in the D3D12 Reference](https://learn.microsoft.com/windows/desktop/direct3d12/notes-on-example-code).

<div class="code"></div>

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12DeviceChild](../gc\reference\graphics\d3d12\interfaces\id3d12devicechild/id3d12devicechild_public.md)

