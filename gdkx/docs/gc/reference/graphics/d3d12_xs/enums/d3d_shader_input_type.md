---
author: sdgmiller
title: "D3D_SHADER_INPUT_TYPE (Xbox Series consoles)"
description: "Values that identify resource types that can be bound to a shader and that are reflected as part of the resource description for the shader."
kindex: D3D_SHADER_INPUT_TYPE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---


# D3D_SHADER_INPUT_TYPE (Xbox Series consoles)  

Values that identify resource types that can be bound to a shader and that are reflected as part of the resource description for the shader.    

## Syntax  
  
```cpp
typedef enum _D3D_SHADER_INPUT_TYPE    
{  
    D3D_SIT_CBUFFER = 0,  
    D3D_SIT_TBUFFER = ( D3D_SIT_CBUFFER + 1 ),  
    D3D_SIT_TEXTURE = ( D3D_SIT_TBUFFER + 1 ),  
    D3D_SIT_SAMPLER = ( D3D_SIT_TEXTURE + 1 ),  
    D3D_SIT_UAV_RWTYPED = ( D3D_SIT_SAMPLER + 1 ),  
    D3D_SIT_STRUCTURED = ( D3D_SIT_UAV_RWTYPED + 1 ),  
    D3D_SIT_UAV_RWSTRUCTURED = ( D3D_SIT_STRUCTURED + 1 ),  
    D3D_SIT_BYTEADDRESS = ( D3D_SIT_UAV_RWSTRUCTURED + 1 ),  
    D3D_SIT_UAV_RWBYTEADDRESS = ( D3D_SIT_BYTEADDRESS + 1 ),  
    D3D_SIT_UAV_APPEND_STRUCTURED = ( D3D_SIT_UAV_RWBYTEADDRESS + 1 ),  
    D3D_SIT_UAV_CONSUME_STRUCTURED = ( D3D_SIT_UAV_APPEND_STRUCTURED + 1 ),  
    D3D_SIT_UAV_RWSTRUCTURED_WITH_COUNTER = ( D3D_SIT_UAV_CONSUME_STRUCTURED + 1 ),  
    D3D_SIT_RTACCELERATIONSTRUCTURE = (D3D_SIT_UAV_RWSTRUCTURED_WITH_COUNTER + 1) ,
    D3D_SIT_UAV_FEEDBACKTEXTURE = ( D3D_SIT_RTACCELERATIONSTRUCTURE + 1 ) ,
    D3D10_SIT_CBUFFER = D3D_SIT_CBUFFER,  
    D3D10_SIT_TBUFFER = D3D_SIT_TBUFFER,  
    D3D10_SIT_TEXTURE = D3D_SIT_TEXTURE,  
    D3D10_SIT_SAMPLER = D3D_SIT_SAMPLER,  
    D3D11_SIT_UAV_RWTYPED = D3D_SIT_UAV_RWTYPED,  
    D3D11_SIT_STRUCTURED = D3D_SIT_STRUCTURED,  
    D3D11_SIT_UAV_RWSTRUCTURED = D3D_SIT_UAV_RWSTRUCTURED,  
    D3D11_SIT_BYTEADDRESS = D3D_SIT_BYTEADDRESS,  
    D3D11_SIT_UAV_RWBYTEADDRESS = D3D_SIT_UAV_RWBYTEADDRESS,  
    D3D11_SIT_UAV_APPEND_STRUCTURED = D3D_SIT_UAV_APPEND_STRUCTURED,  
    D3D11_SIT_UAV_CONSUME_STRUCTURED = D3D_SIT_UAV_CONSUME_STRUCTURED,  
    D3D11_SIT_UAV_RWSTRUCTURED_WITH_COUNTER = D3D_SIT_UAV_RWSTRUCTURED_WITH_COUNTER  
} D3D_SHADER_INPUT_TYPE  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D_SIT_CBUFFER | The shader resource is a constant buffer.   |  
| D3D_SIT_TBUFFER | The shader resource is a texture buffer.   |  
| D3D_SIT_TEXTURE | The shader resource is a texture.   |  
| D3D_SIT_SAMPLER | The shader resource is a sampler.   |  
| D3D_SIT_UAV_RWTYPED | The shader resource is a read-and-write buffer.   |  
| D3D_SIT_STRUCTURED | The shader resource is a structured buffer.   |  
| D3D_SIT_UAV_RWSTRUCTURED | The shader resource is a read-and-write structured buffer.   |  
| D3D_SIT_BYTEADDRESS | The shader resource is a byte-address buffer.   |  
| D3D_SIT_UAV_RWBYTEADDRESS | The shader resource is a read-and-write byte-address buffer.   |  
| D3D_SIT_UAV_APPEND_STRUCTURED | The shader resource is an append-structured buffer.   |  
| D3D_SIT_UAV_CONSUME_STRUCTURED | The shader resource is a consume-structured buffer.   |  
| D3D_SIT_UAV_RWSTRUCTURED_WITH_COUNTER | The shader resource is a read-and-write structured buffer that uses the built-in counter to append or consume.   |  
| D3D_SIT_RTACCELERATIONSTRUCTURE | The shader resource is an acceleration structure. |  
| D3D_SIT_UAV_FEEDBACKTEXTURE | The shader resource is a feedback texture. |  
| D3D10_SIT_CBUFFER | The shader resource is a constant buffer.   |  
| D3D10_SIT_TBUFFER | The shader resource is a texture buffer.   |  
| D3D10_SIT_TEXTURE | The shader resource is a texture.   |  
| D3D10_SIT_SAMPLER | The shader resource is a sampler.   |  
| D3D11_SIT_UAV_RWTYPED | The shader resource is a read-and-write buffer.   |  
| D3D11_SIT_STRUCTURED | The shader resource is a structured buffer.   |  
| D3D11_SIT_UAV_RWSTRUCTURED | The shader resource is a read-and-write structured buffer.   |  
| D3D11_SIT_BYTEADDRESS | The shader resource is a byte-address buffer.   |  
| D3D11_SIT_UAV_RWBYTEADDRESS | The shader resource is a read-and-write byte-address buffer.   |  
| D3D11_SIT_UAV_APPEND_STRUCTURED | The shader resource is an append-structured buffer.   |  
| D3D11_SIT_UAV_CONSUME_STRUCTURED | The shader resource is a consume-structured buffer.   |  
| D3D11_SIT_UAV_RWSTRUCTURED_WITH_COUNTER | The shader resource is a read-and-write structured buffer that uses the built-in counter to append or consume.   |  
  
## Remarks  
  
D3D_SHADER_INPUT_TYPE-typed values are specified in the `Type` member of the [D3D11_SHADER_INPUT_BIND_DESC](https://learn.microsoft.com/windows/win32/api/d3d11shader/ns-d3d11shader-d3d11_shader_input_bind_desc) structure.  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

