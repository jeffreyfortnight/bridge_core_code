---
author: sdgmiller
title: "CD3DX12_PIPELINE_STATE_STREAM_SUBOBJECT (Xbox One family)"
description: "A templated helper structure used to encapsulate a pair of subobject type and subobject data as a single object suitable for a stream description."
kindex: CD3DX12_PIPELINE_STATE_STREAM_SUBOBJECT
ms.author: mattbron
ms.topic: reference
edited: 07/31/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# CD3DX12_PIPELINE_STATE_STREAM_SUBOBJECT (Xbox One family)  

A templated helper structure used to encapsulate a pair of *subobject type* and *subobject data* as a single object suitable for a stream description.  
   

## Syntax  
   
```cpp
interface CD3DX12_PIPELINE_STATE_STREAM_SUBOBJECT  
```
  
## Remarks  
   
  
CD3DX12_PIPELINE_STATE_STREAM_SUBOBJECT is a template defined as follows:  
   
```cpp
template <typename InnerStructType, D3D12_PIPELINE_STATE_SUBOBJECT_TYPE Type, typename DefaultArg = InnerStructType>
class alignas(void*) CD3DX12_PIPELINE_STATE_STREAM_SUBOBJECT
{
private:
    D3D12_PIPELINE_STATE_SUBOBJECT_TYPE _Type;
    InnerStructType _Inner;
public:
    CD3DX12_PIPELINE_STATE_STREAM_SUBOBJECT() : _Type(Type), _Inner(DefaultArg()) {}
    CD3DX12_PIPELINE_STATE_STREAM_SUBOBJECT(InnerStructType const& i) : _Type(Type), _Inner(i) {}
    CD3DX12_PIPELINE_STATE_STREAM_SUBOBJECT& operator=(InnerStructType const& i) { _Inner = i; return *this; }
    operator InnerStructType() const { return _Inner; }
};  
```
Parameters of CD3DX12_PIPELINE_STATE_STREAM_SUBOBJECT:
  
* InnerStructType<br/>
    The subobject data type: that is, the subobject details to be encoded into a stream 
 
* Type<br/>
    The subobject type: that is, the type of the structure specified by the template parameter *InnerStructType*

* DefaultArg<br/>
    An optional value that the subobject data will be initialized to when an instance of the corresponding template instantiation is constructed by default; one example is by-default constructing of a CD3DX12_PIPELINE_STATE_STREAM_BLEND_DESC initialized with common blend-state defaults by using CD3DX12_DEFAULT  
   
  
This interface contains the same methods on Xbox One and [Windows](https://msdn.microsoft.com/library/mt783009(v=vs.85).aspx), but Xbox One defines additional, Xbox-specific template instantiations.  
   
  
Here's how the Xbox-specific template instantiations are defined:  
   
```cpp
typedef CD3DX12_PIPELINE_STATE_STREAM_SUBOBJECT<
    CD3DX12_VIEW_INSTANCING_DESC, D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_VIEW_INSTANCING,
    CD3DX12_DEFAULT
> CD3DX12_PIPELINE_STATE_STREAM_VIEW_INSTANCING;
  
typedef CD3DX12_PIPELINE_STATE_STREAM_SUBOBJECT<
    CD3D12XBOX_PIXEL_SHADER_OPTIONS_DESC, D3D12XBOX_PIPELINE_STATE_SUBOBJECT_TYPE_PIXEL_SHADER_OPTIONS
> CD3DX12_PIPELINE_STATE_STREAM_PIXEL_SHADER_OPTIONS;

typedef CD3DX12_PIPELINE_STATE_STREAM_SUBOBJECT<
    CD3D12XBOX_DEPTH_STENCIL_OPTIONS_DESC, D3D12XBOX_PIPELINE_STATE_SUBOBJECT_TYPE_DEPTH_STENCIL_OPTIONS
> CD3DX12_PIPELINE_STATE_STREAM_DEPTH_STENCIL_OPTIONS;

typedef CD3DX12_PIPELINE_STATE_STREAM_SUBOBJECT<
    CD3D12XBOX_TESSELLATION_PARAMETERS_DESC, D3D12XBOX_PIPELINE_STATE_SUBOBJECT_TYPE_TESSELLATION_PARAMETERS
> CD3DX12_PIPELINE_STATE_STREAM_TESSELLATION_PARAMETERS;

typedef CD3DX12_PIPELINE_STATE_STREAM_SUBOBJECT<
    CD3D12XBOX_GRAPHICS_SHADER_LIMITS_DESC, D3D12XBOX_PIPELINE_STATE_SUBOBJECT_TYPE_GRAPHICS_SHADER_LIMITS
> CD3DX12_PIPELINE_STATE_STREAM_GRAPHICS_SHADER_LIMITS;

typedef CD3DX12_PIPELINE_STATE_STREAM_SUBOBJECT<
    CD3D12XBOX_COMPUTE_SHADER_LIMITS_DESC, D3D12XBOX_PIPELINE_STATE_SUBOBJECT_TYPE_COMPUTE_SHADER_LIMITS
> CD3DX12_PIPELINE_STATE_STREAM_COMPUTE_SHADER_LIMITS;  
```
   
*  CD3DX12_PIPELINE_STATE_STREAM_VIEW_INSTANCING <br/> 
    Describes the *view instancing* data as a single object suitable for a stream description

    This structure is defined to initialize its subobject data with common defaults, by using [CD3DX12_DEFAULT](https://msdn.microsoft.com/library/mt186566(v=vs.85).aspx).  

*  CD3DX12_PIPELINE_STATE_STREAM_PIXEL_SHADER_OPTIONS <br/>
    Describes the *pixel shader options* as a single object suitable for a stream description

*  CD3DX12_PIPELINE_STATE_STREAM_DEPTH_STENCIL_OPTIONS<br/> 
    Describes the *depth stencil options* as a single object suitable for a stream description

*  CD3DX12_PIPELINE_STATE_STREAM_TESSELLATION_PARAMETERS<br/>
    Describes the *tessellation parameters* as a single object suitable for a stream description

*  CD3DX12_PIPELINE_STATE_STREAM_GRAPHICS_SHADER_LIMITS<br/> 
    Describes the *graphics shader limits* as a single object suitable for a stream description

*  CD3DX12_PIPELINE_STATE_STREAM_COMPUTE_SHADER_LIMITS<br/> 
    Describes the *compute shader limits* as a single object suitable for a stream description


   

## Requirements  
  
**Header:** d3dx12_x.h 
   
  
**Supported platforms:** Xbox One family  
  
## See also  
 [CD3DX12_PIPELINE_STATE_STREAM_SUBOBJECT (Windows)](https://msdn.microsoft.com/library/mt783009(v=vs.85).aspx)

  