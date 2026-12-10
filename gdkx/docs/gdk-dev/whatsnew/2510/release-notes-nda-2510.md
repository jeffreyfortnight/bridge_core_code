---
author: dkushmerick
title: "Release notes for the October 2025 Microsoft Game Development Kit (GDK) (NDA)"
description: "Describes breaking changes, notifications, bug fixes, and known issue for the October 2025 Microsoft Game Development Kit (GDK)."
kindex:
- Release notes
ms.topic: article
edited: 12/16/2025
ms.date: '09/28/2026'
permissioned-type: private
---

# October 2025 Microsoft Game Development Kit (GDK) release notes (NDA)

For new features in this release, see [What's new in the October 2025 Microsoft Game Development Kit](./whats-new-2510.md)

> [!NOTE]
> Release notes have a number after their descriptions, such as [12345678]. This number represents an internal ID that Microsoft uses to track the work and history relating to the item. This number can be useful to your developer account manager if you have questions about a particular release note.

---

## October 2025 GDK Update 1

### Notifications

#### Cross-platform functionality

> `XUserSignOutAsync` and `XUserSignOutResult` have been added to support player sign-out on Steam Deck. `XUserIsSignOutPresent` can be used to determine whether the current device supports sign-out via API. [59457172]  

#### Xbox services

> Three new APIs&mdash;`XGameInviteRegisterForPendingEvent`, `XGameInviteUnregisterForPendingEvent`, and `XGameInviteAcceptPendingInvite`&mdash;have been added to restore consistency for `XGameInvite` callbacks, which previously behaved inconsistently across in-proc and out-of-proc scenarios. The new pending-invite handler is called only in in-proc flows. After the title handles invite acceptance, `XGameInviteAcceptPendingInvite` is called. This triggers the invite-accepted callback.  
>
> On Windows and Xbox console (where Gaming Runtime Services (GRTS) is available), shell UI was responsible for the invite acceptance flow. The title was notified only when the invite was accepted. For in-proc scenarios, such as Steam Deck, titles handle invite acceptance. The `XGameInvite` callback fires when an invite is received so that titles can manage the acceptance flow.  
>
> [59693389]  

#### Graphics

> For the Xbox One family, a new `D3D12XBOX_PIPELINE_STATE_FLAG_VS_EXPORT_VIEWPORT_INDEX_REUSE` flag was added to prevent de-duplication issues when using index reuse and vertex shaders that are exporting `SV_ViewportArrayIndex`. [59989696]  

#### System

> Reducing the size of the `StagingBuffer` can now be done when initializing `DirectStorage` on Xbox, freeing up title memory.  
>
> Enum values are now available for a buffer savings of up to 16 MB over the default staging size of 32 MB. However, file performance slightly degrades when using a smaller buffer. For more information, see [DirectStorage](../../../reference/system/dstorage/enums/dstorage_staging_buffer_size.md). 
>
> [60006847]  

> A new interface, `IDStorageFactoryX2`, is now available. It exposes a new API, `CreateQueue1`, for creating `DirectStorage` queues. This API takes a new queue definition structure, allowing control over whether auto-submits occur within the newly created `DirectStorage` queue. For more information, see [DirectStorage](../../../reference/system/dstorage/dstorage_members.md). [60039148]  

> The October 2025 GDK introduced `XGameUi` callbacks. They allow developers to implement their own UX on the Steam Deck platform. Several of these callbacks&mdash;particularly the ones for UI components that don't have any user interaction&mdash;didn't have associated `SetResponse` APIs. They're responsible for completing the async UI calls. These APIs have now been introduced to allow developers to complete all `XGameUi` calls on Steam Deck. [60149696]  

#### Microsoft Azure PlayFab Game Saves

> Upload progress tracking now reports compressed byte counts. This change keeps progress callbacks and telemetry aligned with the actual data streamed and prevents premature "completed" percentages when large saves compress poorly. [60147964]  

> The previously dormant `PFGameSaveFilesAddUserOptions::RollbackToLastKnownGood` and `RollbackToLastConflict` flags have been enabled. They now honor rollback requests during `PFGameSaveFilesAddUserWithUiAsync`. Titles get the expected selection instead of always syncing to the latest save. [60147982]  

> Initialization now cleans up correctly after `E_INVALIDARG` failures (such as a missing Steam Deck save path). This change ensures that subsequent calls no longer report "already initialized." [60148008]  

> Logging was added to improve diagnostics when running out-of-process. [60148021]  

#### PIX

> When converting programmatic timing captures, the **GPU Only Events** settings in the UI were ignored. These settings are now applied to the converted capture. [60294683]  

### Issue fixes

#### Microsoft Azure PlayFab Party

> Fixed an issue where PlayFab Party voice chat couldn't be established when no `XUser` was signed in, including on Steam games played on Windows without an Xbox network user and on Steam Deck. [59804895]  

#### Xbox services

> Fixed an issue where the URI received by the game from `XGameInvite` callbacks on Steam Deck didn't match the URI received on Windows. The Steam Deck URI only included the connection string but was missing the sender information and invited user XUID. [59990660]  

#### System

> Fixed an issue for in-proc `XGameRuntime` where `XGameGetXboxTitleId` failed with `E_GAMERUNTIME_SERVICE_NOT_AVAILABLE`. This failure had a ripple effect that caused other Xbox APIs to fail, including `XblMultiplayerActivitySendInvitesAsync`. [60043213]  

> Fixed an issue where the Break On Suspend Timeout configuration in Visual Studio didn't take effect after a title called `XLaunchNewGame`. [60063672]  

#### Graphics

> Fixed an issue where the `D3D12XBOX_RESOURCE_FLAG_FORCE_TEXTURE_COMPATIBILITY` flag wasn't respected for present buffers using delta color compression (DCC). [60237976]  

#### GDK tools

> Fixed an issue that caused the wrong version of dxc.exe to be executed from an Xbox One GDK command prompt or a Scarlett GDK command prompt. The Windows version was being executed instead of the Xbox version. [60265047]  

#### PIX

> Fixed an issue where Mesh Shader Output displayed an error for the case where `ExecuteIndirect` was used with Simple `DispatchMesh` commands. [60270639]  

---

## October 2025 GDK  

### Notifications

#### GDK layout deprecation

> The October 2025 and April 2026 GDK releases include both the simplified and legacy layouts. Beginning with the October 2026 GDK, setup installs only the simplified layout by default. The legacy layout can still be selected as an optional installation, but it is deprecated and is no longer the recommended development path.
>
> The legacy layout will no longer be supported and will be removed from the installer starting with the April 2027 GDK release.

#### GDK tools

> The `/updatesubval` flag has been added to MakePkg for checking for a newer version of SubmissionValidator.dll. If this flag is used and a newer version of the SubmissionValidator.dll is available, MakePkg downloads and places the .dll file in the path for MakePkg. [56987338]  

> The Touch Adaptation Kit Command Line Tool (TAK CLI) (tak.exe) has been removed from the GDK setup. For instructions about how to download this tool, go to [TAK CLI on GitHub](https://aka.ms/get-takcli). [57605599]  

### Issue fixes

#### Graphics

> Fixed an issue in the Direct3D 12 driver on Xbox Series X|S consoles that caused non&ndash;block-compressed views (Shader Resource View (SRV) and Unordered Access View (UAV)) of block-compressed resources to be created with the wrong sizes. [57051436]  

---

## Known issues

### Offline Markdown .zip files

> **Issue:**  
> Offline Markdown .zip files aren't currently available.  
>
> **Applies to:**  
> - October 2025 GDK  
> - October 2025 GDK Update 1  
>
> **Guidance:**  
> You can still download offline documentation as a Compiled HTML Help (.chm) file from [https://aka.ms/gdkdl](https://aka.ms/gdkdl).
>
> [60279334]  

### XUserResolveIssueWithUiAsync flow

> **Issue:**  
> The `XUserResolveIssueWithUiAsync` API is intended to resolve user account issues such as token or consent problems, not to change the signed-in identity. However, it's possible for a user who originally signed in with Account A to complete this flow and sign in with Account B, resulting in a different XUID.  
>
>**Impact:**  
> When the account changes during this flow, the API detects the mismatch and automatically fails the operation.  
>
> **Applies to:**  
> - October 2025 GDK  
> - October 2025 GDK Update 1  
>
> **Guidance:**  
> If the operation fails because of an account change, remove the user and re-add the user to ensure proper sign-in.  
>
> [59960311]  

### Downloading compressed save data

> **Issue:**  
> PlayFab Game Saves might encounter issues when downloading compressed save data that's larger than its uncompressed size. This is most commonly encountered when a game is using its own file compression in addition to PlayFab Game Saves.  
>
> **Applies to:**  
> - October 2025 GDK  
> - October 2025 GDK Update 1  
>
> **Guidance:**  
> Consider disabling additional file compression, if possible.  
>
> **Status:**  
> This will be fixed in a future GDK update.  
>
> [60348127]  

### XblTestAccountGui tool test account error

> **Issue:**  
> The `XblTestAccountGui` tool might fail to sign in test accounts. If so, the following error message appears.  
>
> *Live auth error: Login Error: The remote server returned an error: (400) Bad Request.*  
>
> **Applies to:**  
> - October 2025 GDK  
> - October 2025 GDK Update 1  
>
> **Status:**  
> This issue is corrected in the latest GitHub release of the Xbox Live developer tools. They're available at [https://aka.ms/xbltools](https://aka.ms/xbltools). This fix will be included in a future GDK release.  
>
> [60428977]  

### XGameInviteRegisterForPendingEvent must be called before adding XUsers

> **Issue:**  
> On Steam Deck, `XGameInviteRegisterForPendingEvent` must be called before adding `XUsers`, or they won't be properly registered for invite notifications. This sequencing requirement was unintentional.  
>
> **Applies to:**  
> October 2025 GDK Update 1  
>
> **Status:**  
> This issue will be fixed in a future GDK release.  
>
> [60470935]  

### XGameInviteRegisterForPendingEvent requires connectionString to be set

> **Issue:**  
> On Steam Deck, `XGameInviteRegisterForPendingEvent` won't invoke title callbacks for invites that are missing the Xbox Multiplayer Activity (MPA) `connectionString`. Although it's an optional field when sending the invite, `XGameRuntime` drops invite payloads without it.  

> **Applies to:**  
> October 2025 GDK Update 1  
>
> **Workaround:**  
Provide a non-empty connection string when sending the invite. Ignore it on the receiving end if it isn't needed.  
>
> **Status:**  
> This issue will be fixed in a future GDK release.  
>
> [60470935]  

---

## Reference API documentation

- [Dstorage (API contents)](../../../reference/system/dstorage/dstorage_members.md)

