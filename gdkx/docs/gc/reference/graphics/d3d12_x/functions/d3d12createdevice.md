---
author: sdgmiller
title: "D3D12CreateDevice (Xbox One family)"
description: "Creates a device that represents the display adapter."
kindex: D3D12CreateDevice
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12CreateDevice (Xbox One family)  

Creates a device that represents the display adapter.  

## Syntax  
  
```cpp
HRESULT D3D12CreateDevice(  
         IGraphicsUnknown* pAdapter,  
         D3D_FEATURE_LEVEL MinimumFeatureLevel,  
         REFIID riid,  
         void** ppDevice  
)  
```  
  
### Parameters  
  
*pAdapter* &nbsp;&nbsp;\_In\_opt\_  
Type: IGraphicsUnknown*  

A pointer to the video adapter to use when a creating a [device](https://learn.microsoft.com/windows/win32/direct3d11/overviews-direct3d-11-devices-intro). To use the default adapter, set to **NULL** .  

*MinimumFeatureLevel* &nbsp;&nbsp;  
Type: D3D_FEATURE_LEVEL  

The minimum feature level required to create a device successfully.  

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

## Remarks

Before allocating graphics memory, the title must initialize the graphics memory system in the kernel.  **D3D12CreateDevice** allows you to create a Direct3D 12 device and allocate the necessary memory. If the title must allocate or reserve graphics memory before the Direct3D 12 device is created, you can use **D3DConfigureVirtualMemory** to initialize the graphics memory system. Creating a Direct3D 12 device is equivalent to calling **D3DConfigureVirtualMemory** with default parameters. To obtain the objects to pass to *riid* and *ppDevice*, use the [IID_PPV_ARGS](https://learn.microsoft.com/windows/win32/api/combaseapi/nf-combaseapi-iid_ppv_args) macro.

## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
[D3D_FEATURE_LEVEL](https://learn.microsoft.com/windows/win32/api/d3dcommon/ne-d3dcommon-d3d_feature_level)  
[D3D12XboxCreateDevice](./d3d12xboxcreatedevice.md)  
[Graphics memory overview for Microsoft Game Development Kit](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/graphics-memory-overview)


