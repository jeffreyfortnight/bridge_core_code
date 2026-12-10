---
author: edigonzales
ms.author: elomdumenyo
title: "XGameStreaming (API contents)"
description: "Game streaming APIs."
kindex: xgamestreaming, API contents
ms.topic: article
edited: 6/15/2026
applies-to: pc-gdk
ms.date: '6/15/2026'
permissioned-type: public
---

# XGameStreaming  

## Initialization

APIs needed to initialize the game streaming capabilities.

| Function | Description |
| :--- | :--- |
| [XGameStreamingInitialize](../reference\system\xgamestreaming\functions/xgamestreaminginitialize.md) | Initalizes the Game Streaming APIs. |
| [XGameStreamingUninitialize](../reference\system\xgamestreaming\functions/xgamestreaminguninitialize.md) | Uninitializes the Game Streaming APIs. |



<a id="ClientProperties"></a>  

## Client Properties

APIs to get properties of the streaming devices or their game stream

### Functions

| Function | Description |
| :--- | :--- |
| [XGameStreamingClientPropertiesChangedCallback](../reference\system\xgamestreaming\functions/xgamestreamingclientpropertieschangedcallback.md) | Notification when a streaming device's properties have changed. |
| [XGameStreamingGetClientIPAddress](../reference\system\xgamestreaming\functions/xgamestreaminggetclientipaddress.md) | **Deprecated.** Gets the IP address of the streaming client. Use XSTS token claims instead.  |
| [XGameStreamingGetDisplayDetails](../reference\system\xgamestreaming\functions/xgamestreaminggetdisplaydetails.md) | Gets the display details of the streaming client. |
| [XGameStreamingGetSessionId](../reference\system\xgamestreaming\functions/xgamestreaminggetsessionid.md) | Gets the session id of the streaming client. |
| [XGameStreamingGetStreamPhysicalDimensions](../reference\system\xgamestreaming\functions/xgamestreaminggetstreamphysicaldimensions.md) | Gets the physical size of the video stream as it is currently being rendered on the streaming client.  |
| [XGameStreamingGetTouchBundleVersion](../reference\system\xgamestreaming\functions/xgamestreaminggettouchbundleversionnamesize.md) | Gets the version of the touch adaptation bundle that is currently being utilized on the specified device.    |
| [XGameStreamingGetTouchBundleVersionNameSize](../reference\system\xgamestreaming\functions/xgamestreaminggettouchbundleversionnamesize.md) | Gets the size of the version name specified in the touch adaptation bundle on the specfied device.  |
| [XGameStreamingIsTouchInputEnabled](../reference\system\xgamestreaming\functions/xgamestreamingistouchinputenabled.md) | Check if a client will send touch inputs to the game. |
| [XGameStreamingRegisterClientPropertiesChanged](../reference\system\xgamestreaming\functions/xgamestreamingregisterclientpropertieschanged.md) | Registers a callback to be invoked when any of the streaming client device's properties change. |
| [XGameStreamingUnregisterClientPropertiesChanged](../reference\system\xgamestreaming\functions/xgamestreamingunregisterclientpropertieschanged.md) | Unregisters a previously registered XGameStreamingClientPropertiesChangedCallback. |

### Enumerations

| Enumeration | Description |
| :--- | :--- |
| [XGameStreamingClientProperty](../reference\system\xgamestreaming\enums/xgamestreamingclientproperty.md) | Properties that can be queried for about the client streaming device. |
| [XGameStreamingVideoFlags](../reference\system\xgamestreaming\enums/xgamestreamingvideoflags.md) | Available video features that may be supported by the client streaming device. |

### Structures

| Structures | Description |
| :--- | :--- |
| [XGameStreamingDisplayDetails](../reference\system\xgamestreaming\structs/xgamestreamingdisplaydetails.md) | Details about the display of the streaming client device. |

<a id="ConnectionState"></a>

## Connection State

APIs needed to manage the connection state of streaming client devices.

### Functions

