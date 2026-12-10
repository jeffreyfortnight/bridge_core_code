---
author: sdgmiller
title: "SuspendX (Xbox One family)"
description: "Suspends for connected standby."
kindex: ID3D12CommandQueue::SuspendX
ms.author: mattbron
ms.topic: reference
edited: 07/30/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12CommandQueue::SuspendX (Xbox One family)  

Suspends for connected standby.  

## Syntax  

```cpp
HRESULT SuspendX(  
         UINT Flags  
)  
```  

### Parameters  

*Flags* &nbsp;&nbsp;\_In\_  
Type: UINT  

Flags for controlling the suspending. Must be 0. Intended to control whether ESRAM is saved, in a future release.  

### Return value

Type: HRESULT

One of the [Direct3D 12 return codes](https://msdn.microsoft.com/library/windows/desktop/dn706075(v=vs.85).aspx).  

## Remarks  

All API calls between [SuspendX](../gc\reference\graphics\d3d12_x\interfaces\id3d12commandqueue/id3d12commandqueue.md) and **ResumeX**, on any context other than for **Resume**, are prohibited.  

**SuspendX** and **ResumeX** must be called from the title's render thread, to save the GPU state in a known-good state. Calling **SuspendX** suspends the GPU and saves the GPU state, which can be loaded back later, in the **ID3D12CommandQueue::ResumeX** event handler.  

When the title is suspended, it can't render anything until the GPU is resumed. Calling any Direct3D APIs in between Direct3D **SuspendX** and **ResumeX** calls will cause an exception to be thrown.  

In the **Suspended** state, the title's memory is left intact but the app has no CPU or GPU resources. **SuspendX** and **ResumeX** are for exclusive titles, which omit the prolog and epilog to gain performance.  

Shared titles don't need explicit support calls for **SuspendX** and **ResumeX**, because GPU state will be implicitly saved between GPU kickoffs by using the prolog and epilog, which are present only for shared apps.  

For information about the PLM states, see [Xbox Game Life Cycle](https://learn.microsoft.com/gaming/gdk/_content/gc/system/overviews/xbox-game-life-cycle).

For more information, see [Direct3D support for Suspend and Resume](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/directx/suspend-and-resume).


## Requirements  

**Header:** d3d12_x.h

**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12CommandQueue](./id3d12commandqueue_beginevent_public.md)


