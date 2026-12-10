---
author: M-Stahl
title: "ERA Migration Library"
description: "Allows developers to more easily migrate their existing games from the ERA model to the Microsoft GDK Game OS."
kindex: ERA Migration Library
ms.author: jgup
ms.topic: article
edited: 06/21/2019
ms.date: '08/01/2022'
permissioned-type: private
---




# ERA Migration Library (EMiLi)

You can use the ERA Migration Library (EMiLi) to more easily migrate your existing games from the Xbox One ERA
model to the Microsoft GDK Game OS. It's provided as both a source code solution and a binary drop to best fit your
needs while you adopt this solution. However, EMiLi isn't a complete solution. It provides a shim for many of the
WinRT namespaces that your game uses. It doesn't provide a solution for any of the following areas.

- DX11x to DX12x conversion; and if you are on DX12x, dealing with the replacement for swap chains
- Memory model changes
- Networking
- Commerce/Store APIs
- Xbox Live
- Project-system differences between Xbox One ERA and Microsoft GDK Game OS

You can also use the source code for EMiLi to better understand your own porting efforts even if you choose not
to directly incorporate EMiLi into your own game.

## WinRT namespaces covered by EMiLi

The following WinRT namespaces are covered by EMiLi.

WinRT namespace|WinRT namespace (continued)
-|-
Windows.ApplicationModel            | Windows.UI.Core                     |
Windows.ApplicationModel.Activation | Windows.UI.Input                    |
Windows.ApplicationModel.Core       | Windows.UI.Popups                   |
Windows.ApplicationModel.Store      | Windows.UI.ViewManagement           |
Windows.Devices.Input               | Windows.Xbox.Achievements           |
Windows.Devices.Light               | Windows.Xbox.ApplicationModel.Core  |
Windows.Foundation                  | Windows.Xbox.ApplicationModel.Store |
Windows.Foundation.Collections      | Windows.Xbox.Devices.Lights         |
Windows.Globalization               | Windows.Xbox.Graphics.Display       |
Windows.Media.Devices               | Windows.Xbox.Input                  |
Windows.Media.SpeechSynthesis       | Windows.Xbox.Management.Deployment  |
Windows.Services.Store              | Windows.Xbox.Media.Capture          |
Windows.Storage                     | Windows.Xbox.Shell.Errors           |
Windows.Storage.Streams             | Windows.Xbox.Storage                |
Windows.System                      | Windows.Xbox.System                 |
Windows.System.Display              | Windows.Xbox.System.ClosedCaptions  |
Windows.System.Profile              | Windows.Xbox.UI                     |

## Using EMiLi in a simple sample

Games are organized in a variety of different ways with all sorts of project systems. Describing how to best integrate EMiLi into a generic system is beyond the scope of this topic. Instead, we highlight the steps to take and then apply those steps to porting an existing Xbox One ERA template.

### Install tools and SDKs

1. Install Windows 8.1 SDK (you can do this from Visual Studio).

1. Install the Xbox One Software Development Kit.

1. Install the GDK.

1. In Visual Studio 2017, select **New Project**.

   1. Go to your Xbox One Software Development Kit version.

      **Visual C++** > **Xbox One** > **XDK** > **XDK version** (for example, **July 2018 QFE 2**)

   1. Select **Direct3D 12 Game**, and then name it **ERAShimSample** for this sample.

1. Build the new project.

### Configure project settings

1. Open **Configuration Manager**.

   1. In the **Active Solution Platform**, select **New**. For the platform, enter **\"Gaming.Xbox.XboxOne.x64\"** (this is case-sensitive).

      1. Copy Settings from Durango.

      1. Create the new project platforms that you selected.

      1. In the project contexts, ensure that both **Build** and **Deploy** are selected.

1. Build the project. It should fail with "Cannot open source file \"xdk.h\"." Other errors appear, but this should be the first one.

### Update project properties

1. Open the project properties.

   1. Within the **VC++ directories** section
      1. Add the following to the beginning of the **Include Directories** setting, ensuring that the existing $(Console\_SdkIncludeRoot) item remains at the end.

         1. $(XboxOneXDKLatest)xdk\include\cppwinrt;

         1. $(XboxOneXDKLatest)xdk\include\winrt;

         1. $(XboxOneXDKLatest)xdk\include\shared;

         1. $(XboxOneXDKLatest)xdk\include\um;

         1. $(GameDKLatest)GXDK\EraShim\Include;

      1. Add the following to the beginning of the **Library Directories** setting.

         1. $(GameDKLatest)GXDK\EraShim\lib\amd64\release\;

   1. Within the **C/C++** settings group:

      1. **General**: If you are using CX,

         1. Update **Consume Windows Runtime Extension** to **Yes** (/ZW).

         1. Add the following to the **Additional \#Using Directories**

            1. $(XboxOneExtensionSDKLatest)references\commonconfiguration\neutral;

            1. $(XboxOneXDKLatest)xdk\VS2017\vc\platform\amd64;

      1. **Preprocessor**: For this sample, add ERASHIM as a preprocessor definition.

      1. **Advanced**: Use the following steps.

         1. Add the following to **Forced \#using File** (*If you're using CX*)

            1. $(XboxOneXDKLatest)xdk\VS2017\vc\platform\amd64\platform.winmd;

            1. $(XboxOneExtensionSDKLatest)references\commonconfiguration\neutral\windows.winmd;

   1. Within the **Linker** setting group, modify the **Input** - **Additional Dependencies** setting:

      1. Remove kernelx.lib;combase.lib;

      2. Add xgameruntime.lib;xgameplatform.lib;erashim.lib;runtimeobject.lib;

         **NOTE:** %(XboxExtensionsDependencies); might become a problem because the old extensions are no longer supported.

