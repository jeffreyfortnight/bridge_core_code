---
author: sdgmiller
title: "GetStageName"
description: "Retrieve the hardware shader stage name as a string."
kindex: IDxcXboxHwShader::GetStageName
ms.author: hanbyang
ms.topic: reference
edited: 05/15/2023
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDxcXboxHwShader::GetStageName  

Retrieve the hardware shader stage name as a string.

## Syntax  
  
```cpp
HRESULT GetStageName(  
         IDxcBlobUtf8 **ppName  
)  
```  
  
### Parameters  
  
***ppName* &nbsp;&nbsp;\_COM\_Outptr\_  
Type: IDxcBlobUtf8  
  
The UTF8 string blob for the stage name.
  
  
### Return value  
Type: HRESULT
  
If the method succeeds, it returns `S\_OK`.
  
## Remarks  

For Xbox One, the string will be one of the following: 
```
    "LS", "HS", "ES", "GS", "VS", "PS", "CS", "HS_HS_Offchip", "ES_GS_Onchip", "ES_HS_Offchip", "ES_HS_Offchip_GS_Onchip", "GS_GS_Onchip", "VS_PS_PrimID", "VS_HS_Offchip", "VS_HS_Offchip_PS_PrimID", "PS_PS_PrimID", "HS_HS_Always_Offchip", "ES_HS_Always_Offchip", "ES_HS_Always_Offchip_GS_Onchip", "VS_HS_Always_Offchip", "VS_HS_Always_Offchip_PS_PrimID"
```

For Xbox Series, the string will be one of the following:
```
    "LS", "HS", "ES", "GS", "VS", "PS", "CS", "PRS", "SS", "TS"
```
  
## Requirements  
  
**Header:** dxcapi_x.h (Xbox One), dxcapi_xs.h (Xbox Series)   
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
**Library:** dxcompiler_x.lib (Xbox One), dxcompiler_xs.lib (Xbox Series)  
  
## See also  
[IDxcXboxHwShader](./idxcxboxhwshader_getcode.md)

  
  

