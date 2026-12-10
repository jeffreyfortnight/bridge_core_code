---
author: sdgmiller
title: "D3D12XboxCreateDevice (Xbox One family)"
description: "Creates a device that represents the display adapter."
kindex: D3D12XboxCreateDevice
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XboxCreateDevice (Xbox One family)  

Creates a device that represents the display adapter on an Xbox.  

## Syntax  
  
```cpp
HRESULT D3D12XboxCreateDevice(  
         IGraphicsUnknown* pAdapter,  
         const D3D12XBOX_CREATE_DEVICE_PARAMETERS* pParameters,  
         REFIID riid,  
         void** ppDevice  
)  
```  
  
### Parameters  
  
*pAdapter* &nbsp;&nbsp;\_In\_opt\_  
Type: IGraphicsUnknown*  

A pointer to the video adapter to use when a creating a device. To use the default adapter, set to **NULL** .  

*pParameters* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_CREATE_DEVICE_PARAMETERS*](../structs/d3d12xbox_create_device_parameters.md)  

A pointer to a [D3D12XBOX_CREATE_DEVICE_PARAMETERS](../structs/d3d12xbox_create_device_parameters.md) structure that contains the parameters to use to create the device.  

*riid* &nbsp;&nbsp;\_In\_  
Type: REFIID  

The globally unique identifier (GUID) for the device interface.

*ppDevice* &nbsp;&nbsp;\_Outptr\_opt\_  
Type: void**  

A pointer to a memory block that receives a pointer to the device.  

### Return value

Type: HRESULT

Returns S_OK if successful; otherwise, returns an error code.

Returns E_NOINTERFACE:

* If *pAdapter* doesn't specify an **ID3D12Device**
* If it's not possible to create the adapter for the device

Returns E_INVALIDARG if *pParameters* is a null pointer.

## Remarks

Stock Direct3D 12 isn't supported for games built for Microsoft Game Development Kit (GDK) on Xbox. To create a Direct3D 12 device for DirectX 12.X, use the **D3D12XboxCreateDevice** method.

To obtain the objects to pass to *riid* and *ppDevice*, use the [IID_PPV_ARGS](https://learn.microsoft.com/windows/win32/api/combaseapi/nf-combaseapi-iid_ppv_args) macro.

## Requirements  
  
**Header:** d3d12_x.h

**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
[D3D12CreateDevice](./d3d12createdevice.md)


