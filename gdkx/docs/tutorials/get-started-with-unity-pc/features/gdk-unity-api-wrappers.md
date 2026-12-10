---
author: zachhooper
title: "Using C# wrappers for GDK APIs in your Unity project"
description: "Describes how to use API wrappers in your Unity project."
kindex:
- Using API wrappers in your Unity project
- API wrappers
- managed code
- Unity API
- Xbox services, Unity API
- Xbox services, managed code
- Xbox services, API wrappers
- Xbox services, API wrappers in your Unity project
- Xbox services, GDK APIs in your Unity project
- Xbox services, C# wrappers for GDK APIs in your Unity project
- Xbox services, Unity API C# wrappers
ms.author: zachhooper
ms.topic: article
edited: 11/26/2020
ms.date: '08/01/2022'
permissioned-type: public
---

# Using C# wrappers for GDK APIs in your Unity project

Use this topic to understand how to use API wrappers to properly call Microsoft Game Development Kit (GDK) and XBOX services APIs from managed code.  

## Accessing Microsoft Game Development Kit (GDK) APIs  

After you've imported the Microsoft GDK API package from Unity, its functionality is available under theâ€¯XGamingRuntimeâ€¯namespace. All Gaming Runtime APIs are available via static methods on theâ€¯SDKâ€¯class. All XBOX services APIs are available via static methods on theâ€¯SDK.XBLâ€¯class. The following example shows this availability.  

```cpp 
using System; 

  

// The namespace under which the "GDK" functionality is available. 

using XGamingRuntime; 

  

namespace TestGame 

{ 

    static class Program 

    { 

        static void Main() 

        { 

            // All APIs are accessed through static methods on the SDK class. 

            Int32 hr = SDK.XGameRuntimeInitialize(); 

 

            // All Xbox services APIs are accessed through static methods on the SDK.XBL class. 

            Int32 hr = SDK.XBL.XblInitialize(SCID); 

            ... 

        } 

    } 

} 
```

## API coverage and conventions 

> [!Note]
> Not every API is available via the package. For a complete list of these APIs, see the Microsoft Game Development Kit (GDK) and XBOX services API lists later in this topic. 

Conventions:  

* API names match their GDK counterparts where possible.  
* No exceptions. Errors are communicated via HRESULTs.  
* Flat API surface with no object oriented encapsulation.  
* outâ€¯parameters are used in APIs that set parameters.  
* Async methods useâ€¯callbacks. For details, see the following section.  

## Asynchronous programming model  

Most async APIs take aâ€¯callbackâ€¯as their last parameter. An example is shown as follows.  

```cpp
using System; 

using XGamingRuntime; 

  

class SignInManager 

{ 

    public void AddUser() 

    { 

        SDK.XUserAddAsync(XUserAddOptions.None, this.OnUserAddComplete); 

    } 

  

    private void OnUserAddComplete(Int32 hresult, XUserHandle userHandle) 

    { 

        // Check the result, and then do something with the handle. 

    } 

} 
```
 

Information about the threading model is as follows.  

* Async methods execute immediately, and the work is performed on an available thread in the thread pool.  
  * The thread pool is initialized internally after a call is made toâ€¯SDK.XGameRuntimeInitialize().  
  * No thread pool configuration options are exposed.  
* The resultâ€¯callbackâ€¯is invoked afterâ€¯dispatchâ€¯is called (that is,â€¯SDK.XTaskQueueDispatch()). As a result, it's important thatâ€¯dispatchâ€¯isâ€¯*called frequently*â€”ideally, during your game's update loop.  
* The resultâ€¯callbackâ€¯is executed onâ€¯the thread that invokedâ€¯dispatch.  

## Example differences between native APIs and managed wrappers  

Native APIs and managed wrappers have minimal differences. For reference, the following two examples show signature and call functions ofâ€¯**XUserAddAsync**â€¯andâ€¯**XblAchievementsUpdateAchievementAsync**â€¯in managed and native code.  

### XUserAddAsync example  

The native signature forâ€¯XUserAddAsyncâ€¯is as follows.  

 
```cpp
STDAPI XUserAddAsync( 

    _In_ XUserAddOptions options, 

    _Inout_ XAsyncBlock* async 

    ) noexcept; 

 

STDAPI XUserAddResult( 

    _Inout_ XAsyncBlock* async, 

    _Out_ XUserHandle* newUser 

    ) noexcept; 
```

