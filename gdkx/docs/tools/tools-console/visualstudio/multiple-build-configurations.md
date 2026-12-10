---
author: aablackm
title: "How to: enabling multiple build configurations in a single deployment"
description: "Xbox One projects can be set up to allow executables built with different configurations (for example, debug and release) to deploy to and run in the same directory on the Xbox One console."
kindex: How to- Enable Multiple Build Configurations in a Single Deployment
ms.topic: article
edited: '08/21/2019'
ms.date: '08/01/2022'
permissioned-type: private
---

# How to: enabling multiple build configurations in a single deployment

Xbox One projects can be set up to allow executables built with different configurations (for example, debug and release) to deploy to and run in the same directory on the Xbox One console.  

#### To enable multiple build configurations in a single deployment  
   
   1. In the project's properties page, set the **Isolate Configuration** property to **Yes**. <br/><br/>![Isolate Configuration property](isolate_configurations_property.png)<br/>  
   1. Give a unique name to each configuration.<br/>By default, the value of the **Target Name** property for each configuration is **$(ProjectName)**. Change the **Target Name** of *each* configuration to **$(ProjectName)$(Configuration)**.<br/><br/>![Target Name property](unique_target_name.png)<br/>  
   1. Add application elements that correspond to each of the configurations in the project to Package.appxmanifest, which is the default manifest file.<br/>For example, a project with an entry for the release configuration and the debug configuration would have an **&lt;Applications** section in Package.appxmanifest that looks something like the following example.<br/>  
      ```xml
        <Application Id="App"
            Executable="MultiAppId1Release.exe"
            EntryPoint="MultiAppId1.App">
            <VisualElements
               DisplayName="MultiAppId1"
               Logo="Logo.png"
               SmallLogo="SmallLogo.png"
               Description="MultiAppId1"
               ForegroundText="light"
               BackgroundColor="#6495ED">
               <SplashScreen Image="SplashScreen.png" />
            </VisualElements>
        </Application>
        <Application Id="AppDebug"
            Executable="MultiAppId1Debug.exe"
            EntryPoint="MultiAppId1.App">
            <VisualElements
               DisplayName="MultiAppId1Debug"
               Logo="LogoD.png"
               SmallLogo="SmallLogoD.png"
               Description="MultiAppId1"
               ForegroundText="light"
               BackgroundColor="#6495ED">
               <SplashScreen Image="SplashScreen.png" />
            </VisualElements>
        </Application>  
      ```
        
      > [!NOTE] 
      > You can specify different visual elements if you want the configurations to appear differently in the launcher.  
   1. Add the `<Extensions>` node to the manifest if your project contains a reference to a WinRT project and you would like to deploy multiple configurations of the WinRT project.<br/>The following example shows `<Extensions>` configured for two WinRT projects.<br/>  
      ```xml
        <Extensions>
          <Extension Category="windows.activatableClass.inProcessServer">
            <InProcessServer>
              <Path>WindowsRuntimeComponent1Release.dll</Path>
              <ActivatableClass ActivatableClassId="WindowsRuntimeComponent1.WinRTComponent" ThreadingModel="both" />
            </InProcessServer>
          </Extension>
          <Extension Category="windows.activatableClass.inProcessServer">
            <InProcessServer>
              <Path>WindowsRuntimeComponent1Debug.dll</Path>
              <ActivatableClass ActivatableClassId="WindowsRuntimeComponent1.WinRTComponent" ThreadingModel="both" />
            </InProcessServer>
          </Extension>
        </Extensions>  
      ```
        

  
<a id="ID4ERG"></a>

   

## Deploying multiple build configurations  
   
  
After multiple build configurations have been configured as described in this topic, the configurations can be deployed by using the following tools.  
     
  
**Visual Studio:** Configurations can be deployed by pressing Ctrl-F5 or F5. All configurations are deployed to the console. The currently selected configuration is the configuration that's launched. 
  
**xbapp:** Running **xbapp** **deploy** *directory-path* on a Layout directory that contains multiple configurations deploys all the configurations and returns multiple Application User Model IDs (AUMIDs). The configuration you want can then be launched by passing its AUMID to **xbapp** **launch**.  
   
  
For syntax and more information about **xbapp** commands, see [Application Management (xbapp.exe)](../commandlinetools/xbapp.md).  
 
    

