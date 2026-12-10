---
author: sdgmiller
title: "GetDevice (Xbox Series consoles)"
description: "Retrieves the device."
kindex: IDXGIDeviceSubObject::GetDevice
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIDeviceSubObject::GetDevice (Xbox Series consoles)  
  
Retrieves the device.  
  
## Syntax  
  
```cpp
HRESULT GetDevice(  
         REFIID riid,  
         void** ppDevice  
)  
```  
  
### Parameters  
  
*riid* &nbsp;&nbsp;\_In\_  
Type: REFIID  
  
The reference ID for the device.  
  
*ppDevice* &nbsp;&nbsp;\_Out\_  
Type: void\*\*  
  
The address of a pointer to the device.  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIDeviceSubObject](./idxgidevicesubobject_getdevice.md)

  
  

