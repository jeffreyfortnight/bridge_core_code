---
author: M-Stahl
title: "XPackageMount"
description: "This function is now deprecated. Use XPackageMountWithUiAsync instead."
kindex: XPackageMount
ms.author: brianpe
ms.topic: reference
edited: 05/18/2019
quality: good
applies-to: pc-gdk
ms.date: '08/01/2022'
permissioned-type: public
---

# [DEPRECATED] XPackageMount  

> [!NOTE]
> This function is now deprecated. Use [XPackageMountWithUiAsync](./xpackagemount.md) instead.  

Mounts the installation of specified content, and returns a mount handle to it.  

## Syntax  
  
```cpp
HRESULT XPackageMount(  
         const char* packageIdentifier,  
         XPackageMountHandle* mount  
)  
```  

## Requirements  
  
**Header:** XPackage.h
  
**Library:** xgameruntime.lib  
  
**Supported platforms:** Windows, Xbox One family consoles and Xbox Series consoles  
  

## Conceptual documentation

- [GDK downloadable content (DLC) packages](../features\common\packaging/packaging-downloadable-content-dlc.md)
- [Local storage on Xbox console](../features\console\storage/local-storage.md)
- [Time-sensitive threads](../gdk-dev\console-dev\overviews\threads/time-sensitive-threads.md)

## See also  
[XPackageMountWithUiAsync](./xpackagemount.md)


