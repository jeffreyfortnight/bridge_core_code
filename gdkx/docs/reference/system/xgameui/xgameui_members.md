---
author: edigonzales
title: "XGameUI (API contents)"
description: "Reference material for XGameUI APIs."
kindex: XGameUI
ms.topic: article
edited: 6/15/2026
applies-to: pc-gdk
ms.date: '6/15/2026'
permissioned-type: public
---

# XGameUI  
  
The XboxGameUI APIs allow titles to bring up pre-defined user interface displays on the Xbox One Console. These pre-defined UI include user pickers, profile cards, and game invites among other interfaces.  
  
## Functions  
  
| Function | Description |  
| --- | --- |  
| [XGameUiSetNotificationPositionHint](../reference\system\xgameui\functions/xgameuisetnotificationpositionhint.md) | Sets the preferred position for toast notifications to be shown on the current title. |  
| [XGameUiShowAchievementsAsync](../reference\system\xgameui\functions/xgameuishowachievementsasync.md) | Displays UI presenting the requesting player's achievements for the specified title. |  
| [XGameUiShowAchievementsResult](../reference\system\xgameui\functions/xgameuishowachievementsresult.md) | Gets the result of a call to [XGameUiShowAchievementsAsync](../reference\system\xgameui\functions/xgameuishowachievementsasync.md). |  
| [XGameUiShowErrorDialogAsync](../reference\system\xgameui\functions/xgameuishowerrordialogasync.md) | Displays UI for an error dialog with a service defined error string for the specified error code. |  
| [XGameUiShowErrorDialogResult](../reference\system\xgameui\functions/xgameuishowerrordialogresult.md) | Gets the result of a call to [XGameUiShowErrorDialogAsync](../reference\system\xgameui\functions/xgameuishowerrordialogasync.md). |  
| [XGameUiShowMessageDialogAsync](../reference\system\xgameui\functions/xgameuishowmessagedialogasync.md) | Displays UI for a customizable message dialog. |  
| [XGameUiShowMessageDialogResult](../reference\system\xgameui\functions/xgameuishowmessagedialogresult.md) | Gets the result of a call to [XGameUiShowMessageDialogAsync](../reference\system\xgameui\functions/xgameuishowmessagedialogasync.md). |  
| [XGameUiShowMultiplayerActivityGameInviteAsync](../reference\system\xgameui\functions/xgameuishowmultiplayeractivitygameinviteasync.md) | TBD |  
| [XGameUiShowMultiplayerActivityGameInviteResult](../reference\system\xgameui\functions/xgameuishowmultiplayeractivitygameinviteresult.md) | TBD |  
| [XGameUiShowPlayerPickerAsync](../reference\system\xgameui\functions/xgameuishowplayerpickerasync.md) | Displays a picker UI that allows a person playing the game to select players from a presented list of people. |  
| [XGameUiShowPlayerPickerResult](../reference\system\xgameui\functions/xgameuishowplayerpickerresultcount.md) | Gets the results from a [XGameUiShowPlayerPickerAsync](../reference\system\xgameui\functions/xgameuishowplayerpickerasync.md) call. |  
| [XGameUiShowPlayerPickerResultCount](../reference\system\xgameui\functions/xgameuishowplayerpickerresultcount.md) | Gets the count of results from a [XGameUiShowPlayerPickerAsync](../reference\system\xgameui\functions/xgameuishowplayerpickerasync.md) call. |  
| [XGameUiShowPlayerProfileCardAsync](../reference\system\xgameui\functions/xgameuishowplayerprofilecardasync.md) | Displays UI for the profile card of the specified player. |  
| [XGameUiShowPlayerProfileCardResult](../reference\system\xgameui\functions/xgameuishowplayerprofilecardresult.md) | Gets the result of a call to [XGameUiShowPlayerProfileCardAsync](../reference\system\xgameui\functions/xgameuishowplayerprofilecardasync.md). |  
| [XGameUiShowSendGameInviteAsync](../reference\system\xgameui\functions/xgameuishowsendgameinviteasync.md) | Shows a picker UI populated from the selected player's friend list and suggested friend list. |  
| [XGameUiShowSendGameInviteResult](../reference\system\xgameui\functions/xgameuishowsendgameinviteresult.md) | Gets the result of a call to [XGameUiShowSendGameInviteAsync](../reference\system\xgameui\functions/xgameuishowsendgameinviteasync.md). |  
| [XGameUiShowStateShareAsync](../reference\system\xgameui\functions/xgameuishowstateshareasync.md) | Displays UI for sharing a state with other players |  
| [XGameUiShowStateShareResult](../reference\system\xgameui\functions/xgameuishowstateshareresult.md) | Gets the result of a call to [XGameUiShowStateShareAsync](../reference\system\xgameui\functions/xgameuishowstateshareasync.md) |  
| [XGameUiShowTextEntryAsync](../reference\system\xgameui\functions/xgameuishowtextentryasync.md) | Displays a text entry UI for a user to enter information. |  
| [XGameUiShowTextEntryResult](../reference\system\xgameui\functions/xgameuishowtextentryresultsize.md) | Gets the results from a [XGameUiShowTextEntryAsync](../reference\system\xgameui\functions/xgameuishowtextentryasync.md) call. |  
| [XGameUiShowTextEntryResultSize](../reference\system\xgameui\functions/xgameuishowtextentryresultsize.md) | Gets the size of the return buffer from a [XGameUiShowTextEntryAsync](../reference\system\xgameui\functions/xgameuishowtextentryasync.md) call. |  
| [XGameUiShowWebAuthenticationAsync](../reference\system\xgameui\functions/xgameuishowwebauthenticationasync.md) | Displays a web UI that allows the user to delegate access to external web sites and services without directly providing their credentials to the running title. |  
| [XGameUiShowWebAuthenticationResult](../reference\system\xgameui\functions/xgameuishowwebauthenticationresult.md) | Gets the results from a [XGameUiShowWebAuthenticationAsync](../reference\system\xgameui\functions/xgameuishowwebauthenticationasync.md) call. |  
| [XGameUiShowWebAuthenticationResultSize](../reference\system\xgameui\functions/xgameuishowwebauthenticationresult.md) | Retrieves the size of the buffer needed to contain the results of an authentication request. |  
| [XGameUiShowWebAuthenticationWithOptionsAsync](../reference\system\xgameui\functions/xgameuishowwebauthenticationwithoptionsasync.md) | Displays a web UI, with the option of showing it fulll screen, that allows the user to delegate access to external web sites and services without directly providing their credentials to the running title. |  
| [XGameUiTextEntryClose](../reference\system\xgameui\functions/xgameuitextentryclose.md) | Closes the virtual keyboard and frees up the corresponding resources. |  
| [XGameUiTextEntryGetExtents](../reference\system\xgameui\functions/xgameuitextentrygetextents.md) | Gets the screen extents of the virtual keyboard. |  
| [XGameUiTextEntryGetState](../reference\system\xgameui\functions/xgameuitextentrygetstate.md) | Gets the current state of the open virtual keyboard. |  
| [XGameUiTextEntryOpen](../reference\system\xgameui\functions/xgameuitextentryopen.md) | Opens up a virtual keyboard where the title is responsible for rendering the text. |  
| [XGameUiTextEntryUpdatePositionHint](../reference\system\xgameui\functions/xgameuitextentryupdatepositionhint.md) | Updates the preferred positionining of the virtual keyboard. |  
| [XGameUiTextEntryUpdateVisibility](../reference\system\xgameui\functions/xgameuitextentryupdatevisibility.md) | Updates whether to show the full virtual keyboard or only the candidate list. |  
| [XGameUISetUICallbacks](../reference\system\xgameui\functions/xgameuisetuicallbacks.md) | Sets the UI callbacks defined by the developer.|
| [XGameUISetMessageDialogUIResponse](../reference\system\xgameui\functions/xgameuisetmessagedialoguiresponse.md) | Sets the result XGameUiMessageDialogButton value to be returned by XGameUiShowMessageDialogResult. |
| [XGameUISetPlayerPickerUIResponse](../reference\system\xgameui\functions/xgameuisetplayerpickeruiresponse.md) | Sets the results to be returned by XGameUiShowPlayerPickerResultCount and XGameUiShowPlayerPickerResult. |
| [XGameUISetTextEntryUIResponse](../reference\system\xgameui\functions/xgameuisettextentryuiresponse.md) | Sets the resulting text length and text to be returned by XGameUiShowTextEntryAsync. |
| [XGameUISetPlayerProfileCardUIResponse](../reference\system\xgameui\functions/xgameuisetplayerprofilecarduiresponse.md) | Completes the call to XGameUiShowPlayerProfileCardAsync. |
| [XGameUISetSendGameInviteUIResponse](../reference\system\xgameui\functions/xgameuisetsendgameinviteuiresponse.md) | Completes the call to XGameUiShowSendGameInviteAsync. |
| [XGameUISetAchievementsUIResponse](../reference\system\xgameui\functions/xgameuisetachievementsuiresponse.md) | Completes the call to XGameUiShowAchievementsAsync. |
| [XGameUISetMultiplayerActivityGameInviteUIResponse](../reference\system\xgameui\functions/xgameuisetmultiplayeractivitygameinviteuiresponse.md) | Completes the call to XGameUiShowMultiplayerActivityGameInviteAsync. |
| [XGameUISetErrorDialogUIResponse](../reference\system\xgameui\functions/xgameuiseterrordialoguiresponse.md) | Completes the call to XGameUiShowErrorDialogAsync. |
| [XGameUIShowPlayerProfileCardUICallback](../reference\system\xgameui\functions/xgameuishowplayerprofilecarduicallback.md) | Signature for a XGameUiShowPlayerProfileCardAsync callback. |
| [XGameUIShowPlayerPickerUICallback](../reference\system\xgameui\functions/xgameuishowplayerpickeruicallback.md) | Signature for a XGameUiShowPlayerPickerAsync callback. |
| [XGameUIShowSendGameInviteUICallback](../reference\system\xgameui\functions/xgameuishowsendgameinviteuicallback.md) | Signature for a XGameUiShowSendGameInviteAsync callback. |
| [XGameUIShowAchievementsUICallback](../reference\system\xgameui\functions/xgameuishowachievementsuicallback.md) | Signature for a XGameUiShowAchievementsAsync callback. |
| [XGameUIShowMultiplayerActivityGameInviteUICallback](../reference\system\xgameui\functions/xgameuishowmultiplayeractivitygameinviteuicallback.md) | Signature for a XGameUiShowMultiplayerActivityGameInviteAsync callback. |
| [XGameUIShowMessageDialogUICallback](../reference\system\xgameui\functions/xgameuishowmessagedialoguicallback.md) | Signature for a XGameUiShowMessageDialogAsync callback. |
| [XGameUIShowErrorDialogUICallback](../reference\system\xgameui\functions/xgameuishowerrordialoguicallback.md) | Signature for a XGameUiShowErrorDialogAsync callback. |
| [XGameUIShowTextEntryUICallback](../reference\system\xgameui\functions/xgameuishowtextentryuicallback.md) | Signature for a XGameUiShowTextEntryAsync callback. |
  