Where the managed signature forâ€¯XUserAddAsyncâ€¯is:  

 
```csharp
public static void XGamingRuntime.SDK.XUserAddAsync( 

    XUserAddOptions options,  

    XUserAddCompleted completionRoutine 

); 

public delegate void XUserAddCompleted(Int32 hresult, XUserHandle userHandle); 
``` 

An example of how to call functions ofâ€¯XUserAddAsyncâ€¯in native code is as follows.  

 
```cpp
auto asyncBlock = std::make_unique<XAsyncBlock>(); 

ZeroMemory(asyncBlock.get(), sizeof(*asyncBlock)); 

asyncBlock->queue = _queue; 

asyncBlock->context = this; 

asyncBlock->callback = [](XAsyncBlock* ab) 

{ 

    auto asyncBlock = std::unique_ptr<XAsyncBlock>(ab); 

    XUserHandle user; 

    RETURN_IF_FAILED(XUserAddResult(ab, &user)); 

}; 

 

if (SUCCEEDED_LOG(XUserAddAsync( 

    XUserAddOptions::AddDefaultUserAllowingUI, 

    asyncBlock.get()))) 

{ 

    // The call succeeded, so release the std::unique_ptr ownership of XAsyncBlock* because the callback will take over ownership. 

    // If the call fails, the std::unique_ptr will keep ownership and delete the XAsyncBlock* 

    asyncBlock.release(); 

} 
```

Where the managed example of callingâ€¯XUserAddAsyncâ€¯functions is:  

 
```csharp
Managed add user 

SDK.XUserAddAsync( 

    XUserAddOptions.AddDefaultUserAllowingUI,  

    (hr, userHandle) => 

    { 

        LOG("XUserAddAsync", hr); 

        if (hr >= 0) 

        { 

            this.userHandle = userHandle; 

            // Sign-in succeeded. 

        } 

        else 

        { 

            // Sign-in failed. 

        } 

    } 

); 
```

If the user prefers to use a custom queue or if the API does not include a callback implementation, the following example illustrates how to create an XAsyncBlock. The user must also ensure the proper dispatching and completion of the queue. Please visit [XTaskQueue library overview](../features\common\async\async-libraries/async-library-xtaskqueue-example-cleanup-task-queue.md) - for more information.  

```csharp

XAsyncBlock xAsyncBlock = new XAsyncBlock(queue, (_async) => 

{ 

    XUserHandle userHandle; 

    int hr = SDK.XUserAddResult(_async, out userHandle); 

  

    if (hr >= 0) 

    { 

        this.userHandle = userHandle; 

        // Sign-in succeeded. 

    } 

    else 

    { 

        // Sign-in failed. 

    } 

}, IntPtr.Zero); 

 

SDK.XUserAddAsync(XUserAddOptions.AddDefaultUserAllowingUI, xAsyncBlock); 
```
 

### XblAchievementsUpdateAchievementAsync example  

The native signature forâ€¯XblAchievementsUpdateAchievementAsyncâ€¯is as follows.  

 
```cpp
STDAPI XblAchievementsUpdateAchievementAsync( 

    _In_ XblContextHandle xboxLiveContext, 

    _In_ uint64_t xboxUserId, 

    _In_z_ const char* achievementId, 

    _In_ uint32_t percentComplete, 

    _In_ XAsyncBlock* async 

) XBL_NOEXCEPT; 
```

Where the managed signature forâ€¯XblAchievementsUpdateAchievementAsyncâ€¯is:  

 
```csharp
public static void XGamingRuntime.SDK.XBL.XblAchievementsUpdateAchievementAsync( 

    XblContextHandle xboxLiveContext, 

    UInt64 xboxUserId, 

    string achievementId, 

    UInt32 percentComplete, 

    XblAchievementsUpdateAchievementResult completionRoutine); 

public delegate void XblAchievementsUpdateAchievementResult(Int32 hresult); 
```

