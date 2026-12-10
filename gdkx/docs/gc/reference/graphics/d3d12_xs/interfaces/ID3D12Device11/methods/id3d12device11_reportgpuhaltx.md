---
author: deepabh
title: "ReportGpuHaltX (Xbox Series consoles)"
description: "Reports a halt during GPU execution."
kindex:
- ID3D12Device11::ReportGpuHaltX
- ReportGpuHaltX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: 02/07/2023
permissioned-type: secret
---

# ReportGpuHaltX (Xbox Series consoles)  

Reports a halt during GPU execution. A halt can be because of a GPU hang, shader exception or on-demand live debugging.

A halt can be fatal e.g. when the GPU hangs or it can be just a pause e.g. in the on-demand debugging and shader exception scenarios. The title needs to be terminated or can continue accordingly. This API lets developers specify what type of GPU debugging they want to do and whether the title should continue or terminate after a halt.


## Syntax  
  
```cpp
void ReportGpuHaltX(  
         D3D12XBOX_REPORT_GPU_HALT_FLAGS Flags  
)  
```  
  
### Parameters  
  
*Flags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_REPORT_GPU_HALT_FLAGS](../../../enums/d3d12xbox_report_gpu_halt_flags.md)  
  
The options used to report the GPU halt, as a bitwise-OR combination of **D3D12XBOX_REPORT_GPU_HALT_FLAGS** enumeration constants.  
  
### Return value

Type: void

<a id="GpuFullStop"></a>

## Remarks

The title should check for GPU heartbeat and report a GPU halt to the graphics driver. Here is the sample code showing how it can be done:

```cpp
void GpuFullStop(ID3D12Device* device, ID3D12CommandQueue* commandQueue)
{
    Microsoft::WRL::ComPtr<ID3D12Fence> fence = nullptr;
    DX::ThrowIfFailed(device->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_GRAPHICS_PPV_ARGS(fence.ReleaseAndGetAddressOf())));

    commandQueue->Signal(fence.Get(), 1);

    auto originalTime = GetTickCount();
    while (0 == fence->GetCompletedValue())
    {
        auto currentTime = GetTickCount();
        auto waitTime = 5000U; // 5 seconds
        if (currentTime > originalTime + waitTime)
        {
            D3D12XBOX_REPORT_GPU_HALT_FLAGS flags = D3D12XBOX_REPORT_GPU_HALT_FLAG_NO_TERMINATION;

            if (m_terminateTitle)
            {
                flags = D3D12XBOX_REPORT_GPU_HALT_FLAG_ALL;
            }

            if (m_noDebugBreak)
            {
                flags |= D3D12XBOX_REPORT_GPU_HALT_FLAG_NO_BREAK;
            }

            if (!m_liveDebug)
            {
                flags |= D3D12XBOX_REPORT_GPU_HALT_FLAG_NO_LIVE_DEBUG;
            }

            if (!m_generateHixDump)
            {
                flags |= D3D12XBOX_REPORT_GPU_HALT_FLAG_NO_DUMP;
            }

            ID3D12Device11* device11 = nullptr;
            DX::ThrowIfFailed(device->QueryInterface(IID_GRAPHICS_PPV_ARGS(&device11)));

            device11->ReportGpuHaltX(flags);
        }
        else
        {
            auto sleepTime = 10U; // 10 ms
            Sleep(sleepTime);
        }
    }
}
```

  
## Requirements  
  
**Header:** d3d12_xs.h
  
**Library:** d3d12_xs.lib
  
**Supported platforms:** Xbox Series consoles
  
## See also

[ID3D12Device11](./id3d12device11_rehydrateraytracingaccelerationstructurex.md)

[EnableLiveDebuggingX](./id3d12device11_enablelivedebuggingx.md)

[SetHangCallbacksX](../gc\reference\graphics\d3d12_x\interfaces\id3d12device\methods/id3d12device_sethangcallbacksx.md) 

[Live Shader Debugging for Xbox Hang Investigation](https://learn.microsoft.com/gaming/gdk/_content/gc/tools-console/xbox-tools-and-apis/hix/live-debugging)

[Live Debugging on Shader Exceptions in PIX](https://learn.microsoft.com/gaming/gdk/_content/gc/tools-console/xbox-tools-and-apis/pix/pix-shader-exceptions-live-debugging)

[On-demand Live Debugging in PIX](https://learn.microsoft.com/gaming/gdk/_content/gc/tools-console/xbox-tools-and-apis/pix/pix-on-demand-live-debugging)


