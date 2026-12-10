---
author: sdgmiller
title: "ID3D12CommandList"
description: "An interface from which ID3D12GraphicsCommandList inherits from. It represents an ordered set of commands that the GPU executes, while allowing for extension to support other command lists than just those for graphics (such as compute and copy)."
kindex: ID3D12CommandList
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: f44f0efc2871deb1c4c244f1bd5b5b782360f48b
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nn-d3d12-id3d12commandlist.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12CommandList


An interface from which [ID3D12GraphicsCommandList](../../../d3d12_xs/interfaces/ID3D12GraphicsCommandList/id3d12graphicscommandlist_xs.md) inherits. It represents an ordered set of commands that the GPU executes, while allowing for extension to support other command lists than just those for graphics (such as compute and copy).


## Remarks

Use [ID3D12Device::CreateCommandList](../id3d12device/methods/id3d12device_createcommandlist_public.md) to create a command list object.


See also [ID3D12GraphicsCommandList](../../../d3d12_xs/interfaces/ID3D12GraphicsCommandList/id3d12graphicscommandlist_xs.md), which derives from ID3D12CommandList.


A command list corresponds to a set of commands that the graphics processing unit (GPU) executes.  Commands set state, draw, clear, copy, and so on.

Direct3D 12 command lists only support these 2 levels of indirection:


<ul>
<li>A direct command list corresponds to a command buffer that the GPU can execute.
</li>
<li>A bundle can be executed only directly via a direct command list.
</li>
</ul>

#### Examples

The [D3D12nBodyGravity](https://learn.microsoft.com/windows/desktop/direct3d12/working-samples) sample uses <b>ID3D12CommandList</b> as follows:



```cpp
DWORD D3D12nBodyGravity::AsyncComputeThreadProc(int threadIndex)
{
ID3D12CommandQueue* pCommandQueue = m_computeCommandQueue[threadIndex].Get();
ID3D12CommandAllocator* pCommandAllocator = m_computeAllocator[threadIndex].Get();
ID3D12GraphicsCommandList* pCommandList = m_computeCommandList[threadIndex].Get();
ID3D12Fence* pFence = m_threadFences[threadIndex].Get();

while (0 == InterlockedGetValue(&m_terminating))
{
// Run the particle simulation.
Simulate(threadIndex);

// Close and execute the command list.
ThrowIfFailed(pCommandList->Close());
ID3D12CommandList* ppCommandLists[] = { pCommandList };

pCommandQueue->ExecuteCommandLists(1, ppCommandLists);

// Wait for the compute shader to complete the simulation.
UINT64 threadFenceValue = InterlockedIncrement(&m_threadFenceValues[threadIndex]);
ThrowIfFailed(pCommandQueue->Signal(pFence, threadFenceValue));
ThrowIfFailed(pFence->SetEventOnCompletion(threadFenceValue, m_threadFenceEvents[threadIndex]));
WaitForSingleObject(m_threadFenceEvents[threadIndex], INFINITE);

// Wait for the render thread to be done with the SRV so that
// the next frame in the simulation can run.
UINT64 renderContextFenceValue = InterlockedGetValue(&m_renderContextFenceValues[threadIndex]);
if (m_renderContextFence->GetCompletedValue() < renderContextFenceValue)
{
ThrowIfFailed(pCommandQueue->Wait(m_renderContextFence.Get(), renderContextFenceValue));
InterlockedExchange(&m_renderContextFenceValues[threadIndex], 0);
}

// Swap the indices to the SRV and UAV.
m_srvIndex[threadIndex] = 1 - m_srvIndex[threadIndex];

// Prepare for the next frame.
ThrowIfFailed(pCommandAllocator->Reset());
ThrowIfFailed(pCommandList->Reset(pCommandAllocator, m_computeState.Get()));
}

return 0;
}

```


Refer to the [Example Code in the D3D12 Reference](https://learn.microsoft.com/windows/desktop/direct3d12/notes-on-example-code).

<div class="code"></div>

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Interfaces](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-interfaces)



[ID3D12DeviceChild](../id3d12devicechild/id3d12devicechild_public.md)



[ID3D12GraphicsCommandList](../../../d3d12_xs/interfaces/ID3D12GraphicsCommandList/id3d12graphicscommandlist_xs.md)



[Setting descriptor heaps](https://learn.microsoft.com/windows/desktop/direct3d12/setting-descriptor-heaps)
