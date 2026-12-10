---
author: deebhag
title: "PIX Shader Exception Detection in GPU Captures"
description: "Describes how shaders throwing exceptions can be detected and debugged in GPU captures"
kindex:
- Shader exceptions
- Shader errors
- Shader debugging
ms.author: deepabh
ms.topic: article
edited: 00/00/0000
ms.date: '09/20/2022'
permissioned-type: private
---

# Shader Exception Detection in GPU Captures
Shaders throwing exceptions can be detected in GPU captures starting with the June 2023 GDK. This extends the [live shader debugging on exceptions](./pix.md) functionality to GPU captures. It detects shaders throwing exceptions in the entire GPU capture and presents the result as a summary report. A new **Shader Exceptions** view is added to the GPU Capture layout in PIX for this. Shader exceptions are masked on Xbox Series X&#124;S by default. This feature allows you to unmask them so that you can detect and debug shaders throwing exceptions in the entire frame. Currently invalid (including NaN), float divide by zero, integer divide by zero, overflow and underflow exceptions are supported.

<a id="ID4EYE"></a>

## Detecting Exceptions
The Shader Exceptions view displays a **Detect Exceptions** panel. This panel shows the supported exception types that you can choose from. All exception types are selected by default. The panel also shows a list of shader stages which should be considered for exception detection. All shader stages are selected by default. Note that pixie analysis is required for detecting shader exceptions. You can press the Detect button after selecting the required exception(s) and shader stage(s) to generate the exception summary report.   

![Detect Exceptions Panel](GCSE_Detect_Exceptions_Panel.png)

<a id="ID4EYE"></a>

## Exception Summary Report
The exception summary report displays entries for all the selected exception(s) that were hit. Each exception log entry shows the address of the shader instruction (PC), the list of exceptions and hit count. Note that the PC points to the next instruction after the one that throws an exception. A function name is also displayed for raytracing shaders. The HLSL file name, function signature, and HLSL line number corresponding to the PC are displayed if PDBs are resolved and line mappings are available. These exception entries are displayed per selected shader stage per Global ID. An **Open in Debugger** button is present for each exception log entry so that you can debug the shader and see the exception(s) in action.

![Exception Summary Report](GCSE_Exception_Summary_Report.png)

Starting with the October 2023 GDK, group ID values are listed for each exception log entry for compute shaders only. The **Open in Debugger** button will launch a debugging session with those group ID values so that you can reproduce the listed exception with the shader debugger.

![Detailed Exceptions](GCSE_Detailed_Exception_Report.png)

<a id="ID4EYE"></a>

## Debugging a Shader throwing Exceptions
Shader exceptions can be investigated by debugging the shader in PIX. You can do this by pressing the green arrow next to the shader you want to investigate. This opens the shader in the debugger with exceptions unmasked. You can debug the shader the same way you do in non-exception scenario but you will see a notification about the exception(s) hit when the PC reaches the instruction mentioned in the log entry. "Run to Exception" button can be used to quickly go to the line hitting the exception(s). Note that it stops at the next instruction after the one that throws an exception. Exception bits in the trapsts register can also be inspected to check the exception(s) being hit. Stepping backwards can be used to find the source of the exception. Note that exceptions are unmasked only if the debug session started from the Shader Exceptions view.

> [!NOTE]
> The numeric behavior of shaders is different when numeric exceptions are unmasked. 

Note that the shader opened in the debugger uses default parameters. It is possible that the exception(s) mentioned in the log are not hit by this particular shader wave. Locating the exact shader wave throwing the exception(s) is not possible currently but we are planning to add that in the upcoming GDK release. Until then you can try updating the shader parameters to locate the wave throwing the exception(s) you are interested in.

<a id="ID4EYE"></a>

### Supported Exceptions
Currently these numeric exceptions can be detected in GPU captures: Invalid (including NaN), float divide by zero, integer divide by zero, overflow and underflow.

<a id="InvalidException"></a>
#### Invalid Exception
Invalid exceptions are thrown when an operand is invalid for the operation. This results in a QNaN. Invalid exceptions can happen when any operand is a NaN, or for other values, for example:

V_FRACT_F32 for INF
V_SIN_F32/V_COS_F32 for INF
V_MIN/MAX_F32 for INF
V_LOG_CLAMP_F32 for negative input
V_LOG_LEGACY_F32 for negative input
V_RSQ/RSQ_CLAMP/RSQ_LEGACY_F32 for negative input
V_SQRT_F32 for negative input
V_FREXP_EXP_I32_F32 and V_FREXP_MANT_F32 for INF
V_CVT_U32_F32 for value outside of UINT range
V_CVT_I32_F32 for values outside of INT range
V_DIV_FIXUP_F32 for 0/0 and INF/INF

<a id="FDZException"></a>
#### Float divide by zero Exception
Float divide by zero exception is thrown when any float value is divided by zero. The result is +/-INF.

<a id="IDZException"></a>
#### Integer divide by zero Exception
Integer divide by zero exception is thrown when any integer value is divided by zero. The result is undefined.

<a id="OflException"></a>
#### Overflow Exception
Overflow exception is thrown when the rounded result is larger than UINT/INT/float. The result is signed max number or INF.

<a id="UflException"></a>
#### Underflow Exception
Underflow exception is thrown when the exact or rounded result is smaller than the smallest normal (non-subnormal) representabe number. The result is a subnormal or zero.

<a id="remarks"></a>
## Remarks  
The numeric behavior of shaders is different when numeric exceptions are unmasked. 

Note that the shader opened in the debugger uses default parameters. It is possible that the exception(s) mentioned in the log are not hit by this particular shader wave. Locating the exact shader wave throwing the exception(s) is not possible currently but we are planning to add that in the upcoming GDK release. Until then you can try updating the shader parameters to locate the wave throwing the exception(s) you are interested in.


## See also  

  [Live Debugging on Shader Exceptions](./pix.md)
 
  [Xbox console game development (environment and tools)](../_content/TOC.md)