An example of how to call functions ofâ€¯XblAchievementsUpdateAchievementAsyncâ€¯in native code is as follows.  

 
```cpp
auto asyncBlock = std::make_unique<XAsyncBlock>(); 

asyncBlock->queue = Data()->queue; 

asyncBlock->context = nullptr; 

asyncBlock->callback = [](XAsyncBlock* asyncBlock) 

{ 

    std::unique_ptr<XAsyncBlock> asyncBlockPtr{ asyncBlock }; // Take over ownership of the XAsyncBlock* 

    auto result = XAsyncGetStatus(asyncBlock, false); 

    if (SUCCEEDED(result)) 

    { 

        // Achievement updated. 

    } 

    else if (result == HTTP_E_STATUS_NOT_MODIFIED) 

    { 

        // Achievement isn't modified. 

    } 

    else 

    { 

        // Achievement failed to update. 

    } 

}; 

 

HRESULT hr = XblAchievementsUpdateAchievementAsync( 

    Data()->xboxLiveContext, 

    Data()->xboxUserId, 

    achievementId.c_str(), 

    percentComplete, 

    asyncBlock.get() 

); 

if (SUCCEEDED(hr)) 

{ 

    // The call succeeded, so release the std::unique_ptr ownership of XAsyncBlock* because the callback will take over ownership. 

    // If the call fails, the std::unique_ptr will keep ownership and delete the XAsyn-cBlock* 

    asyncBlock.release(); 

} 
```

Where the managed example of callingâ€¯XblAchievementsUpdateAchievementAsyncâ€¯functions is:  

 
```csharp
SDK.XBL.XblAchievementsUpdateAchievementAsync( 

    xblContextHandle,  

    xboxUserId,  

    achievementId, 

    percentComplete 

    (achievementUpdateResult) => { 

        LOG("XblAchievementsUpdateAchievementAsync result", achievementUpdateResult); 

        if (achievementUpdateResult == 0) 

        { 

       	 	//  Achievement updated. 

       	} 

        else if (achievementUpdateResult == HTTP_E_STATUS_NOT_MODIFIED) //  0x80190130 

        { 

       		//  Achievement isn't modified. 

       	} 

        else 

        { 

       		//  Achievement failed to update. 

       	} 

    } 

); 
```

### Initializing XBOX Services API (XSAPI) in managed code 

For reference, the following is an initialization ofâ€¯[XSAPI](../services\fundamentals\xbox-services-api/live-gs-xbl-apis.md)â€¯in managed code. This is the XSAPI signature in managed code.  

 
```csharp
public static Int32 XGamingRuntime.SDK.XBL.XblInitialize(string scid) 
``` 

The following is an example of the XSAPI call pattern in managed code.  

 
```csharp
Int32 hresult = SDK.XBL.XblInitialize(SCID); 
``` 

## List of Microsoft Game Development Kit (GDK) APIs in managed wrappers  

The following Microsoft Game Development Kit (GDK) APIs are included in managed wrappers within the GDK Unity package. For more information about Microsoft Game Development Kit (GDK) APIs, seeâ€¯[System API reference](../reference\system/gc-reference-system-toc.md).  

* [XAccessibility](../reference\system\xaccessibility/xaccessibility_members.md)  
  * XClosedCaptionGetProperties  
  * XClosedCaptionSetEnabled  
  * XHighContrastGetMode  
  * XSpeechToTextSendString  
  * XSpeechToTextSetPositionHint  
  * XSpeechToTextBeginHypothesisString  
  * XSpeechToTextUpdateHypothesisString  
  * XSpeechToTextFinalizeHypothesisString  
  * XSpeechToTextCancelHypothesisString  
* [XAppCapture](../reference\system\xappcapture/xappcapture_members.md)  
  * XAppBroadcastGetStatus  
  * XAppBroadcastIsAppBroadcasting  
  * XAppBroadcastShowUI  
  * XAppBroadcastRegisterIsAppBroadcastingChanged  
  * XAppCaptureCloseLocalStream  
  * XAppCaptureCloseScreenshotStream  
  * XAppCaptureEnableRecord  
  * XAppCaptureDisableRecord  
  * XAppBroadcastUnregisterIsAppBroadcastingChanged  
  * XAppCaptureMetadataAddStringEvent  
  * XAppCaptureMetadataAddInt32Event  
  * XAppCaptureMetadataAddDoubleEvent  
  * XAppCaptureMetadataStartStringState  
  * XAppCaptureMetadataStartInt32State  
  * XAppCaptureMetadataStartDoubleState  
  * XAppCaptureMetadataStopState  
  * XAppCaptureMetadataStopAllStates  
  * XAppCaptureMetadataRemainingStorageBytesAvailable  
  * XAppCaptureOpenScreenshotStream  
  * XAppCaptureReadScreenshotStream  
  * XAppCaptureRecordDiagnosticClip  
  * XAppCaptureTakeDiagnosticScreenshot  
  * XAppCaptureTakeScreenshot  
  * XAppCaptureRegisterMetadataPurged  
  * XAppCaptureUnRegisterMetadataPurged  
  * XAppCaptureReadLocalStream  
  * XAppCaptureRecordTimespan  
  * XAppCaptureGetVideoCaptureSettings  
