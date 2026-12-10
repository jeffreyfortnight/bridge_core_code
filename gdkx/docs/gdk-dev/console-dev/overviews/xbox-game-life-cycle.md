---
author: M-Stahl
title: "Xbox Game Life Cycle"
description: "Provides details about the states, transitions, and handling of game life-cycle events, and the tools that are available to debug them."
kindex:
- Xbox Game Life Cycle
- PLM
- time-outs
- game life cycle
- life cycle
- Xbox services, Xbox Game Life Cycle
- Xbox services, PLM
- Xbox services, time-outs
ms.topic: article
edited: 02/19/2021
ms.date: '08/01/2022'
permissioned-type: private
---

# Xbox Game Life Cycle

This topic introduces the concepts and events that make up the game
life cycle. It demonstrates how to implement game state and state-
change events in your game to provide a fluid experience for users.
It also shows you how to pass the certification requirements, and it
introduces the tools and features available to you for debugging these
events.

Microsoft Game Development Kit (GDK) games have various resource states that they transition
between throughout their lifetime. Switching between these states
enables the Xbox console to provide the responsive multitasking experience
that users expect. It also ensures that games get the most
resources possible from the console when users play the
game. To accomplish this, however, there are a few events and interactions
that Microsoft Game Development Kit (GDK) games must be prepared to handle.

<br>