| Function | Description |
| :--- | :--- |
| [XGameStreamingConnectionStateChangedCallback](../reference\system\xgamestreaming\enums/xgamestreamingconnectionstate.md) | A callback function to be invoked whenever the state of a connected streaming client changes. |
| [XGameStreamingGetClientCount](../reference\system\xgamestreaming\functions/xgamestreaminggetclientcount.md) | Number of streaming devices currently connected. |
| [XGameStreamingGetClients](../reference\system\xgamestreaming\functions/xgamestreaminggetclients.md) | Gets the identifiers of each currently connected client. |
| [XGameStreamingGetConnectionState](../reference\system\xgamestreaming\functions/xgamestreaminggetconnectionstate.md) | Gets the current connection state for specified device. |
| [XGameStreamingIsStreaming](../reference\system\xgamestreaming\functions/xgamestreamingisstreaming.md) | Determine if the game is currently being streamed. |
| [XGameStreamingRegisterConnectionStateChanged](../reference\system\xgamestreaming\functions/xgamestreamingregisterconnectionstatechanged.md) | Registers a callback to be invoked when a streaming client device's connection state changes. |
| [XGameStreamingUnregisterConnectionStateChanged](../reference\system\xgamestreaming\functions/xgamestreamingunregisterconnectionstatechanged.md) | Unregisters a previously registered XGameStreamingConnectionStateChangedCallback. |

### Enumerations

| Enumeration | Description |
| :--- | :--- |
| [XGameStreamingConnectionState](../reference\system\xgamestreaming\enums/xgamestreamingconnectionstate.md) | Connection states for a streaming client device. |

<a id="Latency"></a>

## Latency  

APIs for adapting gameplay for streaming latency.

### Functions

| Function | Description|
| :--- | :--- |
| [XGameStreamingGetStreamAddedLatency](../reference\system\xgamestreaming\functions/xgamestreaminggetstreamaddedlatency.md) | Gets the recent average of the streaming related latency. |
| [XGameStreamingGetLastFrameDisplayed](../reference\system\xgamestreaming\functions/xgamestreaminggetlastframedisplayed.md) | **Deprecated.** Gets the frame pipeline token for the frame that was most recently displayed on the streaming client's screen. |
| [XGameStreamingGetAssociatedFrame](../reference\system\xgamestreaming\functions/xgamestreaminggetassociatedframe.md) | **Deprecated.** Gets the frame pipeline token from a specific input reading. |


## Server Location  

APIs to access the location that the game is being streamed from.

### Functions

| Function | Description|
| :--- | :--- |
| [XGameStreamingGetServerLocationName](../reference\system\xgamestreaming\functions/xgamestreaminggetserverlocationnamesize.md) | Gets the streaming server's data center location. |
| [XGameStreamingGetServerLocationNameSize](../reference\system\xgamestreaming\functions/xgamestreaminggetserverlocationnamesize.md) | Gets the size of the name of the location of the streaming server's data center |

<a id="TouchAdaptation"></a>

## Touch Adaptation  

APIs to manage the touch controller layouts that will be exposed to appropriate streaming clients.

### Functions

| Function | Description|
| :--- | :--- |
| [XGameStreamingGetGamepadPhysicality](../reference\system\xgamestreaming\functions/xgamestreaminggetgamepadphysicality.md) | Gets the input physicality mapping from a specific gamepad reading.   |
| [XGameStreamingHideTouchControls](../reference\system\xgamestreaming\functions/xgamestreaminghidetouchcontrolsonclient.md) | Request that all connected streaming client devices hide the touch layout if they are visible. |
| [XGameStreamingHideTouchControlsOnClient](../reference\system\xgamestreaming\functions/xgamestreaminghidetouchcontrolsonclient.md) | Request that a specified streaming client device hide the touch layout if it is visible. |
| [XGameStreamingShowTouchControlLayout](../reference\system\xgamestreaming\functions/xgamestreamingshowtouchcontrollayoutonclient.md) | Request that all connected streaming client devices show a specified touch layout. |
| [XGameStreamingShowTouchControlLayoutOnClient](../reference\system\xgamestreaming\functions/xgamestreamingshowtouchcontrollayoutonclient.md) | Request a specified connected streaming client device to show a specified touch layout. |
| [XGameStreamingShowTouchControlsWithStateUpdate](../reference\system\xgamestreaming\functions/xgamestreamingshowtouchcontrolswithstateupdate.md) | Request that all connected streaming client devices update their touch control state and then show a specified touch layout. |
| [XGameStreamingShowTouchControlsWithStateUpdateOnClient](../reference\system\xgamestreaming\functions/xgamestreamingshowtouchcontrolswithstateupdate.md) | Request that a specified streaming client device update their touch control state and then show a specified touch layout. |
| [XGameStreamingUpdateTouchControlsState](../reference\system\xgamestreaming\functions/xgamestreamingupdatetouchcontrolsstateonclient.md) | Update touch controls state on all connected streaming client devices. |
| [XGameStreamingUpdateTouchControlsStateOnClient](../reference\system\xgamestreaming\functions/xgamestreamingupdatetouchcontrolsstateonclient.md) | Update touch controls state on a specified streaming client device. |