* [XAsync](../reference\system\xasync/xasync_members.md)  
  * XAsyncGetStatus  
  * XAsyncGetResultSize  
  * XAsyncCancel  
  * XAsyncRun  
* [XDisplay](../reference\system\xdisplay/xdisplay_members.md)  
  * XDisplayTryEnableHdrMode  
  * XDisplayAcquireTimeoutDeferral  
  * XDisplayCloseTimeoutDeferralHandle  
* [XError](../reference\system\xerror/xerror_members.md)  
  * XErrorSetCallback  
  * XErrorSetOptions  
* [XGameEvent](../reference\system\xgameevent/xgameevent_members.md) 
  * XGameEventWrite  
* [XGame](../reference\system\xgame/xgame_members.md)  
  * XGameGetXboxTitleId  
  * XLaunchNewGame  
  * XLaunchRestartOnCrash  
* [XGameInvite](../reference\system\xgameinvite/xgameinvite_members.md)  
  * XGameInviteRegisterForEvent  
  * XGameInviteUnregisterForEvent  
* [XGameProtocol](../reference\system\xgameprotocol/xgameprotocol_members.md)  
  * XGameProtocolRegisterForActivation  
  * XGameProtocolUnregisterForActivation  
* [XGameRuntimeFeature](../reference\system\xgameruntimefeature/xgameruntimefeature_members.md)  
  * XGameRuntimeIsFeatureAvailable  
* [XGameRuntimeInit](../reference\system\xgameruntimeinit/xgameruntimeinit_members.md)  
  * XGameRuntimeInitialize  
  * XGameRuntimeUninitialize  
* [XGameSave](../reference\system\xgamesave/xgamesave_members.md)  
  * XGameSaveInitializeProvider  
  * XGameSaveInitializeProviderAsync  
  * XGameSaveInitializeProviderResult  
  * XGameSaveCloseProvider  
  * XGameSaveGetRemainingQuota  
  * XGameSaveGetRemainingQuotaAsync  
  * XGameSaveGetRemainingQuotaResult  
  * XGameSaveDeleteContainer  
  * XGameSaveDeleteContainerAsync  
  * XGameSaveDeleteContainerResult  
  * XGameSaveCreateContainer  
  * XGameSaveCloseContainer  
  * XGameSaveGetContainerInfo  
  * XGameSaveEnumerateContainerInfo  
  * XGameSaveEnumerateContainerInfoByName  
  * XGameSaveEnumerateBlobInfo  
  * XGameSaveEnumerateBlobInfoByName  
  * XGameSaveReadBlobData  
  * XGameSaveReadBlobDataAsync  
  * XGameSaveReadBlobDataResult  
  * XGameSaveCreateUpdate  
  * XGameSaveCloseUpdateHandle  
  * XGameSaveSubmitBlobWrite  
  * XGameSaveSubmitBlobDelete  
  * XGameSaveSubmitUpdate  
  * XGameSaveSubmitUpdateAsync  
  * XGameSaveSubmitUpdateResult  
* [XGameSaveFiles](../reference\system\xgamesavefiles/xgamesavefiles_members.md)  
  * XGameSaveFilesGetFolderWithUiAsync  
  * XGameSaveFilesGetFolderWithUiResult  
  * XGameSaveFilesGetRemainingQuota  
