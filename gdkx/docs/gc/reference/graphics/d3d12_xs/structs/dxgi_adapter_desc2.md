---
author: sdgmiller
title: "DXGI_ADAPTER_DESC2 (Xbox Series consoles)"
description: "Describes an adapter (or video card) using DXGI 1.2."
kindex: DXGI_ADAPTER_DESC2
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# DXGI_ADAPTER_DESC2 (Xbox Series consoles)  

Describes an adapter (or video card).    

## Syntax  
  
```cpp
typedef struct DXGI_ADAPTER_DESC2 {  
    WCHAR Description[128];  
    UINT VendorId;  
    UINT DeviceId;  
    UINT SubSysId;  
    UINT Revision;  
    SIZE_T DedicatedVideoMemory;  
    SIZE_T DedicatedSystemMemory;  
    SIZE_T SharedSystemMemory;  
    LUID AdapterLuid;  
    UINT Flags;  
    DXGI_GRAPHICS_PREEMPTION_GRANULARITY GraphicsPreemptionGranularity;  
    DXGI_COMPUTE_PREEMPTION_GRANULARITY ComputePreemptionGranularity;  
} DXGI_ADAPTER_DESC2  
```
  
### Members  
  
*Description*  
Type: WCHAR[128]  
  
A string that contains the adapter description. On feature level 9 graphics hardware, GetDesc2 returns "Software Adapter" for the description string.  
  
*VendorId*  
Type: UINT  
  
The PCI ID of the hardware vendor. On feature level 9 graphics hardware, GetDesc2 returns zeros for the PCI ID of the hardware vendor.  
  
*DeviceId*  
Type: UINT  
  
The PCI ID of the hardware device. On feature level 9 graphics hardware, GetDesc2 returns zeros for the PCI ID of the hardware device.  
  
*SubSysId*  
Type: UINT  
  
The PCI ID of the sub system. On feature level 9 graphics hardware, GetDesc2 returns zeros for the PCI ID of the sub system.  
  
*Revision*  
Type: UINT  
  
The PCI ID of the revision number of the adapter. On feature level 9 graphics hardware, GetDesc1 returns zeros for the PCI ID of the revision number of the adapter.  
  
*DedicatedVideoMemory*  
Type: SIZE_T  
  
The number of bytes of dedicated video memory that are not shared with the CPU.  
  
*DedicatedSystemMemory*  
Type: SIZE_T  
  
The number of bytes of dedicated system memory that are not shared with the CPU. This memory is allocated from available system memory at boot time.  
  
*SharedSystemMemory*  
Type: SIZE_T  
  
The number of bytes of shared system memory. This is the maximum value of system memory that may be consumed by the adapter during operation. Any incidental memory consumed by the driver as it manages and uses video memory is additional.  
  
*AdapterLuid*  
Type: LUID  
  
A unique value that identifies the adapter. See [LUID](https://learn.microsoft.com/previous-versions/windows/hardware/drivers/ff549708(v=vs.85)) for a definition of the structure. LUID is defined in dxgi.h.  
  
*Flags*  
Type: UINT  
  
A value of the DXGI_ADAPTER_FLAG enumerated type that describes the adapter type. The DXGI_ADAPTER_FLAG_REMOTE flag is reserved.  
  
*GraphicsPreemptionGranularity*  
Type: DXGI_GRAPHICS_PREEMPTION_GRANULARITY  
  
A value of the `DXGI_GRAPHICS_PREEMPTION_GRANULARITY` enumerated type that describes the granularity level at which the GPU can be preempted from performing its current graphics rendering task.  
  
*ComputePreemptionGranularity*  
Type: DXGI_COMPUTE_PREEMPTION_GRANULARITY  
  
A value of the `DXGI_COMPUTE_PREEMPTION_GRANULARITY` enumerated type that describes the granularity level at which the GPU can be preempted from performing its current compute task.  
  
## Remarks  
  
The DXGI_ADAPTER_DESC2 structure provides a DXGI 1.2 description of an adapter. This structure is initialized by using the [IDXGIAdapter2::GetDesc2](../interfaces/IDXGIAdapter2/methods/idxgiadapter2_getdesc2.md) method.  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

