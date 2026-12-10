---
author: M-Stahl
title: "Application packaging during development"
description: "Explains unencrypted packaging, test encryption packaging, and production encryption packaging during game development."
ms.assetid: a2c7a431-3279-dfaa-576b-de41d9782193
kindex:
- Application packaging during development
ms.author: dmcmahon
ms.topic: article
edited: 09/10/2026
ms.date: '09/10/2026'
permissioned-type: public
---

# Application packaging during development
   
Application packaging is performed in three stages during the development process: unencrypted packaging, test encryption packaging, and production encryption packaging. In addition, you can split a package into multiple subset packages, which can then be burned to multiple discs.

> [!TIP]
> The `/msixvc2` option enables PC packaging improvements within the existing workflow. Use `makepkg upload /d <folder> /msixvc2 /pc /branch <branch>` to package and upload loose files in one command, replacing `<branch>` with your intended Partner Center package branch. If neither `/branch` nor `/flight` is specified, uploads default to `main`. The client-side encryption stages below apply to XVC and original MSIXVC. For the PC workflow with `/msixvc2`, see [Package and upload a PC game](./overviews/packaging-getting-started-for-PC-msixvc2.md).
   
  


This article describes the following sections:

- [Test encrypted packaging](#test-encrypted-packaging)
- [Creating encrypted packaging for production](#creating-encrypted-packaging-for-production)
- [Splitting a package](#splitting-a-package)
 
  
## Test encrypted packaging  
   
  
By default, `makepkg pack` creates a package with test encryption. This encryption method allows testing for performance. We recommend that you deploy and test packaging by using test encryption.  
   
  
To create a package with test encryption, call `makepkg pack` as follows.  
   
```
makepkg pack /f <Mapfile> /d <LooseContentDir> /pd <OutputFolder>
```

## Creating encrypted packaging for production
   
  
To create a package for your final submission, use the same packaging command as the one used to create a test package, but with the **/l** flag.  
   
```
makepkg pack /f <Mapfile> /d <LooseContentDir> /pd <OutputFolder> /l
```

Tip: For Xbox console packages: Use **makepkg /lk** to test and submit the same package! See [the encryption section](title-packaging-streaming-install-testing.md#encryption) for more information on the available package encryption methods offered by makepkg.  

## Splitting a package  
   
  
The **splitpkg.exe** tool allows you to split a package into one or more subset packages, according to a subset XML file. You can then burn these subset packages onto separate discs. This feature is especially useful if your game is very large and can't fit onto a single disc.   
   
```
splitpkg split /f <SubsetFile> /p <SourcePackage> /pd <OutputFolder>  
```
   
  
## Related topics

 

 [White Paper: Title Packaging and Streaming Installation Testing (Developer Education Materials > All NDA Whitepapers)](https://aka.ms/xgddl)

 

  