* [XGameStreaming](../reference\system\xgamestreaming/xgamestreaming_members.md)  
  * XGameStreamingInitialize  
  * XGameStreamingUninitialize  
  * XGameStreamingIsStreaming  
  * XGameStreamingGetClientCount  
  * XGameStreamingGetClients  
  * XGameStreamingGetConnectionState  
  * XGameStreamingRegisterConnectionStateChanged  
  * XGameStreamingUnregisterConnectionStateChanged  
  * XGameStreamingHideTouchControls  
  * XGameStreamingHideTouchControlsOnClient  
  * XGameStreamingShowTouchControlLayout  
  * XGameStreamingShowTouchControlLayoutOnClient  
  * XGameStreamingRegisterClientPropertiesChanged  
  * XGameStreamingUnregisterClientPropertiesChanged  
  * XGameStreamingGetStreamPhysicalDimensions  
  * XGameStreamingGetStreamAddedLatency  
  * XGameStreamingGetServerLocationNameSize  
  * XGameStreamingGetServerLocationName  
  * XGameStreamingIsTouchInputEnabled  
  * XGameStreamingGetLastFrameDisplayed  
  * XGameStreamingUpdateTouchControlsState  
  * XGameStreamingUpdateTouchControlsStateOnClient  
  * XGameStreamingShowTouchControlsWithStateUpdate  
  * XGameStreamingShowTouchControlsWithStateUpdateOnClient  
  * XGameStreamingGetTouchBundleVersionNameSize  
  * XGameStreamingGetTouchBundleVersion  
  * XGameStreamingGetClientIPAddress  
  * XGameStreamingGetSessionId  
  * XGameStreamingGetDisplayDetails  
  * XGameStreamingSetResolution  
* [XGameUI](../reference\system\xgameui/xgameui_members.md)  
  * XGameUIShowAchievementsAsync  
  * XGameUIShowAchievementsResult  
  * XGameUIShowMessageDialogAsync  
  * XGameUIShowMessageDialogResult  
  * XGameUIShowErrorDialogAsync  
  * XGameUIShowErrorDialogResult  
  * XGameUIShowTextEntryAsync  
  * XGameUIShowTextEntryResultSize  
  * XGameUIShowTextEntryResult  
  * XGameUITextEntryClose  
  * XGameUITextEntryGetExtents  
  * XGameUITextEntryOpen  
  * XGameUITextEntryGetState  
  * XGameUITextEntryUpdatePositionHint  
  * XGameUITextEntryUpdateVisibility  
  * XGameUISetNotificationPositionHint  
  * XGameUIShowSendGameInviteAsync  
  * XGameUIShowSendGameInviteResult  
  * XGameUIShowMultiplayerActivityGameInviteAsync  
  * XGameUIShowMultiplayerActivityGameInviteResult  
  * XGameUIShowWebAuthenticationAsync  
  * XGameUIShowWebAuthenticationResult  
  * XGameUIShowWebAuthenticationWithOptionsAsync  
  * XGameUIShowWebAuthenticationResultSize  
  * XGameUIShowPlayerProfileCardAsync  
  * XGameUIShowPlayerProfileCardResult  
  * XGameUIShowPlayerPickerAsync  
  * XGameUIShowPlayerPickerResultCount  
  * XGameUIShowPlayerPickerResult  
* [XLauncher](../reference\system\xlauncher/xlauncher_members.md)  
  * XLaunchUri  
* [XNetworking](../reference\networking\xnetworking/xnetworking_members.md)  
  * XNetworkingGetConnectivityHint  
  * XNetworkingQueryConfigurationSetting  
  * XNetworkingQueryPreferredLocalUdpMultiplayerPort  
  * XNetworkingQueryPreferredLocalUdpMultiplayerPortAsync  
  * XNetworkingQueryPreferredLocalUdpMultiplayerPortAsyncResult  
  * XNetworkingQuerySecurityInformationForUrlAsync  
  * XNetworkingQuerySecurityInformationForUrlAsyncResultSize  
  * XNetworkingQuerySecurityInformationForUrlAsyncResult  
  * XNetworkingQuerySecurityInformationForUrlUtf16Async  
  * XNetworkingQuerySecurityInformationForUrlUtf16AsyncResultSize  
  * XNetworkingQuerySecurityInformationForUrlUtf16AsyncResult  
  * XNetworkingQueryStatistics  
  * XNetworkingRegisterConnectivityHintChanged  
  * XNetworkingUnregisterConnectivityHintChanged  
  * XNetworkingRegisterPreferredLocalUdpMultiplayerPortChanged  
  * XNetworkingUnregisterPreferredLocalUdpMultiplayerPortChanged  
  * XNetworkingVerifyServerCertificate  