1. Repeat the previous step for other build configurations (release, profile, and so on).

1. Build the project. It should now fail with either "\#error directive: Unknown WINAPI\_FAMILY" or "Cannot open source file "pix3\_win.h"." There
   might be many such errors. Don't get discouraged.  If you recieve an Undefined External linker error, you may need to add specific other libs based upon the APIs used in the project being ported.

### Add EraShim initialization

1. Edit pch.h.

    1. Add the following before including &lt;xdk.h&gt;.

       ```
       #ifdef ERASHIM  
       #undef WINAPI_FAMILY
       #define WINAPI_FAMILY WINAPI_FAMILY_TV_TITLE  
       #define _DURANGO  
       #endif  
       ```

    1. After all pch includes and before any new GDK includes, add the following.

       ```
       #ifdef ERASHIM  
       #undef WINAPI_FAMILY  
       #define WINAPI_FAMILY WINAPI_FAMILY_GAMES  
       #endif  
       ```

1. Initialize, and then shut down the shim layer.

    1. In main.cpp:

       1. Near the top (but after the pch include), add the following.

          ```
          #ifdef ERASHIM  
          #include <EraShim.h>  
          #endif  
          ```

       1. At start of main(), add the following.

          ```
          #ifdef ERASHIM  
          HRESULT hr = InitializeEraShim(0, L"");  
          #endif  
          ```

          **NOTE:** if you have a TitleId / ServiceConfigurationId, you would supply them here.

       1. At end of main(), add the following.

          ```
          #ifdef ERASHIM  
          if (SUCCEEDED(hr))  
          {  
              ShutdownEraShim();  
          }  
          #endif  
          ```

1. Clean your solution and try building again. It should now succeed and link successfully.

### Add MicrosoftGame.Config, deploy EraShim, and build

1. Add the new file, MicrosoftGame.config.

   1. Copy and paste data from Package.appxmanifest as needed (see the format of MicrosoftGame.config).

1. Add EraShim.dll and EraShim_rt.bin to deploy.

   1. For now, add the following to build events -> post-build event.

      1. xcopy
         $(GameDKLatest)GXDK\EraShim\bin\amd64\Release\EraShim.dll
         $(OutDir)
      1. xcopy "$(GameDKLatest)GXDK\EraShim\bin\amd64\EraShim_rt.bin" $(OutDir)

1. Build, deploy, and then run.

    1. At this point, the sample should deploy and run. If you get deployment errors, remove the old Xbox One ERA application. The identity might be the same, causing confusion in the deployment stack.

    1. If you've started from the standard Direct3D 12 template when you run, you *won't* see any rendering. Depending on your exception settings, you might see an exception with the following call stack. This is attempting to create a swap chain from CoreWindow\^ that returns E\_NOTIMPL on this platform. Migrate away from swap chains. See the Presentation section of the [Microsoft Game Development Kit porting guide for Xbox One](porting-guide-for-existing-ERA.md#PRESENTATION).

Stack trace

```
>combase.dll!RoOriginateLanguageException(HRESULT error, HSTRING__ * message, IUnknown * languageException) Line 1504
>[External Code]
>EraShimSample.exe!DX::ThrowIfFailed(HRESULT hr) Line 42
>EraShimSample.exe!Game::CreateResources() Line 318
>EraShimSample.exe!Game::Initialize(IUnknown * window) Line 39
>EraShimSample.exe!ViewProvider::[Windows::ApplicationModel::Core::IFrameworkView]::SetWindow(Windows::UI::Core::CoreWindow ^ window) Line 56
>[External Code]
>erashim.dll!Windows::ApplicationModel::Core::CoreApplicationView::CreateAndSetWindow() Line 397
>[Inline Frame]
erashim.dll!Windows::ApplicationModel::Core::CoreApplicationView::ViewThread::__l2::<lambda_f95b2e2e9783ffce20edc05526dac9fd>::operator()() Line 324
>erashim.dll!Windows::ApplicationModel::Core::CoreApplicationView::ViewThread() Line 316
>erashim.dll!Windows::ApplicationModel::Core::CoreApplicationView::ViewThreadProc(void * param) Line 361
>ntdll.dll!RtlUserThreadStart(long(*)(void *) StartAddress, void * Argument) Line 1152
```

## How EMiLi is organized

After you've installed the latest Microsoft Game Development Kit (GDK), EMiLi is in the %GameSDKLatest%\GXDK\ERAShim directory.

The source code is included in a .zip file at
%GameSDKLatest%\GXDK\ERAShim\src\src.zip.

For the latest information on EMiLi, see the README file, which is at the root of the extracted source code.