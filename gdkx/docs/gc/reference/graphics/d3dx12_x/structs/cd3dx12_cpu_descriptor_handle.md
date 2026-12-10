---
author: sdgmiller
title: "CD3DX12_CPU_DESCRIPTOR_HANDLE (Xbox One family)"
description: "A helper structure to enable easy initialization of a D3D12_CPU_DESCRIPTOR_HANDLE structure."
kindex: CD3DX12_CPU_DESCRIPTOR_HANDLE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# CD3DX12_CPU_DESCRIPTOR_HANDLE (Xbox One family)  

A helper structure to enable easy initialization of a [D3D12_CPU_DESCRIPTOR_HANDLE](https://learn.microsoft.com/windows/win32/api/d3d12/ns-d3d12-d3d12_cpu_descriptor_handle) structure.  

## Syntax  
  
```cpp
struct CD3DX12_CPU_DESCRIPTOR_HANDLE : public D3D12_CPU_DESCRIPTOR_HANDLE {  
}  
```
  
### Members  
  
## Remarks  
  
CD3DX12_CPU_DESCRIPTOR_HANDLE is defined as follows:  

```cpp
struct CD3DX12_CPU_DESCRIPTOR_HANDLE : public D3D12_CPU_DESCRIPTOR_HANDLE
{
    CD3DX12_CPU_DESCRIPTOR_HANDLE();
    CD3DX12_CPU_DESCRIPTOR_HANDLE(const D3D12_CPU_DESCRIPTOR_HANDLE &o);
    CD3DX12_CPU_DESCRIPTOR_HANDLE(CD3DX12_DEFAULT);
    CD3DX12_CPU_DESCRIPTOR_HANDLE(_In_ const D3D12_CPU_DESCRIPTOR_HANDLE &other, INT offsetScaledByIncrementSize);
    CD3DX12_CPU_DESCRIPTOR_HANDLE(_In_ const D3D12_CPU_DESCRIPTOR_HANDLE &other, INT offsetInDescriptors, UINT descriptorIncrementSize);
    CD3DX12_CPU_DESCRIPTOR_HANDLE& Offset(INT offsetInDescriptors, UINT descriptorIncrementSize);
    CD3DX12_CPU_DESCRIPTOR_HANDLE& Offset(INT offsetScaledByIncrementSize);
    bool operator==(_In_ const D3D12_CPU_DESCRIPTOR_HANDLE& other) const;
    bool operator!=(_In_ const D3D12_CPU_DESCRIPTOR_HANDLE& other) const;
    CD3DX12_CPU_DESCRIPTOR_HANDLE &operator=(const D3D12_CPU_DESCRIPTOR_HANDLE &other);
    void InitOffsetted(_In_ const D3D12_CPU_DESCRIPTOR_HANDLE &base, INT offsetScaledByIncrementSize);
    void InitOffsetted(_In_ const D3D12_CPU_DESCRIPTOR_HANDLE &base, INT offsetInDescriptors, UINT descriptorIncrementSize);
    static void InitOffsetted(_Out_ D3D12_CPU_DESCRIPTOR_HANDLE &handle, _In_ const D3D12_CPU_DESCRIPTOR_HANDLE &base, INT offsetScaledByIncrementSize);
    static void InitOffsetted(_Out_ D3D12_CPU_DESCRIPTOR_HANDLE &handle, _In_ const D3D12_CPU_DESCRIPTOR_HANDLE &base, INT offsetInDescriptors, UINT descriptorIncrementSize);
    void* GetWritePointerX() const;
    const void* GetCachedReadPointerX() const;
};

```
  
## Requirements  
  
**Header:** d3dx12_x.h  
**Supported Platforms**: Xbox One family  
  
## See also  
[d3dx12_x](../gc\reference\graphics\d3dx12_x/d3dx12_x_members.md)  

  
  