* [XPackage](../reference\system\xpackage/xpackage_members.md)  
  * XPackageGetCurrentProcessPackageIdentifier  
  * XPackageIsPackagedProcess  
  * XPackageGetUserLocale  
  * XPackageEnumeratePackages  
  * XPackageFindChunkAvailability  
  * XPackageChangeChunkInstallOrder  
  * XPackageInstallChunks  
  * XPackageUninstallChunks  
  * XPackageInstallChunksAsync  
  * XPackageInstallChunksResult  
  * XPackageRegisterPackageInstalled  
  * XPackageUnregisterPackageInstalled  
  * XPackageEnumerateFeatures  
  * XPackageEnumerateChunkAvailability  
  * XPackageMount  
  * XPackageMountWithUiAsync  
  * XPackageMountWithUiResult  
  * XPackageGetMountPath  
  * XPackageGetMountPathSize  
  * XPackageCloseMountHandle  
  * XPackageCreateInstallationMonitor  
  * XPackageCloseInstallationMonitorHandle  
  * XPackageGetInstallationProgress  
  * XPackageUpdateInstallationMonitor  
  * XPackageRegisterInstallationProgressChanged  
  * XPackageUnregisterInstallationProgressChanged  
  * XPackageEstimateDownloadSize  
  * XPackageGetWriteStats  
  * XPackageUninstallUWPInstance  
  * XPackageUninstallPackage  
* [XPersistentLocalStorage](../reference\system\xpersistentlocalstorage/xpersistentlocalstorage_members.md)  
  * XPersistentLocalStorageGetPathSize  
  * XPersistentLocalStorageGetPath  
  * XPersistentLocalStorageGetSpaceInfo  
  * XPersistentLocalStoragePromptUserForSpaceAsync  
  * XPersistentLocalStoragePromptUserForSpaceResult  
* [XSpeechSynthesizer](../reference\system\xspeechsynthesizer/xspeechsynthesizer_members.md)  
  * XSpeechSynthesizerEnumerateInstalledVoices  
  * XSpeechSynthesizerCreate  
  * XSpeechSynthesizerCloseHandle  
  * XSpeechSynthesizerSetDefaultVoice  
  * XSpeechSynthesizerSetCustomVoice  
  * XSpeechSynthesizerCreateStreamFromText  
  * XSpeechSynthesizerCreateStreamFromSsml  
  * XSpeechSynthesizerCloseStreamHandle  
  * XSpeechSynthesizerGetStreamDataSize  
  * XSpeechSynthesizerGetStreamData  