[Introduction](#introduction)

[Game life-cycle states](#game-life-cycle-states)

[Life-cycle state transitions](#life-cycle-state-transitions)

[Life-cycle event callbacks](#life-cycle-event-callbacks)

[Responding to Suspend and Resume](#responding-to-suspend-and-resume)

[Responding to Constrain and Unconstrain](#responding-to-constrain-and-unconstrain)

[Launching](#launching)

[Events related to life cycle](#events-related-to-life-cycle)

[Working with GDK time-outs](#timeouts)

[Quick Resume](#quick-resume)

[Debugging tools and features](#debugging-tools-and-features)

[Appendix](#appendix)

<br>

## Introduction <a name="introduction"></a>

Game life-cycle states and events make it possible for users to switch between games,
the Xbox shell, and other apps quickly and efficiently. This process
requires some action by games and apps so that they can handle
the transitions between life-cycle states. If handled well, the work provides a smooth,
seamless experience for users when they switch to and from your game. This
topic explains the various aspects of managing your
game's life cycle and describes the tools that are available to support those aspects.
If you're familiar with process lifetime management
(PLM) from Xbox One Software Development Kit or Universal Windows Platform (UWP)
applications, this information will be familiar.
Note that there are some key differences and improvements for
GDK applications.

This topic begins with:

* A discussion about the different life cycle states.
* The transitions between them.
* The callbacks associated with them.

Next, this topic explains the requirements for handling these
transitions successfully to pass the Xbox Requirements (XRs) and discusses
common use cases that most games should consider.

Finally, this topic introduces the tools and debugging features that
make it easier to understand and fix state transition issues.

<br>

## Game life-cycle states <a name="game-life-cycle-states"></a>

A Microsoft Game Development Kit (GDK) game installed on an Xbox console is always in one of the
following five possible states.

1. Running
2. Constrained
3. Suspending
4. Suspended
5. Not Running

You can determine the state of a game by checking:

* The **State** listed in the [Xbox Manager](../../../tools/tools-console/xbom/xbom.md) **Home** view.
* The value listed in [Dev Home](../../../tools/tools-console/devhome/devhome.md) next to a game in the **Games & apps** view.
* The [Xbox Device Portal](../tools\tools-console\wdp/wdp.md).
* The [xbapp query](../../../tools/tools-console/commandlinetools/xbapp.md) command-line tool.

### Running

When a game is running, it executes with full resource availability.
The game has input focus, and its window is visible to the user. Full
resource availability means that the game is running with:

* Six physical CPU cores (core0-core5), plus 50&ndash;90 percent of CPU core6 on Xbox One family devices, and 100 percent of CPU core6 on the Xbox Series consoles.

* 97&ndash;100 percent use of the GPU. Note that the operating system might use up to 3 percent of the GPU.

* 5&ndash;13 GB of memory, depending on the settings in [MicrosoftGame.config](../reference\system\microsoftgameconfig\elements/gc-microsoftgameconfig-toc.md) and the console on which the game is running. For more information, see [Configuring title memory](../../../features/console/memory/system-memory-tooling.md).

To better illustrate the CPU resource changes between the Running state and the
Constrained state, consider the following diagram that shows the state of the
CPU cores when a game is in the Running state.

![Diagram that shows the state of the CPU cores when the game is in the Running state](cpu-resource-diagram-x1-running.png)

The Xbox Series consoles can enable simultaneous multithreading (SMT), which
changes the diagram slightly. For more information about SMT, see
[Xbox One vs. Xbox Series X&#124;S CPU and memory](./system/XboxOne-vs-ProjectScarlett.md) and
the [appendix](#smt-diagrams) for diagrams detailing the CPU cores by using SMT.

### Constrained

When a game runs in the Constrained execution state, it executes with
reduced resource availability. The game can't receive user input in this state.
It's likely that the game's window is either partially obscured or isn't
visible to the user. A game is put into this state when the user interacts with
some feature, or experiences anything other than the active game, such as
interacting with a menu like the Guide, a system app like Settings, or title-
callable UI (TCUI) like Account Picker. When a game is Constrained, its available
resources are reduced to the following states.

* Four physical CPU cores. Threads are folded with the following pattern.

    * Threads on core0 and core1 are unaffected.

    * Threads on core2 and core3 are time-sliced onto one physical CPU core.

    * Threads on core4, core5, and core6 are time-sliced onto one physical CPU core.

* Approximately 45 percent of the GPU.

* The same available memory as in the Running state. Note that being Constrained doesn't change the amount of memory that's available to the game.

The following illustration shows the state of the CPU cores when a game is in the Constrained state.

![Illustration that shows the state of the CPU cores when a game is in the Constrained state](cpu-resource-diagram-x1-constrained.png)

### Suspending

When a game runs in the Suspending execution state, it executes with
the same resources as Constrained, except that it indicates that the console has
begun the process of transitioning the game to the Suspended state. Suspending
is a transient state. As such, depending on how frequently you query the execution
state, the Suspending execution state can be challenging to observe.

### Suspended

When a game is in the Suspended execution state, it's still resident in
memory, but it's no longer executing. Its threads aren't scheduled, and
it consequently isn't using any of the CPU's or GPU's time. If a game is
suspended, the entire Game OS that the game runs inside is similarly
suspended, and the state of the operating system and memory remains
untouched until another state transition occurs.

### Not Running

This is the state of a game that isn't executing, isn't loaded into memory,
and isn't using any of the console's resources. Note that some tools (such as
`xbapp query`) can report this execution state as package execution state
0 (unknown).

<br>

## Life-cycle state transitions <a name="life-cycle-state-transitions"></a>

This section explains each of the life-cycle state transitions and provides
example causes for each. Some user interactions with the console can cause
many of these events to occur sequentially, and sometimes very quickly, but
the game still steps through all of these transitions. The following diagram
shows the state transitions between life-cycle states. For simplicity, the diagram
shows just the non-error transitions. Note that a game can still transition from
any state to the Not Running state as the result of a crash.

![Diagram that shows each of the life-cycle state transitions](gdk-life-cycle-state-transition-diagram.png)

### Transition from Running to Constrained (Constrain)

This transition represents the reduction of available resources for the game.
The game can register to receive a callback when this occurs by calling
[RegisterAppConstrainChangeNotification](#life-cycle-event-callbacks).
This transition occurs when:

* A user opens the Guide.

* TCUI is presented (such as Account Picker).

* A user returns to Home.

* The game loses focus.

### Transition from Constrained to Suspending (Suspend started)

When a game is in the process of being suspended, it first transitions to the
Suspending state. Any callbacks registered with
[RegisterAppStateChangeNotification](#life-cycle-event-callbacks) fire.
The game remains in the Suspending state until it returns from all callback
handlers, or until a one-second time-out occurs. If the handlers return
before the time-out, the game then completes its suspension.
Otherwise, the game terminates. A game begins suspending when:

* The console is put into Connected Standby.

* The game hasn't been visible for 10 minutes.

* The first stage of terminating a game occurs, such as when a new game launches.

> [!NOTE]
> This transition is sometimes referred to as *quiesce*.

### Transition from Suspending to Suspended (Suspend completed)

This transition occurs automatically when a game that's in the Suspending
state returns from its callback handlers registered with
[RegisterAppStateChangeNotification](#life-cycle-event-callbacks). A game's
threads stop executing as soon as it enters this state.

### Transition from Suspended to Not Running (Terminate)

This transition represents the removal of the game from memory. A game doesn't
have any control over or interaction with this transition because a suspended
game isn't executing. A termination occurs:

* When the user chooses to quit the game from Home.

* When the console shuts down (not transitioning into Connected Standby).

* In the final stage of shutting down a game, such as when a new game launches.

* When the game save data is out of sync with the cloud. See [Termination by the Connected Storage system](#termination-connected-storage) for details.

### Transition from Not Running to Running (Launch)

This state transition represents loading the game and executing it within the
Game OS and often coincides with the launch of the Game OS itself. This occurs
whenever a user:

* Selects a game's tile.

* Accepts a game invite.

* Interacts with references to the game across the Xbox shell and system.

### Transition from Suspended to Constrained (Resume)

This state transition is most often followed by an Unconstrain event. It
represents the game's threads beginning to execute again, and the transition begins with
callbacks to any handlers for [RegisterAppStateChangeNotification](#life-cycle-event-callbacks).
A game is resumed when it was previously in the Suspended state, and it's brought
to the foreground (usually from the same interactions that would launch
the game if it had been in the Not Running state).

### Transition from Constrained to Running (Unconstrain)

This state transition is the reverse of the Constrain transition. It represents
the promotion of available resources for the game back to the full amount
of the Running state. This transition also has an associated callback to any
handlers for
[RegisterAppConstrainChangeNotification](#life-cycle-event-callbacks) and occurs
anytime the game is made the foreground application.

When a game is terminated because of typical console interactions, such as
launching another game or shutting the console off, it still transitions to the
Suspended state first before termination. This ensures that the game that's
currently executing has the ability to save state prior to being shut down.
However, if a game crashes or fails to suspend, it transitions
directly to the Not Running state.

### Termination by the Connected Storage system <a name="termination-connected-storage"></a>

If the game's local save data is out of sync with the cloud, the Connected Storage system will terminate the game the next time it suspends. This allows it to sync the latest save data when it's launched again. Termination for this reason is not a crash and will not cause a failure of [XR-001](#xrs).

This case is not common, but can occur if you launch a game while the console is not connected to Xbox network (also known as Xbox Live), then reconnect while it is running. This may also occur during development if Connected Storage is not properly configured for the title.

You can recognize this case by looking for lines like the following in [xbWatson](../../../tools/tools-console/xbWatson/xbwatson.md) or the [Xbox System Monitor](../../../tools/tools-console/visualstudio/xbox-system-monitor.md) window within Visual Studio:

```
 [ConsoleEtw] [1] SuspendComplete
 [ConsoleEtw] TerminateApplicationAfterSuspend <package name>
 [ConsoleEtw] Eviction of package <package name> because -2138890207
 [ConsoleEtw] [1] TerminateBegin Successful
 [ConsoleEtw] [1] TerminateComplete
```

<code>SuspendComplete</code> indicates that the game successfully suspended and did not crash or time out. <code>TerminateApplicationAfterSuspend</code> indicates that the termination was initiated by the system after a successful suspension. The -2138890207 value is an HRESULT, CS_E_TERMINATEDTITLE_NOLOCK, showing the reason for the termination.

<br>

## Life-cycle event callbacks <a name="life-cycle-event-callbacks"></a>

This section explains how games transition between states. It also explains
how games determine when these transitions occur, and explains how they
then respond to these transitions.

For Microsoft Game Development Kit (GDK) games, there are two events that you can register for to receive
state change information. This is shown in the following code example.

```cpp
ULONG RegisterAppStateChangeNotification(
    _In_ PAPPSTATE_CHANGE_ROUTINE Routine,
    _In_opt_ PVOID Context,
    _Out_ PAPPSTATE_REGISTRATION* Registration
    );

ULONG RegisterAppConstrainedChangeNotification(
    _In_ PAPPCONSTRAIN_CHANGE_ROUTINE Routine,
    _In_opt_ PVOID Context,
    _Out_ PAPPCONSTRAIN_REGISTRATION* Registration
    );
```
For more information, see
[RegisterAppStateChangeNotification](/windows/win32/api/appnotify/nf-appnotify-registerappstatechangenotification).

> [!NOTE]
> The constrained change notification is specific to
Xbox consoles and currently doesn't have an API reference page. The API is
very similar with just the slight change from "State" to "Constrained" in the
name and parameters.

The `PVOID Context` can be anything, and it's passed to the `Routine` function
when it's called. You can keep `Registration` to unregister from these
events with `UnregisterAppStateChangeNotification` and
`UnregisterAppConstrainedChangeNotification`.

`Routine`,passed into the register functions, is called on a thread from the
default thread pool within the title when the associated event occurs. All
routines registered with this function are called asynchronously on
separate thread pool threads. This can happen at
any point during a frame. For `RegisterAppStateChangeNotification`,
`Routine` is called with a Boolean value of `true` as soon as the console has
set the game to the Suspending state and started the suspend time-out.
`Routine` is called with a Boolean value of `false` when resuming the game
from the Suspended state to the Running state.

For `RegisterAppConstrainedChangeNotification`, `Routine` is called with a
Boolean value of `true` when the console sets the game to the Constrained state.
`Routine` is called with a Boolean value of ``false`` when unconstraining the
game from the Constrained state to the Running state.

For an example that demonstrates how to set up and handle these events and ensure
that they're handled on the main thread at a
consistent point of a game's frame, see the sample code in
[Microsoft Game Development Kit porting guide for Xbox One](../porting/era/porting-guide-for-existing-ERA.md).
You can also look at main.cpp of either the SimplePLM sample,
or from the Microsoft Game Development Kit (GDK)'s Direct3D 12 Xbox Game project template in Visual Studio.
You can download samples from
[Xbox Developer Downloads](https://aka.ms/gdkdl).

When looking at quiesce hang minidumps, it's possible you'll run into quite the confusing situation of
not seeing your registered callbacks in the stacks of any of the threads. This is due to tail call
optimization - to get around this, simply wrap your callback in:

#pragma optimize( "", off ) 
/* ... */
#pragma optimize( "", on )


> [!NOTE] 
> Microsoft Game Development Kit (GDK) games running on a Windows PC won't be suspended. On Windows PC, these games can still call `RegisterAppStateChangeNotification`, but be aware that the `PAPPSTATE\_CHANGE\_ROUTINE` callback won't fire.

<br>

## Responding to Suspend and Resume <a id="responding-to-suspend-and-resume"></a>

There are a few things that a game must do to suspend so that it can provide a
seamless experience for users who are switching to and from the game and ensure
that the game passes the XRs.

### Suspend time-out

To complete a suspension (which is required to pass [XR-001](#xrs)),
a game must have at least one callback routine registered with
`RegisterAppStateChangeNotification`. When the callback fires, all registered
routines are called asynchronously on separate default thread pool threads.
The game has one second to return from all registered routines which signals
to the system that the game can be transitioned to the Suspended state. If the
game doesn't return from the suspending routines within one second, or if
a callback isn't registered, the game is terminated and transitioned
to the Not Running state (which is a failure of [XR-001](#xrs)).
This process ensures that the console can switch between games quickly while also
ensuring that the game is prepared for suspension before it enters the suspended
state.

### Direct3D

In response to the suspending routine being called, and before returning from it,
the game must call [SuspendX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_suspendx) on its
`ID3D12CommandQueue` from its render thread. This ensures that the GPU state
is saved in preparation for suspension. When resuming, the game must call
[ResumeX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_resumex) to restore the state. Calling any
Direct3D API in-between the calls to `SuspendX` and `ResumeX` results in an
exception being thrown, resulting in a crash. Failing to call `SuspendX`
before returning from the suspend routines causes the suspension to fail and
the title to terminate (again, a failure of [XR-001](#xrs)). For more information,
see [Direct3D support for suspend and resume](../../../features/graphics/directx/suspend-and-resume.md).

### XGameSave APIs

When a game receives the suspending notification, it has one second of
execution time before it needs to suspend. When a game is in the Suspended
state, it could transition to the Not Running state without any additional
execution time. This means that during that one second of suspending time,
the game must save any unsaved user data prior to entering the Suspended state.

The [XGameSave](../features\common\game-save/game-saves-overview.md) APIs are designed to support saving in this
limited time frame. The `XGameSave` API uses RAM outside the title reservation as the first point of storage to maximize title write speed during the short suspend time window. [XR-052: User State](#xrs) states that titles must not cause
an unintentional loss of user data, which includes user progress and state as
appropriate. Generally, games must ensure that part of their suspend handling
includes saving user data. It's also a good idea to save more often than just during
suspend. This ensures that the game doesn't have to prepare a large save during the
time-out, or so things like a power outage don't result in a significant loss of user
data. For more information, see
[Game Saves Overview](../features\common\game-save/game-saves-overview.md) and the [GameSave sample](https://aka.ms/gdkdl).

Note that using the async versions of the `XGameSave` APIs is preferable. This will allow a title to continue the rest of its suspend code while the system is writing out the game save data. For an example of how this is done, see [XGameSaveSubmitUpdateAsync](../../../reference/system/xgamesave/functions/xgamesavesubmitupdateasync.md).

Prior to resuming the game, the operating system will check if the save game has 
been modified on a different device while the game was suspended. If the device is online
and this check indicates the saves have been modified, the game will get terminated and
relaunched so as to get the game into a consistent state. If the device is offline when 
the check is made, the game will still be allowed to launch.

On resume, games should always try to reacquire their save game provider by calling 
either [XGameSaveInitalizeProvider](../../../reference/system/xgamesave/functions/xgamesaveinitializeprovider.md) or 
[XGameSaveInitalizeProviderAsync](../../../reference/system/xgamesave/functions/xgamesaveinitializeproviderasync.md). Re-initializing 
the provider ensures the latest save data is available.

### Users and user controller pairing

[XR-112: Establishing a User and Controller During Initial Activation and Resume](#xrs)
states that when a title is resumed, it must validate the user/controller pairing,
and react accordingly by resuming the prior user's session or by acquiring a
new user (or users). The exact behavior can depend on how the game handles
its users and controllers. It's important to not rely on any information about
the state of users or controllers prior to suspending, and to reestablish the
state of users and controllers when resumed. You should keep `XUserHandle`
through a suspend/resume cycle because this is how the game gets updates about
user state. Additionally, callbacks registered with [XUserRegisterForChangeEvent](../../../reference/system/xuser/functions/xuserregisterforchangeevent.md)
and
[XUserRegisterForDeviceAssociationChanged](../../../reference/system/xuser/functions/xuserregisterfordeviceassociationchanged.md)
fire during a resume to update the game with state changes that have occurred.
For more information about managing users and devices, see
[User identity and XUser](../../../features/common/user/player-identity-xuser.md) and
[Users and Input Devices](../../../features/common/user/users-input-devices.md). For an example of how games
might handle this, see the [UserManagement sample](https://aka.ms/gdkdl).

### Permissions and privileges

While a game is suspended, users can change account settings that determine
what they're allowed to do online and how they can communicate with others.
When a game is resumed, it should recheck all permissions or privileges before
enabling or disabling the related functionality so that the game's behavior
reflects the current state of the user's settings.
[XR-015: Managing Player Communication](#xrs) details the permissions for text
and voice communication. [XR-045: Xbox Live and Account Privileges](#xrs)
details the privileges for allowing or preventing actions related to
Xbox services.

### Networking

Because a Suspended game doesn't have any threads scheduled, when a game
resumes, it should expect that network communications will have been affected.
For guidance on handling this situation, see
[Introduction to Networking APIs](introduction-networking.md#SuspendResume).
For details specific to Xbox services, see
[Getting started with Xbox services APIs](../../../services/fundamentals/xbox-services-api/live-gs-xbl-apis.md).
For more information about multiplayer sessions, see
[Multiplayer Session advanced topics](../../../services/multiplayer/mpsd/concepts/live-mpsd-details.md).

### Async APIs

Some asynchronous APIs that require communication with the System OS might
fail if they were in progress when the game was suspended. If this occurs, `Xasync`
APIs should fail with `E_ABORT`. This isn't related to any XR.
Instead, this is something to be aware of when calling async APIs. Ensure that
you have error handling in place to handle this possibility gracefully. If a call
fails like this, usually the best course of action is to simply retry when the
game has resumed.

### Gaming Runtime APIs

After the game completes its AppStateChangedNotification handler for the suspending event,
the Gaming Runtime will be automatically suspended. The runtime will be resumed immediately
before invoking the game's handler for the resuming event. If any Gaming Runtime APIs are called on
other threads while the runtime is suspended, they will fail with E_GAMERUNTIME_SUSPENDED. This can occur,
for example, if an async API is called shortly before the suspend handler finishes. The callback could fire after
the runtime has been suspended, but before the game stops scheduling threads.

Where possible, avoid making Gaming Runtime calls that could run during this window while
the Gaming Runtime is suspended. When this can't be avoided, you can detect the error and retry the call
after receiving the AppStateChangedNotification for the resuming event.

### Audio

When suspending, games shouldn't hold any objects obtained from an
[IMMDeviceEnumerator](/windows/win32/api/mmdeviceapi/nn-mmdeviceapi-immdeviceenumerator),
including `IMMDevice`, `IMMDeviceCollection`, or `IMMEndpointDevice`. Attempting
to use these interfaces after a resume without first using `IMMDeviceEnumerator`
to refresh them results in undefined behavior. If the game holds
`IMMNotificationClient`, however, that client continues to function normally
across suspend and resume. It's also a best practice (although not required) to
stop any audio streams during suspend and restart them upon resume. 

During resume, the game's audio streams will also become invalidated
and will require reinitialization. Games should act on recovering from these invalidations either during
or after they execute their resume handler. For more information, see
[Comparison of Xbox One Software Development Kit and Microsoft Game Development Kit audio API](../../../features/console/audio/overviews/comparison-of-xdk-and-gdk-audio-api.md).
> [!NOTE]
> Attempting to reinitialize audio streams before the resume handler begins running could result in undefined behavior.

### Dealing with Time Changes While Suspended <a id="dealing-with-time"></a>

While the game is suspended, many things can happen. The one bit of certainty is 
that time will progress while the game is suspended. Games need to take this into
account and make sure that when computing metrics such as time spent playing the game, 
they don't unintentionally include time spent while the game is suspended. 

Starting with June 2021 GDK, when the game is suspended, the time stamp counter (TSC) 
is frozen and will not progress until the game is later resumed. Further, the TSC
will not include time spent while suspended. This means that games can rely on the
following to accurately report time spent while the game is running:
* \__rdtscp
* QueryPerformanceCounter

While the TSC will not advance while suspended, wall clock time will advance. This 
means that if the game calls 
[GetSystemTime](/windows/win32/api/sysinfoapi/nf-sysinfoapi-getsystemtime) 
or [GetLocalTime](/windows/win32/api/sysinfoapi/nf-sysinfoapi-getlocaltime) 
they will see that time has progressed.

<br>

## Responding to Constrain and Unconstrain <a name="responding-to-constrain-and-unconstrain"></a>

Unlike the suspending notification, where the game is expected to perform
specific actions, and the console is waiting on the routine to return, nothing is
required in response to the app constrained change notification. When the
event is received, the transition to either the Constrained state or to the
Running state has already occurred. Instead, this event notifies the game
that its available resources have changed and that it should reduce or
promote its resource usage accordingly.

When deciding how a game should handle being constrained, consider the fact that
a game will only be constrained if it doesn't have input focus. Therefore, a
user can't interact with the game while it's constrained. Because of this,
most games should pause gameplay (or whatever would be closest to pause) while
constrained. However, a game can still be visible while constrained, so it's
important to continue rendering something so that the user can see the state of the
game. It's also likely that the user will return the game to the foreground shortly, so
maintaining multiplayer matches and other network communications will likely be
a better experience for the user.

Ultimately, the only goal for handling Constrain is to keep the game executing
while adjusting to the reduced CPU and GPU time. The best way to achieve this
depends on your game's individual needs.

<br>

## Launching <a name="launching"></a>

Microsoft Game Development Kit (GDK) games are Win32 in design, complete with a traditional
Windows message loop. As such, when they're launched, the
first developer-facing entry point for code is the parameters that are passed into
`WinMain`. Alternatively, the game could query for the parameters that it was
launched with by using the `GetCommandLine` function. Unlike Xbox One ERAs
or UWPs, Microsoft Game Development Kit (GDK) games aren't subject
to an activation time-out, and they don't have an Activated event handler. Also,
unlike Xbox One ERAs or UWPs, Microsoft Game Development Kit (GDK) games don't handle game
invites by using activation or launch parameters. Instead, Microsoft Game Development Kit (GDK)
games that must handle game invites should register for those events by using
`XGameInviteRegisterForEvent`. When the game performs its registration, it then
gets any available pending invites.

<br>

## Events related to life cycle <a name="events-related-to-life-cycle"></a>

These events aren't actually life-cycle events. They're events that are related
to the causes and conditions of the state transitions. They can be useful to
determine how to identify these events and respond to them
accordingly.

#### Input focus

To know when the game has input focus, Microsoft Game Development Kit (GDK) games can listen for
the `WM_ACTIVATEAPP` window notification in the `WindowProc` callback. This
is the same as the Win32 Windows PC implementation, and
the same documentation is applicable. For more information, see
[WM_ACTIVATEAPP message](/windows/win32/winmsg/wm-activateapp).

The following code example demonstrates how to listen for this event.

```cpp
// Windows procedure.
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_ACTIVATEAPP:
        OutputDebugString((wParam) ? L"Activated\n" : L"Deactivated\n");
        break;
    ...
```

#### Visibility

To determine whether the game's window is visible (similar to input focus),
Microsoft Game Development Kit (GDK) games can listen for the `WM_SHOWWINDOW` window notification
in the `WindowProc` callback. For more information, see
[WM_SHOWWINDOW message](/windows/win32/winmsg/wm-showwindow).

The following code example demonstrates how to listen for the `WM_SHOWWINDOW`
window notification in the `WindowProc` callback.

```cpp
// Windows procedure.
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_SHOWWINDOW:
        OutputDebugString((wParam) ? L"Visible\n" : L"Not Visible\n");
        break;
    ...
```

<br>

## Working with GDK time-outs <a name="timeouts"></a>

Xbox One ERA and UWP developers work with a variety of different time-outs for
activation, suspending, and hang detection. Microsoft Game Development Kit (GDK)
games are Win32 in design, and for the most part, don't have comparable
notions except when running on consoles where being able to change resource states
is necessary to ensure the greatest amount of resource availability for the
running game. The following table compares the various
behaviors between the different platforms.

| Handler/time-out | Microsoft Game Development Kit (GDK) | Xbox One ERA | UWP |
|------------------------|------------------------------|---------------------|---------|
| Activation handler | Not applicable | `CoreApplicationView:: Activated` | `CoreApplicationView::Activated` |
| Activation time-out | Not applicable | 45 s | 10 s |
| Suspend handler | `RegisterAppStateChangeNotification` | `CoreApplication:: Suspending` | `CoreApplication:: Suspending` |
| Suspend time-out | 1 s | 1 s | 5 s |
| Resume handler | `RegisterAppStateChangeNotification` | `CoreApplication:: Resuming` | `CoreApplication:: Resuming` |
| Resume time-out | Not applicable | Not applicable | Not applicable |
| Constrain handler | `RegisterAppConstrainedChangeNotification` | `CoreApplication:: ResourceAvailabilityChanged` | Not applicable |
| Constrain time-out | Not applicable | Not applicable | Not applicable |
| Hang time-out | Not applicable | 2 s | 2 s |

<br>

## Quick Resume <a name="quick-resume"></a>

Quick Resume is a new feature in the June 2020 recovery on Xbox Series consoles.
It provides a way for users to switch between games faster than before by keeping games suspended
while another game is running. On all Xbox One family devices, and on
Xbox Series consoles before the June recovery, when a game is
running (or is constrained or suspended) and the user selects a new game, the
first game is terminated and the new game is launched. On Xbox Series consoles
with the June 2020 recovery and later, the first game can instead
be suspended, and then the entire Game OS and its memory can be saved in the suspended
state. When the user switches back, the Game OS is restored. The game can then be resumed.
The saved Game OS can even be restored after a console restart. From the game's perspective, this is
identical to a regular suspend/resume. No additional steps or code is necessary.
If a game can suspend and resume successfully, it also fully supports Quick Resume.

Because of Quick Resume, it's easier for a game to be running for hundreds of hours
within a launch session. Games can remain suspended for days, weeks, or even months at a time.
This means that it's important to ensure that state information is established
prior to suspend (especially information about users) isn't
assumed to be true when resumed. For example, if your game takes advantage of deep social relationships, new friends could have been added and other friends removed. If you use presence information for friends, it's unlikely that
what they were doing last week will be exactly the same thing that they are doing when
the game is resumed. Similar issues apply to accessibility preferences, privileges, and
leaderboards.

> [!IMPORTANT]
> Ensure that you query again for state that can easily change over time.

<br>

## Debugging tools and features <a name="debugging-tools-and-features"></a>

This section describes some of the tools, logs, and features that help with debugging
and testing a game's life cycle.

### Life cycle transition tools

For debugging and testing, it's important to know what state a game is in
and to make a game transition between states. There are a few tools that you
can use to query the current life-cycle state and to perform state transitions.
[Xbox Manager](../../../tools/tools-console/xbom/xbom.md), the [Xbox Device Portal](../tools\tools-console\wdp/wdp.md),
and the [xbapp](../../../tools/tools-console/commandlinetools/xbapp.md) command-line tool all list the current
state of an application. They all provide commands for performing the
various transitions. For example, the following screenshot shows the
State and Actions menus of Xbox Manager.

![Screenshot that shows the State and Actions menus of Xbox Manager](xbom-life-cycle-tools.png)

> [!NOTE]
> To provide faster iteration times and support flexibility for testing,
if the 'terminate' command is used on an unpackaged game, it will transition directly
to the Not Running state rather than first being suspended. To terminate a game
the way it would typically be terminated, just suspend it first with the `suspend` command.

The transition from running to suspended can also be triggered using one of the front panel buttons on a devkit.  The *Suspend_Title* script that ships in the Microsoft Game Development Kit (GDK) can be mapped to a front panel button using [Xbox Manager](../../../tools/tools-console/xbom/xbom.md) or [Xbox Device Portal](../tools\tools-console\wdp/wdp.md).  Note that the transition to a resumed state cannot be triggered from a front panel button.  Resume must be done from the console's shell by selecting the game's tile from either Home or My games & apps, or by using another tool such as [xbapp](../../../tools/tools-console/commandlinetools/xbapp.md), [Visual Studio](debugging-with-visualstudio.md#vsdebug_gamelifecycle), or [Xbox Manager](../../../tools/tools-console/xbom/xbom.md).

### State transition logging in xbWatson and Visual Studio

Knowing when state transitions occur is just as important as knowing the
current life-cycle state.  A significant amount of logging support for life-cycle state
transitions is shown in [xbWatson](../../../tools/tools-console/xbWatson/xbwatson.md) and in the [Xbox System Monitor](../../../tools/tools-console/visualstudio/xbox-system-monitor.md) window within Visual Studio. Now, whenever there's a
state transition, it's logged along with information about other events that are related
to the app, such as stages in application startup and focus changes throughout
the system.

The following screenshot shows when state transitions occur by using xbWatson.

![Screenshot that shows when state transitions occur by using xbWatson](xbwatson-state-transition-logging.png)

The new logging feature also includes errors and failures for life-cycle events.
Checking this log can help you identify when something goes wrong, or it can
provide further information on any error case. If an error occurs and
reports an `HRESULT`, you can find more information by checking
the [xberror](../../../tools/tools-console/commandlinetools/xberror.md) command-line tool. In the error case shown in the previous screenshot
, `xberror` shows that the title timed-out, during its suspend
handler (`E_GAME_SUSPEND_TITLE_TIMEOUT`).

### Break on suspend time-out

A new feature with the June 2020 Microsoft Game Development Kit (GDK) is the ability for Visual Studio to
automatically break in if it's debugging a Microsoft Game Development Kit (GDK) game and it fails to
suspend because of the one-second time-out. This setting is off by default. However, you
can change it in the project's debugging properties as shown in the following
screenshot.

![Screenshot that shows the break on suspend time-out](vs-break-on-suspend-timeout.png)

You can also change this setting for an installed game using the Xbox Gaming Explorer window, even if you don't have its project open. Select the game in Xbox Gaming Explorer, then change the **Break on Suspend Timeout** setting in the **Properties** tool window. For more details, see [Xbox Gaming Explorer](xbox-gaming-explorer.md#editing-game-properties).

This can be great for debugging suspend failures, where there might be a
hang or when some part of the suspend process takes longer than expected.
The debugger does this by inserting a new thread into the game process
with an INT3 to cause a break. This means that the debugger
will initially break on a seemingly empty thread, but that the other threads
will be broken wherever they are when the one-second time-out occurs. For
more information about debugging game life-cycle states with Visual Studio, see
[Debugging Xbox projects by using Visual Studio](debugging-with-visualstudio.md#vsdebug_gamelifecycle).

<a name="automatic-suspend-failure-dumps"></a>

### Automatic suspend failure dumps

Anytime there's a suspend failure, an automatic diagnostic crash dump
is recorded to the console. The dump is also uploaded to the developer
portal. These dumps are saved to the console at *D:\\LocalDumps\\*. With the
June 2020 update, [xbWatson](../../../tools/tools-console/xbWatson/xbwatson.md) also lists the available dumps on the
console. It also has an option to download the dumps from the menu.
These are referred to as *quiesce memory dumps* because quiesce is another name
for suspension. The following screenshot shows the quiesce memory
dumps that are available on the console.

![Screenshot that shows the quiesce memory dumps that are available on the console](xbwatson-quiesce-memory-dumps.png)

Diagnostic dumps are also created when the suspend callback
(`PAPPSTATE\_CHANGE\_ROUTINE`) would have been invoked, but there isn't a
registered suspend handler. Diagnostic dumps are also created if
`ID3D12CommandQueue::SuspendX` wasn't called before exiting the
suspend handler.

### Manually causing state transitions

You can manually trigger each of the state transitions by interacting
with the console. The following table lists ways of triggering each of the
state transitions without any tooling (assuming that the game is in a proper
starting state for the transition).

| Transition | Action |
|-------------|----------|
| Launch | Select the game's tile from either **Home** or **My games & apps**. |
| Constrain | Press the **Xbox** button on the controller to open the **Guide**. |
| Suspend | Turn off the console when the power mode is set to **Instant-on**. |
| Terminate | With the game's tile selected, press the **Menu** button on the controller, and then select **Quit**. |
| Resume | Select the game's tile from either **Home** or **My games & apps**. To avoid unconstraining as well, open the **Guide** during the transition. |
| Unconstrain | Press the **Xbox** button on the controller to close the **Guide**. |

<br>

## Appendix <a name="appendix"></a>

### Viewing the XRs <a name="xrs"></a>

#### To download the list of XRs

1. Go to [Xbox Developer Downloads](https://aka.ms/gdkdl).

2. For file type, select **Partner, Publishing, and Release Management Information**.

3. Select **Confirm**.

4. For build/version number, select the version of XGD Partner Documentation that matches
the release that you're using.

5. Select **Confirm**. The **Download Now** button appears, prompting you to download the documentation.

### Diagnostic telemetry for life-cycle events

The console platform sends telemetry for the events that are shown in the following table.

| Event | Description |
|--------|---------------|
| Launch time | The time between when `CreateProcess` was called to start the game and when the game does its first call to present. |
| Resume time | The time between when the game partition is resumed and when the game does its next present. |

### CPU resource diagrams for Xbox Series consoles with SMT enabled <a name="smt-diagrams"></a>

For more information about SMT, see [Xbox One vs. Xbox Series X&#124;S CPU and memory](./system/XboxOne-vs-ProjectScarlett.md)

#### Running

The following diagram shows the mapping between CPU cores and virtual cores for a
Running game.

![Diagram that shows the mapping between CPU cores and virtual cores for a Running game](cpu-resource-diagram-smt-running.png)

#### Constrained

The following diagram shows the mapping between CPU cores and virtual cores for a
Constrained game.

![Diagram that shows the mapping between CPU cores and virtual cores for a Constrained game](cpu-resource-diagram-smt-constrained.png)



