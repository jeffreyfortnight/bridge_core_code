---
author: M-Stahl
title: "Testing with a trial license"
description: "Describes how to test your game with a trial license."
ms.assetid: cd0d045e-0b6a-b01c-4d51-2ec42af0b032
kindex:
- Testing with a trial license
- trial license, testing with
ms.topic: article
edited: 12/19/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# Testing with a trial license


To test your game with a trial license, you will first need to submit and propagate the initial version of your game to Microsoft Store in your sandbox. After that, you can configure the trial license availability for your main game package. After you've done this and are able to download your game and run it with a real trial license, use the following steps to configure a locally created and deployed package to use the trial license from Microsoft Store.   


#### Get values from the package  


Get the ProductID, ContentID, EKBIDs, and package name values from the package on Microsoft Store. This should only have to be done once because these values should remain constant.  

   1. Download the game's package from Microsoft Store in your sandbox.  
   1. Get the full package's name by running the GDK command prompt and finding the name:   
      ```
      xbapp list  
      ```

   1. Get the package's ProductID, ContentID, and EKBIDs values:   
      ```
      xbrun /o reg query \"hku\S-1-5-21-2702878673-795188819-444038987-501_XBOX\software\classes\local settings\software\microsoft\windows\currentversion\appmodel\repository\packages[Package Name]\XboxLive\" /s  
      ```

   1. Uninstall the package from the console with the GDK command prompt:   
      ```
      xbapp uninstall [Package Name]  
      ```




#### Create, install, and change the new package to use the trial license  

   1. Build the test version of your game by using the /lt, /ContentID [ContentID] and /ProductID [ProductID] flags with the values obtained from the previous steps:   
      ```
      makepkg pack /f chunks.xml /d ..\Durango\Layout\Image\Loose /pd ./packaged /lt /contentID 8054d603-2bfb-4f8c-845f-1b45af79df73 /productID 613925c8-e7f9-4ed4-bfc4-9187695284dd  
      ```

   1. Deploy the package to the console:   
      ```
      xbapp install [Package Name]  
      ```

   1. Update the EKBIDs registry value with the EKBIDs recorded from the propagated package:   
      ```
      xbrun /o reg delete \"hku\S-1-5-21-2702878673-795188819-444038987-501_XBOX\software\classes\local settings\software\microsoft\windows\currentversion\appmodel\repository\packages[Package Name]\XboxLive\" /f /v EKBIDs
      xbrun /o reg add \"hku\S-1-5-21-2702878673-795188819-444038987-501_XBOX\software\classes\local settings\software\microsoft\windows\currentversion\appmodel\repository\packages[Package Name]\XboxLive\" /f /v EKBIDs /t REG_MULTI_SZ /d [EKBIDs value]  
      ```

   1. Run the title.   



You can then attach the Visual Studio debugger to the running process. When you reboot the console, the registry will be reset, and you will have to run the steps of setting the EKBIDs key again.  