* [XStore](../reference\system\xstore/xstore_members.md)  
  * XStoreCreateContext  
  * XStoreCloseContextHandle  
  * XStoreIsAvailabilityPurchasable  
  * XStoreAcquireLicenseForPackageAsync  
  * XStoreAcquireLicenseForPackageResult  
  * XStoreCanAcquireLicenseForPackageAsync  
  * XStoreCanAcquireLicenseForPackageResult  
  * XStoreCanAcquireLicenseForStoreIdAsync  
  * XStoreCanAcquireLicenseForStoreIdResult  
  * XStoreCloseLicenseHandle  
  * XStoreIsLicenseValid  
  * XStoreQueryAddOnLicensesAsync  
  * XStoreQueryAddOnLicensesResultCount  
  * XStoreQueryAddOnLicensesResult  
  * XStoreQueryGameLicenseAsync  
  * XStoreQueryGameLicenseResult  
  * XStoreQueryLicenseTokenAsync  
  * XStoreQueryLicenseTokenResultSize  
  * XStoreQueryLicenseTokenResult  
  * XStoreRegisterGameLicenseChanged  
  * XStoreUnregisterGameLicenseChanged  
  * XStoreRegisterPackageLicenseLost  
  * XStoreUnregisterGameLicenseChanged  
  * XStoreUnregisterPackageLicenseLost  
  * XStoreAcquireLicenseForDurablesAsync  
  * XStoreQueryGameAndDlcPackageUpdatesAsync  
  * XStoreQueryGameAndDlcPackageUpdatesResultCount  
  * XStoreQueryGameAndDlcPackageUpdatesResult  
  * XStoreDownloadAndInstallPackagesAsync  
  * XStoreDownloadAndInstallPackagesResultCount  
  * XStoreDownloadAndInstallPackagesResult  
  * XStoreDownloadAndInstallPackageUpdatesAsync  
  * XStoreDownloadAndInstallPackageUpdatesResult  
  * XStoreDownloadPackageUpdatesAsync  
  * XStoreDownloadPackageUpdatesResult  
  * XStoreQueryPackageIdentifier  
  * XStoreShowRedeemTokenUIAsync  
  * XStoreShowRedeemTokenUIResult  
  * XStoreShowRateAndReviewUIAsync  
  * XStoreShowRateAndReviewUIResult  
  * XStoreShowPurchaseUIAsync  
  * XStoreShowPurchaseUIResult  
  * XStoreQueryConsumableBalanceRemainingAsync  
  * XStoreQueryConsumableBalanceRemainingResult  
  * XStoreReportConsumableFulfillmentAsync  
  * XStoreReportConsumableFulfillmentResult  
  * XStoreGetUserCollectionsIdAsync  
  * XStoreGetUserCollectionsIdResultSize  
  * XStoreGetUserCollectionsIdResult  
  * XStoreGetUserPurchaseIdAsync  
  * XStoreGetUserPurchaseIdResultSize  
  * XStoreGetUserPurchaseIdResult  
  * XStoreQueryAssociatedProductsAsync  
  * XStoreQueryAssociatedProductsResult  
  * XStoreQueryEntitledProductsAsync  
  * XStoreQueryEntitledProductsResult  
  * XStoreQueryProductForCurrentGameAsync  
  * XStoreQueryProductForCurrentGameResult  
  * XStoreQueryProductForPackageAsync  
  * XStoreQueryProductForPackageResult  
  * XStoreQueryProductsAsync  
  * XStoreQueryProductsResult  
  * XStoreProductsQueryNextPageAsync  
  * XStoreCloseProductsQueryHandle  
  * XStoreAcquireLicenseForDurablesResult  
  * XStoreEnumerateProductsQuery  
  * XStoreProductsQueryHasMorePages  
  * XStoreProductsQueryNextPageResult  
  * XStoreShowAssociatedProductsUIAsync  
  * XStoreShowAssociatedProductsUIResult  
  * XStoreShowProductPageUIAsync  
  * XStoreShowProductPageUIResult  
* [XSystem](../reference\system\xsystem/xsystem_members.md)  
  * XSystemGetAnalyticsInfo  
  * XSystemGetAppSpecificDeviceId  
  * XSystemGetConsoleId  
  * XSystemGetDeviceType  
  * XSystemGetXboxLiveSandboxId  
  * XSystemGetRuntimeInfo  
  * XSystemIsHandleValid  
  * XSystemHandleTrack  
* [XTaskQueue](../reference\system\xtaskqueue/xtaskqueue_members.md)  
  * XTaskQueueCloseHandle  
  * XTaskQueueCreate  
  * XTaskQueueCreateComposite  
  * XTaskQueueDispatch  
  * XTaskQueueDuplicateHandle  
  * XTaskQueueGetCurrentProcessTaskQueue  
  * XTaskQueueGetPort  
  * XTaskQueueRegisterMonitor  
  * XTaskQueueRegisterWaiter  
  * XTaskQueueSetCurrentProcessTaskQueue  
  * XTaskQueueSubmitCallback  
  * XTaskQueueSubmitDelayedCallback  
  * XTaskQueueTerminate  
  * XTaskQueueUnregisterMonitor  
  * XTaskQueueUnregisterWaiter  
* [XThread](../reference\system\xthread/xthread_members.md)  
  * XThreadIsTimeSensitive  
  * XThreadSetTimeSensitive  
  * XThreadAssertNotTimeSensitive  
