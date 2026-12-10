---
author: sdgmiller
title: "ID3DInclude (Xbox Series consoles)"
description: "ID3DInclude is an include interface that the user implements to allow an application to call user-overridable methods for opening and closing shader #include files."
kindex: ID3DInclude
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3DInclude (Xbox Series consoles)  

ID3DInclude is an include interface that the user implements to allow an application to call user-overridable methods for opening and closing shader #include files.

## Syntax  
  
```cpp  
class ID3DInclude  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [ID3DInclude::Close](./methods/id3dinclude_close.md) | A user-implemented method for closing a shader #include file. |  
| [Open](./methods/id3dinclude_open.md) | A user-implemented method for opening and reading the contents of a shader. |  
  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  
  


