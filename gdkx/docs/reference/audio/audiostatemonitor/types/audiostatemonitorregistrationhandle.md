---
author: M-Stahl
title: "AudioStateMonitorRegistrationHandle"
description: "A 64-bit integer that identifies a callback registered with IAudioStateMonitor RegisterCallback."
kindex: AudioStateMonitorRegistrationHandle
ms.topic: reference
edited: 06/25/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: private
---

# AudioStateMonitorRegistrationHandle

A 64-bit integer that identifies a callback registered with [IAudioStateMonitor::RegisterCallback](../interfaces/iaudiostatemonitor-registercallback.md). 


## Syntax

```cpp
typedef __int64 AudioStateMonitorRegistrationHandle;
```

## Remarks  

Pass this value into [IAudioStateMonitor::UnregisterCallback](../interfaces/iaudiostatemonitor-unregistercallback.md) to unregister the callback function.

## Requirements

**Header:** Audiostatemonitorapi.h  
  
**Supported platforms:** Windows, Xbox One family consoles and Xbox Series consoles  
  
## See also  

[About WASAPI](/windows/desktop/CoreAudio/wasapi)  
[IAudioStateMonitor::RegisterCallback](../interfaces/iaudiostatemonitor-registercallback.md)  
[IAudioStateMonitor::UnregisterCallback](../interfaces/iaudiostatemonitor-unregistercallback.md)  