### Enumerations

| Enumeration | Description |
| :--- | :--- |
| [XGameStreamingGamepadPhysicality](../reference\system\xgamestreaming\enums/xgamestreaminggamepadphysicality.md) | Physicality mapping for all the buttons, sticks, and triggers on a standard Xbox Wireless Controller.  For any given button/stick/trigger, physicality can be unknown, physical, virtual, or both. |
| [XGameStreamingTouchControlsStateOperationKind](../reference\system\xgamestreaming\structs/xgamestreamingtouchcontrolsstateoperation.md)   | Operations that can be taken when updating touch control layout state. |
| [XGameStreamingTouchControlsStateValueKind](../reference\system\xgamestreaming\enums/xgamestreamingtouchcontrolsstatevaluekind.md) | Specifies the type of the state that is associated with the touch layouts. |

### Structures

| Structures | Description |
| :--- | :--- |
| [XGameStreamingTouchControlsStateOperation](../reference\system\xgamestreaming\structs/xgamestreamingtouchcontrolsstateoperation.md) | Specifies the operation, path to the specific variable and value to be applied. |
| [XGameStreamingTouchControlsStateValue](../reference\system\xgamestreaming\enums/xgamestreamingtouchcontrolsstatevaluekind.md) | Provides the type and value of a specific element of touch control state. |

## Resolution

APIs to manage the stream's resolution.

### Functions

| Function | Description|
| :--- | :--- |
| [XGameStreamingSetResolution](../reference\system\xgamestreaming\functions/xgamestreamingsetresolution.md) | Sets the resolution of the video stream.   |

## Error Codes

The following error codes may be returned by XGameStreaming APIs. For a complete list, see [Error codes](../reference/errorcodes.md).

| Code | Value | Description |
| --- | --- | --- |
| E_GAMESTREAMING_NOT_INITIALIZED | 0x89245400 | The XGameStreaming runtime is not initialized. Call [XGameStreamingInitialize](../reference\system\xgamestreaming\functions/xgamestreaminginitialize.md) before calling other APIs. |
| E_GAMESTREAMING_CLIENT_NOT_CONNECTED | 0x89245401 | The specified client is not connected. |
| E_GAMESTREAMING_NO_DATA | 0x89245402 | The requested data is not available. The data might be available later. |
| E_GAMESTREAMING_NO_DATACENTER | 0x89245403 | The current machine is not running in a datacenter. |
| E_GAMESTREAMING_NOT_STREAMING_CONTROLLER | 0x89245404 | The current reading did not come from a streaming controller. |

## Conceptual documentation

- [Cloud Aware API calls](../../../features/common/game-streaming/game-streaming-am-i-streaming.md)
- [Getting started with touch](../../../features/common/game-streaming/game-streaming-getting-started-with-touch.md)
- [Game streaming latency compensation deep dive](../../../features/common/game-streaming/game-streaming-latency-compensation-deep-dive.md)
- [Game streaming latency compensation overview](../features\common\game-streaming/game-streaming-latency-compensation-overview.md)
- [Game streaming latency measurement](../../../features/common/game-streaming/game-streaming-latency-measurement.md)

## See also
[System API reference](../reference\system/gc-reference-system-toc.md)