* [XUser](../reference\system\xuser/xuser_members.md)  
  * XUserDuplicateHandle  
  * XUserCloseHandle  
  * XUserCompare  
  * XUserGetMaxUsers  
  * XUserAddAsync  
  * XUserAddResult  
  * XUserAddByIdWithUiAsync  
  * XUserAddByIdWithUiResult  
  * XUserGetId  
  * XUserFindUserById  
  * XUserGetLocalId  
  * XUserFindUserByLocalId  
  * XUserGetIsGuest  
  * XUserGetState  
  * XUserGetGamertag  
  * XUserGetGamerPictureAsync  
  * XUserGetAgeGroup  
  * XUserCheckPrivilege  
  * XUserResolvePrivilegeWithUiAsync  
  * XUserResolvePrivilegeWithUiResult  
  * XUserGetTokenAndSignatureUtf16Async  
  * XUserResolveIssueWithUiUtf16Async  
  * XUserResolveIssueWithUiUtf16Result  
  * XUserRegisterForChangeEvent  
  * XUserUnregisterForChangeEvent  
  * XUserCloseSignOutDeferralHandle  
  * XUserFindControllerForUserWithUiAsync  
  * XUserFindControllerForUserWithUiResult  
  * XUserFindForDevice  
  * XUserGetDefaultAudioEndpointUtf16  
  * XUserGetGamerPictureResultSize  
  * XUserGetGamerPictureResult  
  * XUserGetSignOutDeferral  
  * XUserGetTokenAndSignatureAsync  
  * XUserGetTokenAndSignatureResultSize  
  * XUserGetTokenAndSignatureResult  
  * XUserGetTokenAndSignatureUtf16ResultSize  
  * XUserGetTokenAndSignatureUtf16Result  
  * XUserIsStoreUser  
  * XUserRegisterForDefaultAudioEndpointUtf16Changed  
  * XUserRegisterForDeviceAssociationChanged  
  * XUserResolveIssueWithUiAsync  
  * XUserResolveIssueWithUiResult  
  * XUserUnregisterForDefaultAudioEndpointUtf16Changed  
  * XUserUnregisterForDeviceAssociationChanged  

## List of XBOX services APIs in managed wrappers  

The following XBOX services APIs are included in managed wrappers within the GDK Unity package. For more information about XBOX services APIs, seeâ€¯[XBOX Live API reference](../reference\live/gc-reference-live-toc.md).  

* [XblContext](../reference\live\xsapi-c\xbox_live_context_c/xbox_live_context_c_members.md)  
* [XblAchievements](../reference\live\xsapi-c\achievements_c/achievements_c_members.md)  
* [XblEvents](../reference\live\xsapi-c\events_c/events_c_members.md)  
* [XblLeaderboard](../reference\live\xsapi-c\leaderboard_c/leaderboard_c_members.md)  
* [XblPresence](../reference\live\xsapi-c\presence_c/presence_c_members.md)  
* [XblPrivacy](../reference\live\xsapi-c\privacy_c/privacy_c_members.md)  
* [XblSocialManager](../reference\live\xsapi-c\social_manager_c/social_manager_c_members.md)  
* [XblUserStatistics](../reference\live\xsapi-c\user_statistics_c/user_statistics_c_members.md)  
* [XblHttpCall](../reference\live\xsapi-c\http_call_c/http_call_c_members.md)  
* [XblGetErrorCondition](../reference\live\xsapi-c\errors_c/errors_c_members.md)  
* [XblMultiplayer](../reference\live\xsapi-c\multiplayer_c/multiplayer_c_members.md)  
* [XblMultiplayerManager](../reference\live\xsapi-c\multiplayer_manager_c/multiplayer_manager_c_members.md)  
* [XblMultiplayerActivity](../reference\live\xsapi-c\multiplayer_activity_c/multiplayer_activity_c_members.md)  
* [XblMatchmaking](../reference\live\xsapi-c\matchmaking_c/matchmaking_c_members.md)  
* [XblProfile](../reference\live\xsapi-c\profile_c/profile_c_members.md)  
* [XblRealTimeActivity](../reference\live\xsapi-c\real_time_activity_c/real_time_activity_c_members.md)  
* [XblTitleManagedStats](../reference\live\xsapi-c\title_managed_statistics_c/title_managed_statistics_c_members.md)  
* [XblSocial](../reference\live\xsapi-c\social_c/social_c_members.md)  
* [XblTitleStorage](../reference\live\xsapi-c\title_storage_c/title_storage_c_members.md)  
* [XblUserStatics](../reference\live\xsapi-c\user_statistics_c/user_statistics_c_members.md)  

## Reference API documentation

- [XStore (API contents)](../reference\system\xstore/xstore_members.md)
- [XPackage (API contents)](../reference\system\xpackage/xpackage_members.md)
## See also
[Get started with Unity for PC development](../gdk-dev\pc-dev\tutorials\get-started-with-unity-pc/gc-get-started-with-unity-pc-toc.md)



