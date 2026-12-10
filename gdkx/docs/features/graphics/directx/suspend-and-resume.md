---
author: sdgmiller
title: "Direct3D support for suspend and resume"
description: "Describes the process of suspending and resuming the Direct3D graphics rendering of a Game OS title."
kindex: Direct3D support for Suspend and Resume
ms.author: mattbron
ms.topic: article
edited: 06/21/2019
ms.date: '08/01/2022'
permissioned-type: private
---


# Direct3D support for suspend and resume
This topic describes the process of suspending and resuming the Direct3D graphics rendering of a Game OS title.   
   *  [Suspend and resume events](#ID4EN)  
   *  [Frame scheduling and statistics implications](#ID4FrameSchedulingResume)  
   *  [Call pattern](#ID4EEC)  
   *  [Testing](#ID4EBF)  


<a id="ID4EN"></a>



## Suspend and resume events  


On Xbox One, Game OS apps can be suspended and resumed by process lifetime management (PLM). In the suspended state, the app's memory is left intact, but the app has no CPU or GPU resources. It's one of the Xbox Requirements (XRs) for Xbox One that Game OS apps implement suspend and resume.   


If an app receives the **Suspending** event, the app must call **SuspendX**. Otherwise, the app will be terminated. Both the **SuspendX** and **ResumeX** calls must operate on the title's render thread to ensure that GPU state is saved off correctly by the **SuspendX** call.   


When the title is suspended, it can't render anything until the GPU is resumed. Calling any Direct3D APIs in between Direct3D **SuspendX** and **ResumeX** calls, such as calling the **ID3D12GraphicsCommandList::DrawInstanced** or **ID3D12CommandQueue::ExecuteCommandLists** methods, throws an exception.   


The following are the suspend and resume methods for Direct3D on Xbox One.   

   *  [ID3D12CommandQueue::SuspendX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_suspendx)  
   *  [ID3D12CommandQueue::ResumeX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_resumex)  

These methods should be invoked on the graphics command queue, because they are unsupported by compute and copy queues.


<a id="ID4FrameSchedulingResume"></a>



## Frame scheduling and statistics implications  


Suspension of the app introduces a nondeterministic disruption into its established frame scheduling. Given the unpredictable nature of when a suspend event may occur, it's not possible for the system to safely restore the established schedule and its temporal state after the subsequent resume event. To provide robust and predictable behavior, the app's frame schedule is cleared by the system during the processing of the **SuspendX** call. The presentation queue is flushed to the display, and any frames begun by **WaitFrameEventX** but not yet sent to the display through **PresentX** are discarded.  

Consequently, after returning from the **ResumeX** call, it's required that the app reestablish its desired frame schedule through calls to **ID3D12Device::SetFrameIntervalX** and **ID3D12Device::ScheduleFrameEventX** before proceeding to wait on its next frame origin. The app should assume an empty frame pipeline after it has been resumed.

> [!NOTE]
> It might be common for an app to receive a suspend event while waiting for a frame origin (or other frame event) to be signaled during a call to **ID3D12Device::WaitFrameEventX**. If a different app thread is responsible for calling **SuspendX** on the graphics command queue than the one used to wait on frame events, the **ID3D12Device::WaitFrameEventX** call (though initiated before the **SuspendX** call is made) may fail with D3DERR_DEVICEREMOVED.    
>    


Frame statistics don't persist across suspend/resume boundaries. Any frame tokens that originate before a suspend will be considered not valid after the resume, and **ID3D12Device::GetFrameStatisticsX** calls referencing them to obtain associated statistics information will fail.



<a id="ID4EEC"></a>


## Call pattern  


Game OS apps receive notifications through registered callbacks. There's only a suspend and a resume event, and there's no longer an explicit activation phase. A simple implementation approach is to handle suspend and resume by posting a WM_USER message.

```cpp
#include <appnotify.h>

PAPPSTATE_REGISTRATION hPLM = {};
HANDLE plmSuspendComplete = nullptr;
HANDLE plmSignalResume = nullptr;

// Create a window.

plmSuspendComplete = CreateEventEx(nullptr, nullptr, 0, EVENT_MODIFY_STATE | SYNCHRONIZE);
plmSignalResume = CreateEventEx(nullptr, nullptr, 0, EVENT_MODIFY_STATE | SYNCHRONIZE);
if (!plmSuspendComplete || !plmSignalResume)
    return 1;

if (RegisterAppStateChangeNotification([](BOOLEAN quiesced, PVOID context)
{
    if (quiesced)
    {
        ResetEvent(plmSuspendComplete);
        ResetEvent(plmSignalResume);

        // To ensure we use the main UI thread to process the notification, we self-post a message.
        PostMessage(reinterpret_cast<HWND>(context), WM_USER, 0, 0);

        // To defer suspension, we must wait to exit this callback.
        (void)WaitForSingleObject(plmSuspendComplete, INFINITE);
    }
    else
    {
        SetEvent(plmSignalResume);
    }
}, hwnd, &hPLM))
    return 1;

// Message loop

UnregisterAppStateChangeNotification(hPLM);

CloseHandle(plmSuspendComplete);
CloseHandle(plmSignalResume);
```


If the message pump is executed on a render thread with exclusive access to the graphics command queue, this enables a direct call to Direct3D **SuspendX** and **ResumeX** from within the WM_USER message handler. Any separate threads that issue work to asynchronous compute or copy command queues must be directed to cease queue operations before the call to **SuspendX**.  

```cpp
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
...
    switch (message)
    {
    case WM_USER:
        // Notify any threads using other command queues to halt operations and wait for acknowledgement.

        // Call SuspendX(0) on the graphics command queue, and cease all GPU submissions. This API is asynchronous so
        // that the game can continue doing work below.
        pGraphicsQueue->SuspendX(0);

        // Complete deferral.
        SetEvent(plmSuspendComplete);

        (void)WaitForSingleObject(plmSignalResume, INFINITE);

        // Before picking up rendering again, call ResumeX on the graphics command queue.
        pGraphicsQueue->ResumeX();

        // Notify any threads using other command queues that it's safe to resume operations.

        // Register again for frame events via SetFrameIntervalX and ScheduleFrameEventX.
        break;
    }
```

If the message pump is executed on a different thread than one or more of those with graphics command queue access, it must direct the render thread to make the **SuspendX** call and discontinue queue usage (and similarly handle the **ResumeX** and associated operations).

When the **SuspendX** call is made, the Direct3D runtime saves the state of the context registers, CE RAM, ESRAM, global data store (GDS), index buffers, some GPU registers (not all the GPU registers are readable), and CP internal memory. This state is restored on the **ResumeX** call.   


The PLM system defines four states that an app can be in: **Unconstrained**, **Constrained**, **Suspended**, and **Terminated**.   


For more information, see [Process lifetime management (Developer Education Materials, All NDA Whitepapers)](https://aka.ms/xgddl).  


<a id="ID4EBF"></a>



## Testing  


To enable realistic testing of suspend and resume, there are options for the remote command [Application Management (xbapp.exe)](../../../tools/tools-console/commandlinetools/xbapp.md). See the section on **xbapp suspend** in that topic, and note the sample batch file.   

<a id="ID4EOF"></a>
