---
author: sdgmiller
title: "CreateDescriptorHeap"
description: "Creates a descriptor heap object."
kindex: ID3D12Device::CreateDescriptorHeap
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device-createdescriptorheap.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device::CreateDescriptorHeap


Creates a descriptor heap object.


## Syntax

```cpp
HRESULT CreateDescriptorHeap(
    const D3D12_DESCRIPTOR_HEAP_DESC  pDescriptorHeapDesc,
    const IID & riid,
    void  ppvHeap
)
```

### Parameters
*pDescriptorHeapDesc [in]*  
Type: const D3D12_DESCRIPTOR_HEAP_DESC *

A pointer to a [D3D12_DESCRIPTOR_HEAP_DESC](../../../structs/d3d12_descriptor_heap_desc_public.md) structure that describes the heap.


*riid*  
Type: const IID &

The globally unique identifier (<b>GUID</b>) for the descriptor heap interface. See Remarks.
An input parameter.


*ppvHeap [out]*  
Type: void **

A pointer to a memory block that receives a pointer to the descriptor heap.
<i>ppvHeap</i> can be NULL, to enable capability testing.
When <i>ppvHeap</i> is NULL, no object will be created and S_FALSE will be returned when <i>pDescriptorHeapDesc</i> is valid.


### Return value
Type: HRESULT

This method returns <b>E_OUTOFMEMORY</b> if there is insufficient memory to create the descriptor heap object.
See [Direct3D 12 Return Codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues) for other possible return values.


## Remarks

The <b>REFIID</b>, or <b>GUID</b>, of the interface to the descriptor heap can be obtained by using the __uuidof() macro. For example, __uuidof([ID3D12DescriptorHeap](../../id3d12descriptorheap/id3d12descriptorheap_public.md)) will get the <b>GUID</b> of the interface to a descriptor heap.



#### Examples

The [D3D12HelloWorld](https://learn.microsoft.com/windows/desktop/direct3d12/working-samples) sample uses <b>ID3D12Device::CreateDescriptorHeap</b> as follows:


Describe and create a render target view (RTV) descriptor heap.


```cpp
// Create descriptor heaps.
{
// Describe and create a render target view (RTV) descriptor heap.
D3D12_DESCRIPTOR_HEAP_DESC rtvHeapDesc = {};
rtvHeapDesc.NumDescriptors = FrameCount;
rtvHeapDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
rtvHeapDesc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;
ThrowIfFailed(m_device->CreateDescriptorHeap(&rtvHeapDesc, IID_PPV_ARGS(&m_rtvHeap)));

m_rtvDescriptorSize = m_device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
}

// Create frame resources.
{
CD3DX12_CPU_DESCRIPTOR_HANDLE rtvHandle(m_rtvHeap->GetCPUDescriptorHandleForHeapStart());

// Create a RTV for each frame.
for (UINT n = 0; n < FrameCount; n++)
{
ThrowIfFailed(m_swapChain->GetBuffer(n, IID_PPV_ARGS(&m_renderTargets[n])));
m_device->CreateRenderTargetView(m_renderTargets[n].Get(), nullptr, rtvHandle);
rtvHandle.Offset(1, m_rtvDescriptorSize);
}

```


Refer to the [Example Code in the D3D12 Reference](https://learn.microsoft.com/windows/desktop/direct3d12/notes-on-example-code).


<div class="code"></div>

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Device](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)