## Structures  
  
| Structure | Description |  
| --- | --- |  
| [XGameUiWebAuthenticationResultData](../reference\system\xgameui\structs/xgameuiwebauthenticationresultdata.md) | Contains the response from a web authentication request. |  
| [XGameUiTextEntryExtents](../reference\system\xgameui\structs/xgameuitextentryextents.md) | Describes the relative positioning of the virtual keyboard. |  
| [XGameUiTextEntryOptions](../reference\system\xgameui\structs/xgameuitextentryoptions.md) | Initial set of options for the virtual keyboard used by XGameUiTextEntryOpen. |  
| [XGameUICallbackHandle](../reference\system\xgameui\structs/xgameuicallbackhandle.md) | Handle associated with an XGameUi callback invocation. Used in calls to Set*Response APIs. |
| [XGameUIPlayerPickerInfo](../reference\system\xgameui\structs/xgameuiplayerpickerinfo.md) | Struct encapsulating user information to be used by the developerâ€™s custom player picker UI. |
| [XGameUIUICallbacks](../reference\system\xgameui\structs/xgameuiuicallbacks.md) |  Struct containing pointers to dev-defined UI callbacks.|

## Enumerations  
  
| Enumeration | Description |  
| --- | --- |  
| [XGameUiMessageDialogButton](../reference\system\xgameui\enums/xgameuimessagedialogbutton.md) | Enumerates buttons in a customizable message dialog box. |  
| [XGameUiNotificationPositionHint](../reference\system\xgameui\enums/xgameuinotificationpositionhint.md) | Describes the preferred position for toast notifications to be shown on the current title. |  
| [XGameUiTextEntryChangeTypeFlags](../reference\system\xgameui\enums/xgameuitextentrychangetypeflags.md) | Flags indicating what has changed since the last call to XGameUiTextEntryGetState. |  
| [XGameUiTextEntryInputScope](../reference\system\xgameui\enums/xgameuitextentryinputscope.md) | Enumerates types of information expected in text entry. |  
| [XGameUiTextEntryPositionHint](../reference\system\xgameui\enums/xgameuitextentrypositionhint.md) | Hint for where to best position the virtual keyboard. |  
| [XGameUiTextEntryVisibilityFlags](../reference\system\xgameui\enums/xgameuitextentryvisibilityflags.md) | Flags indicating the visibility state of the virtual keyboard. |  
| [XGameUiWebAuthenticationOptions](../reference\system\xgameui\enums/xgameuiwebauthenticationoptions.md) | Enumerates options for presenting the web authentication flow. |  
  
## Error Codes

The following error codes may be returned by XGameUI APIs. For a complete list, see [Error codes](../reference/errorcodes.md).

| Code | Value | Description |
| --- | --- | --- |
| E_GAMEUI_TEXTENTRY_NOT_SHOWN | â€” | The XGameUiTextEntryHandle is not valid, likely because you need to call [XGameUiTextEntryOpen](../reference\system\xgameui\functions/xgameuitextentryopen.md) first. |

## Conceptual documentation

- [Asynchronous programming design goals and improvements](../../../features/common/async/async-whitepaper.md)
- [Time-sensitive threads](../../../gdk-dev/console-dev/overviews/threads/time-sensitive-threads.md)
- [What is the Microsoft Game Development Kit?](../../../gdk-dev/intro/introduction.md)
- [Using C# wrappers for GDK APIs in your Unity project](../../../gdk-dev/pc-dev/tutorials/get-started-with-unity-pc/features/gdk-unity-api-wrappers.md)

## See also
[System API reference](../reference\system/gc-reference-system-toc.md)  





